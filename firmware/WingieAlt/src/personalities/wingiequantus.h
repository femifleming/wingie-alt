// 1. WINGIEQUANTUS — the Wingie -> Cocoquantus chain in one box.
//
// Each side: stock resonator (string stack on the last key) -> 8-bit Coco delay.
// A five-petal ring moves the delay levels in opposite directions (verso /
// inverso panning) and wobbles the delay clocks.
#pragma once
#include "base.h"
#include "../engine/coco.h"

namespace wa {

class Wingiequantus : public Base {
 public:
  static const int COCO_LEN = 48000;   // bytes per side: 1.09 s at full clock
  Coco coco[2];
  PetalRing petals;
  int8_t *mem[2] = {nullptr, nullptr};
  int note[2] = {0, 0};
  int rateStep[2] = {6, 4};
  int fbStep[2] = {2, 2};
  int speedStep = 1;
  int shape[2] = {0, 0};
  bool autoSkip[2] = {false, false}, autoFlip[2] = {false, false};
  volatile float rateNow[2] = {0.3f, 0.2f}, levelNow[2] = {1, 1};
  float lastPetal[5] = {0};
  int lastOct[2] = {9, 9};

  const char *name() const override { return "Wingiequantus"; }

  static float rateFor(int step) { return 0.06f * powf(1.0f / 0.06f, step / 11.0f); }  // 0.06..1

  void init() override {
    baseInit();
    for (int s = 0; s < 2; s++) {
      if (!mem[s]) mem[s] = (int8_t *)malloc(COCO_LEN);
      coco[s].attach(mem[s], COCO_LEN);
      coco[s].rng.seed(0x5EED + s);
      retune(s, 0);
    }
  }

  void retune(int s, int oct) {
    const float *sh = shape[s] == 1 ? SHAPE_BAR : shape[s] == 2 ? SHAPE_MEMBRANE : SHAPE_STRING;
    side[s].bank.setShape(mtof((float)sideNote(s, note[s], oct)), sh);
  }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    int sh = shiftSide(ui);
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh < 0) {                       // play: key sets the side's note
        note[s] = k; retune(s, ui.oct[s]);
      } else if (s == 0) {                // shift + left keyboard: delay clock
        rateStep[sh] = k;
      } else {                            // shift + right keyboard: functions
        Coco &c = coco[sh];
        if (k == 0) c.skip();
        else if (k == 1) c.flip();
        else if (k == 2) autoSkip[sh] = !autoSkip[sh];
        else if (k == 3) autoFlip[sh] = !autoFlip[sh];
        else if (k <= 7) fbStep[sh] = k - 4;
        else if (k <= 10) speedStep = k - 8;   // petal speed 0 (still) .. 2
        else { shape[sh] = (shape[sh] + 1) % 3; retune(sh, ui.oct[sh]); }
        flash(sh, ui.ms, 120);
      }
    }
    for (int s = 0; s < 2; s++) if (ui.oct[s] != lastOct[s]) { lastOct[s] = ui.oct[s]; retune(s, ui.oct[s]); }
    for (int s = 0; s < 2; s++) if (ui.modeTap[s]) { coco[s].freeze = !coco[s].freeze; }

    // petals at control rate (~500 Hz)
    static const float speeds[3] = {0.0f, 1.0f, 3.5f};
    petals.speed = speeds[speedStep];
    petals.step(0.002f);
    float depth = speedStep == 0 ? 0.0f : 0.8f;
    static const float fbs[4] = {0.0f, 0.35f, 0.6f, 0.85f};
    for (int s = 0; s < 2; s++) {
      float wob = 1.0f + 0.12f * depth * petals.out[1 + s];
      rateNow[s] = rateFor(rateStep[s]) * wob;
      coco[s].feedback = fbs[fbStep[s]];
    }
    // verso / inverso: petal 0 pans the two delay levels against each other
    levelNow[0] = 0.5f + 0.5f * depth * petals.out[0] + (1.0f - depth) * 0.5f;
    levelNow[1] = 0.5f - 0.5f * depth * petals.out[0] + (1.0f - depth) * 0.5f;
    // petals 3 and 4 fire skip / flip on their peaks when auto is on
    for (int s = 0; s < 2; s++) {
      if (autoSkip[s] && lastPetal[3] < 0.95f && petals.out[3] >= 0.95f) coco[s].skip();
      if (autoFlip[s] && lastPetal[4] < 0.95f && petals.out[4] >= 0.95f) coco[s].flip();
    }
    for (int i = 0; i < 5; i++) lastPetal[i] = petals.out[i];

    for (int s = 0; s < 2; s++) {
      if (flashing(s, ui.ms)) { ui.led[s] = LED_YELLOW; ui.ledOn[s] = true; }
      else if (coco[s].freeze) { ui.led[s] = LED_PURPLE; ui.ledOn[s] = true; }
      else { ui.led[s] = LED_WHITE; ui.ledOn[s] = (s ? levelNow[1] : levelNow[0]) > 0.5f; }
    }
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    for (int s = 0; s < 2; s++) { coco[s].rate = rateNow[s]; coco[s].level = levelNow[s]; }
    for (int i = 0; i < n; i++) {
      for (int s = 0; s < 2; s++) {
        Side &sd = side[s];
        float in = s ? inR[i] : inL[i];
        float dry = sd.chain.input(in, vol);
        float wet = sd.bank.process(sd.chain.toResonator(dry));
        float w = cubicnl(wet * sd.chain.preClip) * sd.chain.postClip;
        float d = coco[s].process(w);
        float m = sd.chain.mixS.process(mix);
        float o = (w + d) * m + dry * (1.0f - m);
        (s ? outR : outL)[i] = softclip(o);
      }
    }
  }

  int saveState(uint8_t *b, int cap) override {
    if (cap < 12) return 0;
    b[0] = note[0]; b[1] = note[1]; b[2] = rateStep[0]; b[3] = rateStep[1];
    b[4] = fbStep[0]; b[5] = fbStep[1]; b[6] = speedStep; b[7] = shape[0]; b[8] = shape[1];
    b[9] = autoSkip[0] | (autoSkip[1] << 1) | (autoFlip[0] << 2) | (autoFlip[1] << 3);
    return 10;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < 10) return;
    note[0] = b[0] % 12; note[1] = b[1] % 12; rateStep[0] = b[2] % 12; rateStep[1] = b[3] % 12;
    fbStep[0] = b[4] % 4; fbStep[1] = b[5] % 4; speedStep = b[6] % 3; shape[0] = b[7] % 3; shape[1] = b[8] % 3;
    autoSkip[0] = b[9] & 1; autoSkip[1] = b[9] & 2; autoFlip[0] = b[9] & 4; autoFlip[1] = b[9] & 8;
    retune(0, 0); retune(1, 0);
  }
};

}  // namespace wa

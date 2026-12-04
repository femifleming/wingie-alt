// 7. TALKING DRUM — membrane resonators whose pitch is squeezed by how you
// play.  "Rise": the louder the input, the higher the drum (squeezing the
// cords).  "Fall": every stroke starts high and glides down (the spoken drop).
// MIDI channel pressure squeezes too.
#pragma once
#include "base.h"

namespace wa {

class TalkingDrum : public Base {
 public:
  int note[2] = {0, 7};
  int depthStep[2] = {4, 4};      // semitones = step + 1
  int glideStep[2] = {2, 2};
  int shape[2] = {0, 0};          // 0 membrane, 1 bar, 2 string
  bool fall[2] = {false, false};
  bool strikeOnset[2] = {true, true};
  int sensStep[2] = {1, 1};
  int lastOct[2] = {9, 9};
  float squeeze[2] = {0, 0};
  float bend[2] = {0, 0};
  float lastSent[2] = {-99, -99};
  bool armed[2] = {true, true};
  float pressure = 0;
  volatile int onsetPending[2] = {0, 0};
  volatile float onsetAmp[2] = {0, 0};

  const char *name() const override { return "Talking Drum"; }
  static float glideSec(int s) { static const float t[6] = {0.04f, 0.08f, 0.15f, 0.3f, 0.6f, 1.2f}; return t[s % 6]; }

  void init() override { baseInit(); retune(0, 0); retune(1, 0); }

  void retune(int s, int oct) {
    const float *sh = shape[s] == 1 ? SHAPE_BAR : shape[s] == 2 ? SHAPE_STRING : SHAPE_MEMBRANE;
    // drums sit an octave below the stock keyboard
    side[s].bank.setShape(mtof(sideNote(s, note[s], oct) - 12 + bend[s]), sh);
    lastSent[s] = bend[s];
  }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    for (int i = 0; i < ui.midiCount; i++) if (ui.midi[i].type == 0xD0) pressure = ui.midi[i].a / 127.0f;
    int sh = shiftSide(ui);
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh < 0) { note[s] = k; retune(s, ui.oct[s]); }
      else if (s == 0) { depthStep[sh] = k; flash(sh, ui.ms, 150); }
      else {
        if (k <= 5) glideStep[sh] = k;
        else if (k <= 8) { shape[sh] = k - 6; retune(sh, ui.oct[sh]); }
        else if (k == 9) strikeOnset[sh] = !strikeOnset[sh];
        else sensStep[sh] = k - 10;
        flash(sh, ui.ms, 150);
      }
    }
    const float dt = 0.002f;
    for (int s = 0; s < 2; s++) {
      if (ui.modeTap[s]) fall[s] = !fall[s];
      if (ui.oct[s] != lastOct[s]) { lastOct[s] = ui.oct[s]; retune(s, ui.oct[s]); }
      float sens = sensStep[s] ? 10.0f : 4.0f;
      float e = clampf(side[s].env.y * sens, 0.0f, 1.0f);
      float depth = (float)(depthStep[s] + 1);
      // onset detection on the input envelope
      bool onset = false;
      if (armed[s] && e > 0.35f) { onset = true; armed[s] = false; }
      if (e < 0.15f) armed[s] = true;
      float g = glideSec(glideStep[s]);
      float k = 1.0f - expf(-dt / g);
      if (!fall[s]) {
        // squeeze follows loudness: fast up, glide down
        float target = e + pressure;
        squeeze[s] += (target > squeeze[s] ? 0.5f : k) * (target - squeeze[s]);
      } else {
        if (onset) squeeze[s] = 1.0f;
        squeeze[s] += k * ((pressure) - squeeze[s]);
      }
      bend[s] = depth * clampf(squeeze[s], 0.0f, 1.5f);
      if (fabsf(bend[s] - lastSent[s]) > 0.03f) retune(s, ui.oct[s]);
      if (onset) { flash(s, ui.ms, 60); if (strikeOnset[s]) { onsetAmp[s] = e; onsetPending[s] = 1; } }
      ui.led[s] = fall[s] ? LED_YELLOW : LED_WHITE;
      ui.ledOn[s] = flashing(s, ui.ms) || squeeze[s] > 0.3f;
    }
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    for (int s = 0; s < 2; s++) if (onsetPending[s]) { onsetPending[s] = 0; side[s].exc.hit(hitGain * (0.5f + 0.5f * onsetAmp[s]), 4.0f); }
    for (int i = 0; i < n; i++) {
      for (int s = 0; s < 2; s++) {
        float in = s ? inR[i] : inL[i];
        side[s].env.process(in * vol);
        (s ? outR : outL)[i] = runSide(s, in, side[s].exc.process());
      }
    }
  }

  int saveState(uint8_t *b, int cap) override {
    if (cap < 14) return 0;
    for (int s = 0; s < 2; s++) {
      uint8_t *p = b + s * 7;
      p[0] = note[s]; p[1] = depthStep[s]; p[2] = glideStep[s]; p[3] = shape[s]; p[4] = fall[s]; p[5] = strikeOnset[s]; p[6] = sensStep[s];
    }
    return 14;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < 14) return;
    for (int s = 0; s < 2; s++) {
      const uint8_t *p = b + s * 7;
      note[s] = p[0] % 12; depthStep[s] = p[1] % 12; glideStep[s] = p[2] % 6; shape[s] = p[3] % 3; fall[s] = p[4]; strikeOnset[s] = p[5]; sensStep[s] = p[6] % 2;
      retune(s, 0);
    }
  }
};

}  // namespace wa

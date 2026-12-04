// 2. KNOT — the resonators played by two shift registers (a Double Knot /
// rungler in the Wingie).  Each side has its own clock + data oscillator and an
// 8-bit register; every clock the 3-bit output strikes a resonator mode, steps
// the pitch, or both.
#pragma once
#include "base.h"

namespace wa {

class Knot : public Base {
 public:
  Rungler reg[2];
  Phasor clk[2], dat[2];
  int note[2] = {0, 7};
  int rateStep[2] = {5, 3};
  int ratioStep[2] = {1, 2};
  int strikeStep[2] = {1, 1};
  int clockSrc[2] = {0, 0};          // 0 internal, 1 input hits, 2 other side
  int behaviour[2] = {0, 0};         // 0 strike modes, 1 melody, 2 both
  int lastOct[2] = {9, 9};
  volatile int pendingTicks[2] = {0, 0};   // control -> audio
  volatile int lastValue[2] = {0, 0};
  bool envHigh[2] = {false, false};
  float pitchOffset[2] = {0, 0};
  uint32_t lastTickMs[2] = {0, 0};

  const char *name() const override { return "Knot"; }
  static float rateHz(int step) { return 0.5f * powf(32.0f, step / 11.0f); }   // 0.5..16 Hz
  static float RATIOS(int i) { static const float r[4] = {0.37f, 0.71f, 1.37f, 2.9f}; return r[i & 3]; }
  static float STEPS(int i) { static const float r[8] = {0, 2, 3, 5, 7, 10, 12, 14}; return r[i & 7]; }
  static float STRIKE_MS(int i) { static const float r[4] = {1.0f, 3.0f, 10.0f, 30.0f}; return r[i & 3]; }

  void init() override {
    baseInit();
    reg[0].reg = 0xB4; reg[1].reg = 0x2D;
    retune(0, 0); retune(1, 0);
  }
  void retune(int s, int oct) {
    side[s].bank.setShape(mtof(sideNote(s, note[s], oct) + pitchOffset[s]), SHAPE_STRING);
  }

  // One register clock on side s (control thread).
  void tick(int s, int oct, uint32_t now) {
    reg[s].clockIn(dat[s].high());
    int v = reg[s].value();
    lastValue[s] = v;
    if (behaviour[s] != 0) { pitchOffset[s] = STEPS(v); retune(s, oct); }
    pendingTicks[s] = pendingTicks[s] + 1;
    lastTickMs[s] = now;
    flash(s, now, 25);
  }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    int sh = shiftSide(ui);
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh < 0) { note[s] = k; retune(s, ui.oct[s]); }
      else if (s == 0) rateStep[sh] = k;
      else {
        if (k <= 2) clockSrc[sh] = k;
        else if (k == 3) reg[sh].loop = !reg[sh].loop;
        else if (k <= 7) ratioStep[sh] = k - 4;
        else strikeStep[sh] = k - 8;
        flash(sh, ui.ms, 150);
      }
    }
    for (int s = 0; s < 2; s++) {
      if (ui.oct[s] != lastOct[s]) { lastOct[s] = ui.oct[s]; retune(s, ui.oct[s]); }
      if (ui.modeTap[s]) {
        behaviour[s] = (behaviour[s] + 1) % 3;
        if (behaviour[s] == 0) { pitchOffset[s] = 0; retune(s, ui.oct[s]); }
      }
    }
    // clocks at control rate (2 ms resolution is plenty for <= 16 Hz)
    const float dt = 0.002f;
    bool fired[2] = {false, false};
    for (int s = 0; s < 2; s++) {
      clk[s].hz = rateHz(rateStep[s]);
      dat[s].hz = clk[s].hz * RATIOS(ratioStep[s]);
      bool internal = clk[s].tick(dt);
      dat[s].tick(dt);
      bool hit = false;
      float e = side[s].env.y;
      bool high = e > 0.12f;
      if (high && !envHigh[s] && ui.ms - lastTickMs[s] > 40) hit = true;
      envHigh[s] = e > 0.06f ? (envHigh[s] || high) : false;
      if (clockSrc[s] == 0 && internal) fired[s] = true;
      if (clockSrc[s] == 1 && hit) fired[s] = true;
    }
    for (int s = 0; s < 2; s++) if (fired[s]) tick(s, ui.oct[s], ui.ms);
    for (int s = 0; s < 2; s++) if (clockSrc[s] == 2 && fired[1 - s]) tick(s, ui.oct[s], ui.ms);

    // colour = behaviour (white strike, yellow melody, purple both); it flashes
    // on every register clock.  A locked loop inverts the flash (lit, dips red).
    static const LedColor cols[3] = {LED_WHITE, LED_YELLOW, LED_PURPLE};
    for (int s = 0; s < 2; s++) {
      ui.led[s] = cols[behaviour[s]];
      ui.ledOn[s] = reg[s].loop ? !flashing(s, ui.ms) : flashing(s, ui.ms);
    }
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    for (int s = 0; s < 2; s++) {
      int t = pendingTicks[s];
      if (t) {
        pendingTicks[s] = 0;
        int v = lastValue[s];
        float amp = 0.35f + 0.65f * (v / 7.0f);
        if (behaviour[s] != 1) {
          // strike the mode picked by the register (and its neighbour on odd values)
          side[s].bank.strike(v, amp * 0.6f);
          if (v & 1) side[s].bank.strike((v + 1) % 9, amp * 0.3f);
        }
        if (behaviour[s] != 0) side[s].exc.hit(amp * hitGain, STRIKE_MS(strikeStep[s]));
        else side[s].exc.hit(amp * hitGain * 0.5f, STRIKE_MS(strikeStep[s]));
      }
    }
    for (int i = 0; i < n; i++) {
      for (int s = 0; s < 2; s++) {
        float in = s ? inR[i] : inL[i];
        side[s].env.process(in * vol);
        (s ? outR : outL)[i] = runSide(s, in, side[s].exc.process());
      }
    }
  }

  int saveState(uint8_t *b, int cap) override {
    if (cap < 16) return 0;
    int k = 0;
    for (int s = 0; s < 2; s++) {
      b[k++] = note[s]; b[k++] = rateStep[s]; b[k++] = ratioStep[s]; b[k++] = strikeStep[s];
      b[k++] = clockSrc[s]; b[k++] = behaviour[s]; b[k++] = reg[s].loop; b[k++] = reg[s].reg;
    }
    return k;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < 16) return;
    int k = 0;
    for (int s = 0; s < 2; s++) {
      note[s] = b[k++] % 12; rateStep[s] = b[k++] % 12; ratioStep[s] = b[k++] % 4; strikeStep[s] = b[k++] % 4;
      clockSrc[s] = b[k++] % 3; behaviour[s] = b[k++] % 3; reg[s].loop = b[k++]; reg[s].reg = b[k++];
      retune(s, 0);
    }
  }
};


}  // namespace wa

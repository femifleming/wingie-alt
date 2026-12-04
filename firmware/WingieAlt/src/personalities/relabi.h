// 5. RELABI — sputtering, almost-a-beat pulses (after John Berndt's relabi and
// the Rollz-5 into Wingie patch in BATH).  Four slow sine LFOs per side are
// summed; every upward zero crossing strikes the resonator, harder when the
// sum is moving fast.  Louder input pushes the LFOs faster ("drama").
#pragma once
#include "base.h"

namespace wa {

class RelabiP : public Base {
 public:
  Relabi gen[2];
  int note[2] = {0, 7};
  int ratioSet[2] = {0, 3};
  int rateStep[2] = {4, 5};
  bool drunk[2] = {false, false};
  int lastOct[2] = {9, 9};
  volatile int pending[2] = {0, 0};
  volatile float pendingAmp[2] = {0, 0};
  float wobble[2] = {0, 0};

  const char *name() const override { return "Relabi"; }

  static const float *ratioPreset(int i) {
    static const float sets[12][4] = {
      {1.0f, 1.618f, 1.414f, 0.75f},   // golden / root-2
      {1.0f, 1.5f, 1.333f, 0.667f},    // just fifths & fourths
      {1.0f, 1.059f, 1.122f, 0.944f},  // semitone beating
      {1.0f, 2.718f, 3.1416f, 0.577f}, // e, pi
      {1.0f, 1.25f, 1.2f, 0.8f},       // 5:4, 6:5
      {1.0f, 3.0f, 5.0f, 7.0f},        // odd harmonics
      {1.0f, 1.01f, 0.99f, 1.02f},     // near unison, slow swells
      {1.0f, 0.5f, 0.333f, 0.25f},     // undertones
      {1.0f, 1.732f, 2.236f, 2.646f},  // sqrt 3, 5, 7
      {1.0f, 7.0f / 4, 11.0f / 8, 13.0f / 8},
      {1.0f, 1.1f, 1.21f, 1.331f},     // compound 10%
      {1.0f, 0.913f, 1.377f, 2.08f},   // arbitrary
    };
    return sets[((i % 12) + 12) % 12];
  }
  static float rateHz(int step) { return 0.25f * powf(32.0f, step / 11.0f); }   // 0.25..8 Hz

  void init() override {
    baseInit();
    gen[0].rng.seed(11); gen[1].rng.seed(23);
    for (int s = 0; s < 2; s++) { setRatios(s); retune(s, 0); }
  }
  void setRatios(int s) { const float *r = ratioPreset(ratioSet[s]); for (int i = 0; i < 4; i++) gen[s].ratio[i] = r[i]; }
  void retune(int s, int oct) { side[s].bank.setShape(mtof(sideNote(s, note[s], oct) + wobble[s]), SHAPE_STRING); }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    int sh = shiftSide(ui);
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh < 0) { note[s] = k; retune(s, ui.oct[s]); }
      else if (s == 0) { ratioSet[sh] = k; setRatios(sh); flash(sh, ui.ms, 150); }
      else { rateStep[sh] = k; flash(sh, ui.ms, 150); }
    }
    for (int s = 0; s < 2; s++) {
      if (ui.modeTap[s]) drunk[s] = !drunk[s];
      if (ui.oct[s] != lastOct[s]) { lastOct[s] = ui.oct[s]; retune(s, ui.oct[s]); }
    }
    const float dt = 0.002f;
    for (int s = 0; s < 2; s++) {
      Relabi &g = gen[s];
      float drama = clampf(side[s].env.y * 4.0f, 0.0f, 2.0f);
      g.base = rateHz(rateStep[s]) * (1.0f + drama);
      g.smear = drunk[s] ? 1.0f : 0.0f;
      float p = g.tick(dt);
      if (p > 0) { pendingAmp[s] = p; pending[s] = 1; flash(s, ui.ms, 30); }
      if (drunk[s]) {   // the summed wave also bends the pitch a little
        float w = g.value * 0.6f;
        if (fabsf(w - wobble[s]) > 0.05f) { wobble[s] = w; retune(s, ui.oct[s]); }
      } else if (wobble[s] != 0) { wobble[s] = 0; retune(s, ui.oct[s]); }
      ui.led[s] = drunk[s] ? LED_YELLOW : LED_WHITE;
      ui.ledOn[s] = flashing(s, ui.ms);
    }
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    for (int s = 0; s < 2; s++) if (pending[s]) { pending[s] = 0; side[s].exc.hit(pendingAmp[s] * hitGain, 2.0f + 6.0f * (1.0f - pendingAmp[s])); }
    for (int i = 0; i < n; i++) {
      for (int s = 0; s < 2; s++) {
        float in = s ? inR[i] : inL[i];
        side[s].env.process(in * vol);
        (s ? outR : outL)[i] = runSide(s, in, side[s].exc.process());
      }
    }
  }

  int saveState(uint8_t *b, int cap) override {
    if (cap < 8) return 0;
    for (int s = 0; s < 2; s++) { b[s * 4] = note[s]; b[s * 4 + 1] = ratioSet[s]; b[s * 4 + 2] = rateStep[s]; b[s * 4 + 3] = drunk[s]; }
    return 8;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < 8) return;
    for (int s = 0; s < 2; s++) { note[s] = b[s * 4] % 12; ratioSet[s] = b[s * 4 + 1] % 12; rateStep[s] = b[s * 4 + 2] % 12; drunk[s] = b[s * 4 + 3]; setRatios(s); retune(s, 0); }
  }
};

}  // namespace wa

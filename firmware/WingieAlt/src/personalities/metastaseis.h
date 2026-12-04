// 6. METASTASEIS — glissando clouds (after Xenakis).  Eighteen single
// resonances (9 per side, alternating) slide in straight lines of pitch from
// chord A (left keyboard) to chord B (right keyboard): a ruled surface in
// sound.  Dust — tiny random strikes — keeps the mass sounding; the louder the
// input, the denser the dust, from single shots to a cloud.
#pragma once
#include "base.h"

namespace wa {

class Metastaseis : public Base {
 public:
  bool chordA[12] = {1, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0};   // diminished
  bool chordB[12] = {0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0};   // cluster
  float pos = 0;             // 0 = at A, 1 = at B
  int dir = 0;               // +1 to B, -1 to A, 0 holding
  bool cycle = false;
  int timeStep = 5;          // gliss time preset
  int densityStep = 3;       // dust floor
  int staggerStep = 4;
  int lastOct[2] = {9, 9};
  int octA = 0, octB = 0;
  float voicePitch[18];
  Dust dust; Rng rng;
  volatile float dustRate = 4.0f;
  float envMax = 0;

  const char *name() const override { return "Metastaseis"; }
  static float glissSeconds(int s) { static const float t[12] = {2, 4, 6, 10, 15, 20, 30, 45, 60, 90, 120, 180}; return t[s % 12]; }
  static float densityHz(int s) { return s == 0 ? 0.0f : 0.5f * powf(400.0f, (s - 1) / 10.0f); }   // 0, 0.5..200/s

  void init() override { baseInit(); dust.rng.seed(99); rng.seed(7); update(); }

  int collect(const bool *ch, int oct, float *out) const {
    int n = 0;
    for (int k = 0; k < 12; k++) if (ch[k]) out[n++] = 48.0f + k + oct * 12;
    if (n == 0) { out[0] = 48.0f + oct * 12; n = 1; }
    return n;
  }

  // Recompute all 18 voice pitches for the current gliss position.
  void update() {
    float a[12], b[12];
    int na = collect(chordA, octA, a), nb = collect(chordB, octB, b);
    float stagger = staggerStep / 11.0f;
    for (int v = 0; v < 18; v++) {
      // spread voices over octaves: each pass through the chord goes up an octave
      float pa = a[v % na] + 12.0f * ((v / na) % 3) - 12.0f;
      float pb = b[v % nb] + 12.0f * ((v / nb) % 3) - 12.0f;
      // each voice starts its line a little later than the one below it
      float offs = stagger * 0.5f * (v / 17.0f);
      float t = clampf((pos - offs) / (1.0f - stagger * 0.5f), 0.0f, 1.0f);
      voicePitch[v] = lerpf(pa, pb, t);
      int s = v & 1, m = v >> 1;
      float f = mtof(voicePitch[v]);
      side[s].bank.setFreq(m, f);
      side[s].bank.setGain(m, f < 16000.0f ? 1.0f : 0.0f);
    }
  }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    int sh = shiftSide(ui);
    bool changed = false;
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh < 0) { bool *ch = s ? chordB : chordA; ch[k] = !ch[k]; changed = true; flash(s, ui.ms, 80); }
      else if (sh == 0 && s == 0) { timeStep = k; flash(0, ui.ms, 150); }
      else if (sh == 0 && s == 1) { densityStep = k; flash(1, ui.ms, 150); }
      else if (sh == 1 && s == 0) { staggerStep = k; changed = true; flash(0, ui.ms, 150); }
      else if (sh == 1 && s == 1) {
        if (k == 0) { pos = 0; dir = 0; }           // jump to A
        else if (k == 1) { pos = 1; dir = 0; }      // jump to B
        else if (k == 2) { dir = 0; }               // freeze where it is
        changed = true; flash(1, ui.ms, 150);
      }
    }
    if (ui.oct[0] != lastOct[0] || ui.oct[1] != lastOct[1]) { lastOct[0] = octA = ui.oct[0]; lastOct[1] = octB = ui.oct[1]; changed = true; }
    if (ui.modeTap[0]) { dir = pos >= 0.5f ? -1 : 1; }
    if (ui.modeTap[1]) { cycle = !cycle; if (cycle && dir == 0) dir = pos >= 0.5f ? -1 : 1; }

    const float dt = 0.002f;
    if (dir != 0) {
      pos += dir * dt / glissSeconds(timeStep);
      if (pos >= 1.0f) { pos = 1.0f; dir = cycle ? -1 : 0; }
      if (pos <= 0.0f) { pos = 0.0f; dir = cycle ? 1 : 0; }
      changed = true;
    }
    if (changed) update();
    float e = (side[0].env.y + side[1].env.y) * 0.5f;
    dustRate = densityHz(densityStep) + e * 1500.0f;
    for (int s = 0; s < 2; s++) {
      ui.led[s] = dir != 0 ? LED_YELLOW : (cycle ? LED_PURPLE : LED_WHITE);
      // left LED brightness ~ how close to A, right ~ to B (blink duty)
      float near = s ? pos : 1.0f - pos;
      ui.ledOn[s] = flashing(s, ui.ms) || ((ui.ms % 400) < (uint32_t)(400 * near));
    }
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    float rate = dustRate;
    for (int i = 0; i < n; i++) {
      float d = dust.tick(rate);
      if (d > 0) {
        int v = dust.rng.below(18);
        side[v & 1].bank.strike(v >> 1, d * 0.35f);
      }
      for (int s = 0; s < 2; s++) {
        float in = s ? inR[i] : inL[i];
        side[s].env.process(in * vol);
        (s ? outR : outL)[i] = runSide(s, in, 0);
      }
    }
  }

  int saveState(uint8_t *b, int cap) override {
    if (cap < 8) return 0;
    uint16_t a = 0, bb = 0;
    for (int k = 0; k < 12; k++) { a |= chordA[k] << k; bb |= chordB[k] << k; }
    b[0] = a & 0xFF; b[1] = a >> 8; b[2] = bb & 0xFF; b[3] = bb >> 8;
    b[4] = timeStep; b[5] = densityStep; b[6] = staggerStep; b[7] = cycle;
    return 8;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < 8) return;
    uint16_t a = b[0] | (b[1] << 8), bb = b[2] | (b[3] << 8);
    for (int k = 0; k < 12; k++) { chordA[k] = (a >> k) & 1; chordB[k] = (bb >> k) & 1; }
    timeStep = b[4] % 12; densityStep = b[5] % 12; staggerStep = b[6] % 12; cycle = b[7];
    update();
  }
};

}  // namespace wa

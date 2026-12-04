// wingie-alt engine: rhythm / event generators shared by several firmwares.
#pragma once
#include "common.h"

namespace wa {

// Rob Hordijk's rungler: an 8-bit shift register clocked by oscillator A whose
// data bit is oscillator B's state (XOR the bit falling off the end unless the
// loop is "closed").  The last three bits form a 3-bit DAC (0..7).
struct Rungler {
  uint8_t reg = 0x5A;
  bool loop = false;      // true: recirculate only -> fixed repeating pattern
  int length = 8;         // 2..8 effective bits
  uint8_t clockIn(bool dataBit) {
    uint8_t last = (reg >> (length - 1)) & 1;
    uint8_t in = loop ? last : (uint8_t)(dataBit ^ last);
    reg = (uint8_t)((reg << 1) | in);   // shorter lengths recirculate from an earlier bit
    return value();
  }
  uint8_t value() const { return reg & 7; }       // 3-bit DAC
  bool bitAt(int i) const { return (reg >> i) & 1; }
};

// Phase oscillator with a square "state" output (for rungler clock / data).
struct Phasor {
  float ph = 0, hz = 1;
  // Returns true on the wrap (a rising clock edge).
  inline bool tick(float dt) { ph += hz * dt; if (ph >= 1.0f) { ph -= floorf(ph); return true; } return false; }
  inline bool high() const { return ph < 0.5f; }
};

// Relabi (John Berndt): summed sine LFOs whose positive-going zero crossings
// become pulses.  The ratio set gives the "almost a beat" feel.
struct Relabi {
  static const int N = 4;
  float ph[N] = {0, 0.31f, 0.62f, 0.13f};
  float ratio[N] = {1.0f, 1.618f, 1.414f, 0.75f};
  float base = 1.5f;      // Hz
  float smear = 0;        // 0..1 slow random drift of each LFO
  float drift[N] = {0};
  float prev = 0, value = 0, slope = 0;
  Rng rng;
  // Advance by dt seconds; returns pulse strength (0 if no crossing).
  float tick(float dt) {
    float sum = 0;
    for (int i = 0; i < N; i++) {
      drift[i] += (rng.bi() * 0.6f - drift[i] * 0.2f) * dt * smear;
      drift[i] = clampf(drift[i], -0.4f, 0.4f);
      ph[i] += base * ratio[i] * (1.0f + drift[i]) * dt;
      ph[i] -= floorf(ph[i]);
      sum += sinf(kTwoPi * ph[i]);
    }
    sum *= 0.25f;
    slope = (sum - prev) / dt;
    float pulse = 0;
    if (prev <= 0 && sum > 0) pulse = clampf(fabsf(slope) / (base * 2.5f), 0.15f, 1.0f);
    prev = sum;
    value = sum;
    return pulse;
  }
};

// Poisson "dust": random impulses with an average rate in Hz.
struct Dust {
  Rng rng;
  inline float tick(float rateHz) {
    float p = rateHz * INV_SR;
    return rng.uni() < p ? rng.uni() : 0.0f;
  }
};

// Short excitation burst (a few ms of decaying noise) used when a firmware
// strikes a resonator by itself instead of from the microphone.
struct Exciter {
  float env = 0, decay = 0.985f;
  Rng rng;
  void hit(float amp, float ms = 3.0f) {
    if (amp > env) env = amp;
    decay = expf(-1.0f / (clampf(ms, 0.2f, 50.0f) * 0.001f * SR));
  }
  inline float process() {
    if (env < 1e-5f) { env = 0; return 0; }
    float y = env * rng.bi();
    env *= decay;
    return y;
  }
};

}  // namespace wa

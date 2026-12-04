// wingie-alt engine: the Wingie resonator.
//
// A C++ port of the stock Wingie2.dsp "controlledModalRotation": each mode is a
// coupled-form (rotation) resonator with rho = 0.001^(1/(t60*SR)), output scaled
// by 2/rho, coefficients refreshed at block rate, and the same anti-feedback
// energy guard (if a mode's energy passes the limit, its input is attenuated and
// its rho clamped to the guard value for the next block).
#pragma once
#include "common.h"

namespace wa {

static const float MODE_MIN_HZ = 16.0f;
static const float MODE_MAX_HZ = 16000.0f;

// Harmonic shapes used across the firmwares (ratios of the fundamental).
static const float SHAPE_STRING[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
// Stock Bar mode: 0.44444 * (i + 1.5)^2
static const float SHAPE_BAR[9] = {1.0f, 2.7778f, 5.4444f, 9.0f, 13.444f, 18.778f, 25.0f, 32.111f, 40.111f};
// Ideal circular membrane (Bessel zeros relative to the (0,1) mode).
static const float SHAPE_MEMBRANE[9] = {1.0f, 1.593f, 2.136f, 2.296f, 2.653f, 2.918f, 3.156f, 3.501f, 3.600f};
// Stock factory Cave bank (Hz, absolute) for reference / fallback.
static const float CAVE_LOW[9] = {62, 115, 218, 411, 777, 1500, 2800, 5200, 11000};

struct Mode {
  float q = 0, p = 0;          // rotation state
  float s = 0, c = 1;          // sin/cos of theta (block-held)
  float rho = 0.999f;          // block-held decay
  float inGain = 1;            // anti-feedback input gain
  float peak = 0;              // energy peak in current block
  float freq = 440, lastFreq = -1;
  float gain = 1;              // per-mode output gain (0 = muted)
  float gainSm = 1;            // smoothed gain (stock mute uses a 0.25 s asr)
};

template <int N>
struct ModalBank {
  Mode m[N];
  float t60 = 5.0f, lastT60 = -1;
  float rhoUser = 0.999f, scale = 2.0f;
  float energyLimit = 1.0f;     // stock: anti_feedback_energy_limit = 1
  float rhoGuard = 0.998435f;   // stock: anti_feedback_rho_guard
  bool antiFeedback = true;
  int blockPos = 0;
  float gainSmA = 1.0f - expf(-1.0f / (0.05f * SR));

  void reset() {
    for (int i = 0; i < N; i++) { m[i].q = m[i].p = 0; m[i].peak = 0; m[i].inGain = 1; }
  }
  void setFreq(int i, float hz) { m[i].freq = clampf(hz, MODE_MIN_HZ, MODE_MAX_HZ); }
  void setGain(int i, float g) { m[i].gain = g; }
  void setDecay(float seconds) { t60 = clampf(seconds, 0.02f, 60.0f); }
  // Tune all modes to fundamental * shape[i]; modes above 16 kHz are muted the
  // same way the stock firmware mutes resonators that hit the ceiling.
  void setShape(float fundamental, const float *shape) {
    for (int i = 0; i < N; i++) {
      float f = fundamental * shape[i];
      m[i].freq = clampf(f, MODE_MIN_HZ, MODE_MAX_HZ);
      m[i].gain = (f > MODE_MAX_HZ) ? 0.0f : 1.0f;
    }
  }

  // Block-rate coefficient refresh (every 32 samples, like modalBlockSize).
  WA_HOT void refresh() {
    if (t60 != lastT60) {
      lastT60 = t60;
      rhoUser = powf(0.001f, 1.0f / (t60 * SR));
      scale = 2.0f / rhoUser;
    }
    for (int i = 0; i < N; i++) {
      Mode &md = m[i];
      if (md.freq != md.lastFreq) {
        md.lastFreq = md.freq;
        float th = kTwoPi * md.freq * INV_SR;
        md.s = sinf(th);
        md.c = cosf(th);
      }
      float overload = md.peak / energyLimit;
      if (overload < 1.0f) overload = 1.0f;
      if (antiFeedback && overload > 1.0f) {
        md.inGain = 1.0f / overload;
        md.rho = rhoUser < rhoGuard ? rhoUser : rhoGuard;
      } else {
        md.inGain = 1.0f;
        md.rho = rhoUser;
      }
      md.peak = 0;
    }
  }

  // One sample: x excites every mode; returns the summed output.
  WA_HOT inline float process(float x) {
    if (blockPos == 0) refresh();
    blockPos = (blockPos + 1) & 31;
    float out = 0;
    for (int i = 0; i < N; i++) {
      Mode &md = m[i];
      md.gainSm += gainSmA * (md.gain - md.gainSm);
      float q = md.rho * (md.s * md.p + md.c * md.q);
      float p = md.inGain * x + md.rho * (md.c * md.p - md.s * md.q);
      md.q = q; md.p = p;
      float e = q * q + p * p;
      if (e > md.peak) md.peak = e;
      out += q * md.gainSm;
    }
    return out * scale;
  }

  // Excite only mode i (used by firmwares that strike single resonators).
  inline void strike(int i, float amount) { m[i].p += amount; }
  inline void strikeAll(float amount) { for (int i = 0; i < N; i++) m[i].p += amount * m[i].gain; }
};

// The stock per-side chain around the resonators:
//   input -> dcblock -> * volume -> * resonator_input_gain -> lowpass 4k
//   -> modes -> * pre_clip -> cubicnl -> * wet * post_clip  (+ dry * (1-mix))
struct SideChain {
  DcBlock dc;
  OnePoleLP lp;
  Smooth volS, mixS;
  float resonatorInputGain = 0.0625f;  // lin2LogGain(0.25)
  float preClip = 0.0613f;             // lin2LogGain(0.2475)
  float postClip = 0.6806f;            // lin2LogGain(0.825)
  SideChain() { lp.setHz(4000.0f); }
  // Apply input fader. Returns the conditioned dry signal (after volume).
  inline float input(float x, float volumeFader) {
    float v = volS.process(volumeFader * volumeFader);
    return dc.process(x) * v;
  }
  inline float toResonator(float dry) { return lp.process(dry * resonatorInputGain); }
  inline float output(float wet, float dry, float mixFader) {
    float mix = mixS.process(mixFader);
    float w = cubicnl(wet * preClip) * postClip;
    return w * mix + dry * (1.0f - mix);
  }
};

}  // namespace wa

// wingie-alt engine: shared DSP helpers.
// Header-only, no Arduino includes, so the same code builds on the ESP32 and on
// the host test harness.
#pragma once
#include <stdint.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef WA_HOT
#define WA_HOT
#endif

namespace wa {

static const float SR = 44100.0f;
static const float INV_SR = 1.0f / 44100.0f;
static const float kPi = 3.14159265358979f;
static const float kTwoPi = 6.28318530717959f;
static const int CONTROL_BLOCK = 16;   // sub-block used by engines that update coefficients

inline float clampf(float x, float lo, float hi) { return x < lo ? lo : (x > hi ? hi : x); }
inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }

// MIDI-style pitch number -> Hz.  Negative numbers give sub-audio rates
// (pitch -36 is about 1 Hz), which Fish uses for LFO and dust rates.
inline float mtof(float p) { return 440.0f * exp2f((p - 69.0f) * (1.0f / 12.0f)); }
inline float ftom(float f) { return 69.0f + 12.0f * log2f(f / 440.0f); }

// One sample of a parabolic sine approximation, input phase in [0,1).
inline float fastSin01(float ph) {
  float x = ph * 2.0f - 1.0f;           // -1..1, sin(pi*x) negated below
  float y = 4.0f * x * (1.0f - fabsf(x));
  y = 0.225f * (y * fabsf(y) - y) + y;  // extra precision pass
  return -y;
}

// Faust ef.cubicnl(drive, 0) as used by the stock Wingie2 output stage.
inline float cubicnl(float x, float drive = 0.01f) {
  const float pregain = 1.0471285f;  // 10^(2*0.01)
  float y = clampf(x * pregain, -1.0f, 1.0f);
  return y - y * y * y * (1.0f / 3.0f);
}

inline float softclip(float x) {
  if (x > 3.0f) return 1.0f;
  if (x < -3.0f) return -1.0f;
  float x2 = x * x;
  return x * (27.0f + x2) / (27.0f + 9.0f * x2);
}

// xorshift32: deterministic, cheap, good enough for audio noise.
struct Rng {
  uint32_t s = 0x9E3779B9u;
  void seed(uint32_t v) { s = v ? v : 0x9E3779B9u; }
  inline uint32_t next() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; }
  inline float uni() { return (next() >> 8) * (1.0f / 16777216.0f); }      // 0..1
  inline float bi() { return uni() * 2.0f - 1.0f; }                         // -1..1
  inline int below(int n) { return n > 0 ? int((next() >> 8) % uint32_t(n)) : 0; }
};

struct DcBlock {
  float x1 = 0, y1 = 0;
  inline float process(float x) { float y = x - x1 + 0.995f * y1; x1 = x; y1 = y; return y; }
  void reset() { x1 = y1 = 0; }
};

struct OnePoleLP {
  float a = 0.5f, y = 0;
  void setHz(float hz) { float w = kTwoPi * clampf(hz, 1.0f, 20000.0f) * INV_SR; a = 1.0f - expf(-w); }
  inline float process(float x) { y += a * (x - y); return y; }
  void reset() { y = 0; }
};

// Parameter smoother for fader / control values (about 20 ms).
struct Smooth {
  float y = 0, a = 0.0023f;
  void setTime(float seconds) { a = 1.0f - expf(-1.0f / (clampf(seconds, 0.0005f, 30.0f) * SR)); }
  inline float process(float target) { y += a * (target - y); return y; }
};

// Faust an.amp_follower(0.025): instant attack, exponential release.
struct AmpFollower {
  float y = 0, rel = expf(-1.0f / (0.025f * 44100.0f));
  void setRelease(float s) { rel = expf(-1.0f / (clampf(s, 0.001f, 10.0f) * SR)); }
  inline float process(float x) { float a = fabsf(x); y = a > y ? a : a + rel * (y - a); return y; }
};

// Rising-edge detector for gate-like signals (> 0.5 counts as high).
struct Edge {
  bool prev = false;
  inline bool rise(float x) { bool h = x > 0.5f; bool r = h && !prev; prev = h; return r; }
};

inline bool finitef(float x) { return x == x && x < 1e30f && x > -1e30f; }

// Fader position (0..1) to resonator decay in seconds, matching the stock
// fscale(0.1, 10, 0.1, 10, x, -3.25) curve closely enough to feel the same.
inline float faderToDecay(float pos) {
  pos = clampf(pos, 0.0f, 1.0f);
  // fscale with curve -3.25: out = 0.1 + 9.9 * pos^(10^(-curve/10))... the
  // Arduino fscale uses pow(x, 10^(curve * -0.1)).
  float c = powf(10.0f, 3.25f * 0.1f);  // curve -3.25 -> exponent 10^(0.325)
  return 0.1f + 9.9f * powf(pos, c);
}

}  // namespace wa

// wingie-alt engine: room-mode listener for "Tuned to the Ground".
//
// The audio thread pushes the input (decimated by 4 to 11025 Hz) into a ring
// buffer.  On core 1, analyse() runs a Hann-windowed Goertzel bank over 1024
// decimated samples (93 ms) at BINS log-spaced frequencies from 50 Hz to
// 4.5 kHz and accumulates power while listening.  pickPeaks() then returns the
// strongest local maxima, refined by parabolic interpolation between bins.
#pragma once
#include "common.h"

namespace wa {

struct RoomListener {
  static const int DECIM = 4;
  static const int FRAME = 1024;
  static const int RING = 4096;
  static const int BINS = 144;          // 24 per octave over 6 octaves
  float lo = 50.0f, hi = 4500.0f;

  // decimator (audio thread)
  float acc = 0; int accN = 0;
  OnePoleLP aa;   // anti-alias before decimation
  float ring[RING];
  volatile int writePos = 0;
  int readPos = 0;

  // analysis (core 1)
  float binHz[BINS];
  float coef[BINS];
  float power[BINS];
  float window[FRAME];
  float frame[FRAME];
  int framesAnalysed = 0;

  void init() {
    memset(ring, 0, sizeof(ring));
    aa.setHz(4800.0f);
    float fsd = SR / DECIM;
    for (int b = 0; b < BINS; b++) {
      binHz[b] = lo * powf(hi / lo, float(b) / (BINS - 1));
      coef[b] = 2.0f * cosf(kTwoPi * binHz[b] / fsd);
    }
    for (int i = 0; i < FRAME; i++) window[i] = 0.5f - 0.5f * cosf(kTwoPi * i / (FRAME - 1));
    clear();
  }
  void clear() { memset(power, 0, sizeof(power)); framesAnalysed = 0; readPos = writePos; }

  // Audio thread.
  inline void push(float x) {
    float y = aa.process(x);
    acc += y;
    if (++accN == DECIM) {
      int w = writePos;
      ring[w] = acc * (1.0f / DECIM);
      writePos = (w + 1) & (RING - 1);
      acc = 0; accN = 0;
    }
  }

  // Core 1. Analyses every complete frame waiting in the ring (hop = FRAME/2).
  int analyse() {
    int done = 0;
    for (;;) {
      int avail = (writePos - readPos) & (RING - 1);
      if (avail < FRAME) break;
      for (int i = 0; i < FRAME; i++) frame[i] = ring[(readPos + i) & (RING - 1)] * window[i];
      readPos = (readPos + FRAME / 2) & (RING - 1);
      for (int b = 0; b < BINS; b++) {
        float s1 = 0, s2 = 0, k = coef[b];
        for (int i = 0; i < FRAME; i++) { float s0 = frame[i] + k * s1 - s2; s2 = s1; s1 = s0; }
        power[b] += s1 * s1 + s2 * s2 - k * s1 * s2;
      }
      framesAnalysed++;
      done++;
    }
    return done;
  }

  // Pick up to n peaks, at least minSep bins apart, strongest first, then
  // returned sorted by frequency.  Returns the number found.
  int pickPeaks(float *outHz, int n, int minSep = 3) {
    bool isPeak[BINS];
    for (int b = 0; b < BINS; b++) {
      float l = b > 0 ? power[b - 1] : 0, r = b < BINS - 1 ? power[b + 1] : 0;
      isPeak[b] = power[b] > 0 && power[b] >= l && power[b] >= r;
    }
    int chosen[32]; int count = 0;
    if (n > 32) n = 32;
    while (count < n) {
      int best = -1; float bp = 0;
      for (int b = 0; b < BINS; b++) {
        if (!isPeak[b]) continue;
        bool near = false;
        for (int c = 0; c < count; c++) if (abs(chosen[c] - b) < minSep) near = true;
        if (near) continue;
        if (power[b] > bp) { bp = power[b]; best = b; }
      }
      if (best < 0) break;
      chosen[count++] = best;
    }
    // sort by bin
    for (int i = 0; i < count; i++)
      for (int j = i + 1; j < count; j++)
        if (chosen[j] < chosen[i]) { int t = chosen[i]; chosen[i] = chosen[j]; chosen[j] = t; }
    for (int i = 0; i < count; i++) {
      int b = chosen[i];
      float hz = binHz[b];
      if (b > 0 && b < BINS - 1) {
        float a = logf(power[b - 1] + 1e-20f), m = logf(power[b] + 1e-20f), c = logf(power[b + 1] + 1e-20f);
        float d = a - 2 * m + c;
        float off = d != 0 ? clampf(0.5f * (a - c) / d, -0.5f, 0.5f) : 0;
        hz = lo * powf(hi / lo, (b + off) / (BINS - 1));
      }
      outHz[i] = hz;
    }
    return count;
  }
};

}  // namespace wa

// wingie-alt engine: Coco-style 8-bit delay and Quantussy-style petal ring.
//
// Like the Ciat-Lonbarde Coco, the buffer length is fixed and "delay time" is
// the clock rate of the 8-bit sampler: slowing the clock lengthens the delay
// and drops the pitch of what is already in the loop.  No interpolation on
// purpose — zero-order hold gives the aliasing grit.
//   skip : jump the read head to a random point
//   flip : reverse the head direction
//   freeze: stop writing; the loop repeats as is
#pragma once
#include "common.h"

namespace wa {

struct Coco {
  int8_t *buf = nullptr;
  int len = 0;
  float pos = 0;          // head position (samples, fractional)
  float rate = 0.5f;      // clock rate relative to SR
  float dir = 1.0f;
  bool freeze = false;
  float feedback = 0.5f;  // amount of the loop written back
  float level = 1.0f;     // output level (verso / inverso)
  int lastIdx = -1;
  float held = 0;         // zero-order held output
  float inAcc = 0; int inCount = 0;   // box average of input between clock ticks
  Rng rng;

  void attach(int8_t *b, int n) { buf = b; len = n; memset(buf, 0, n); pos = 0; lastIdx = -1; }

  static inline int8_t q8(float x) {
    x = clampf(x, -1.0f, 1.0f) * 127.0f;
    return int8_t(x >= 0 ? x + 0.5f : x - 0.5f);
  }
  void skip() { pos = rng.uni() * len; }
  void flip() { dir = -dir; }

  // One sample. x is the input; returns the 8-bit delay output.
  WA_HOT inline float process(float x) {
    if (!buf) return 0;
    inAcc += x; inCount++;
    pos += rate * dir;
    if (pos >= len) pos -= len;
    if (pos < 0) pos += len;
    int idx = int(pos);
    if (idx != lastIdx) {            // clock tick: read the old sample, write the new
      lastIdx = idx;
      held = buf[idx] * (1.0f / 127.0f);
      if (!freeze) {
        float in = inAcc / float(inCount);
        buf[idx] = q8(in + held * feedback);
      }
      inAcc = 0; inCount = 0;
    }
    return held * level;
  }
  // Delay time in seconds for the current rate.
  float seconds() const { return len / (rate * SR); }
};

// Quantussy-ish ring of five triangle "petals".  Each petal's rate is pushed by
// the sign of its neighbour (FLIP-style coupling), which gives the lurching,
// never-quite-periodic slow modulation of the Ciat-Lonbarde original.
struct PetalRing {
  float ph[5] = {0, 0.2f, 0.4f, 0.6f, 0.8f};
  float base[5] = {0.11f, 0.17f, 0.23f, 0.31f, 0.43f};  // Hz
  float out[5] = {0};
  float speed = 1.0f, couple = 0.5f;
  // Call at control rate (dt seconds).
  void step(float dt) {
    for (int i = 0; i < 5; i++) {
      float neighbour = out[(i + 1) % 5];
      float r = base[i] * speed * (1.0f + couple * (neighbour > 0 ? 0.6f : -0.4f));
      ph[i] += r * dt;
      ph[i] -= floorf(ph[i]);
      out[i] = ph[i] < 0.5f ? ph[i] * 4.0f - 1.0f : 3.0f - ph[i] * 4.0f;
    }
  }
};

}  // namespace wa

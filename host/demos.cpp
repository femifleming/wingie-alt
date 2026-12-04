// Renders a short scripted performance of every firmware to demos/*.wav,
// using the exact same personality code that runs on the Wingie.
#include "rig.h"
namespace wa { Store *store = nullptr; void (*sleepMs)(int) = nullptr; volatile float cpuLoad = 0, cpuPeak = 0; }
using namespace wa;
static void quiet(const char *) {}

// A synthetic "place": low traffic rumble, a few resonances of a concrete
// room, and claps / knocks every so often.
struct Place {
  Noise nz; float lp1 = 0, lp2 = 0; double nextClap = 1.0; float clap = 0; float claps = 1.0f;
  float rumble = 0.25f, roomTone = 0.0f;
  float operator()(int side, double t) {
    float n = nz();
    lp1 += 0.01f * (n - lp1); lp2 += 0.01f * (lp1 - lp2);
    float x = lp2 * rumble * 6.0f;
    if (roomTone > 0) x += roomTone * (sinf(2 * kPi * 140 * t) + 0.7f * sinf(2 * kPi * 311 * t) + 0.5f * sinf(2 * kPi * 723 * t) + 0.35f * sinf(2 * kPi * 1650 * t));
    if (side == 0 && t >= nextClap) { clap = claps * (0.4f + 0.6f * (nz() * 0.5f + 0.5f)); nextClap = t + 0.6 + 1.4 * (nz() * 0.5 + 0.5); }
    x += clap * nz(); if (side == 1) clap *= 0.9975f;
    return x * 0.5f;
  }
};

static void finish(Rig &r, const char *path) {
  r.writeWav(path);
  printf("%-40s %5.1f s  rms %.3f  peak %.3f\n", path, r.outL.size() / 44100.0, Rig::rms(r.outL), std::max(Rig::peak(r.outL), Rig::peak(r.outR)));
}

int main() {
  MemStore ms; store = &ms;
  { Rig r(makePersonalityById(1)); Place pl; r.input = [&](int s, double t) { return pl(s, t); };
    r.fader(0, 0.85f); r.fader(1, 0.55f); r.fader(2, 0.7f);
    r.tap(0, 0); r.tap(1, 7); r.shift(0, 0, 5); r.shift(1, 0, 3); r.shift(0, 1, 6); r.shift(1, 1, 6); r.shift(0, 1, 2);
    r.run(6); r.tap(0, 3); r.run(4); r.tapMode(0); r.tapMode(1); pl.claps = 0; pl.rumble = 0.05f; r.run(8); r.shift(0, 1, 1); r.run(4);
    finish(r, "demos/1-wingiequantus.wav"); }
  { Rig r(makePersonalityById(2)); r.fader(1, 0.4f);
    r.tap(0, 0); r.tap(1, 5); r.run(6); r.tapMode(0); r.shift(0, 0, 8); r.run(6); r.tapMode(1); r.tapMode(1); r.shift(1, 1, 3); r.run(8);
    finish(r, "demos/2-knot.wav"); }
  { Rig r(makePersonalityById(3)); r.fader(1, 0.35f); r.run(14); r.tapMode(1); r.run(10);
    finish(r, "demos/3-four-bit-modulo.wav"); }
  { Rig r(makePersonalityById(4)); Place pl; pl.claps = 0.5f; pl.roomTone = 0.03f; r.input = [&](int s, double t) { return pl(s, t); };
    r.fader(1, 0.7f); r.run(4); r.fader(0, 0.0f); r.modeDown(0); r.run(4); r.modeUp(0); r.fader(0, 1.0f); r.run(6);
    pl.roomTone = 0; for (int k = 0; k < 9; k++) { r.shift(1, k & 1, k); r.run(0.6); } r.run(4);
    finish(r, "demos/4-tuned-to-the-ground.wav"); }
  { Rig r(makePersonalityById(5)); r.fader(1, 0.45f); r.tap(0, 2); r.tap(1, 9); r.run(8); r.tapMode(0); r.tapMode(1); r.shift(0, 1, 7); r.run(12);
    finish(r, "demos/5-relabi.wav"); }
  { Rig r(makePersonalityById(6)); Place pl; pl.claps = 0.3f; r.input = [&](int s, double t) { return pl(s, t); };
    r.fader(1, 0.8f); r.shift(0, 0, 4); r.shift(0, 1, 6); r.run(3); r.tapMode(0); r.run(17); r.tapMode(0); r.run(6);
    finish(r, "demos/6-metastaseis.wav"); }
  { Rig r(makePersonalityById(7)); Place pl; pl.rumble = 0.02f; pl.claps = 1.2f; r.input = [&](int s, double t) { return pl(s, t); };
    r.fader(1, 0.4f); r.shift(0, 0, 9); r.shift(1, 0, 6); r.run(10); r.tapMode(0); r.tapMode(1); r.run(10);
    finish(r, "demos/7-talking-drum.wav"); }
  { FishP *f = new FishP(); Rig r(f); Place pl; pl.claps = 0.3f; pl.rumble = 0.1f; r.input = [&](int s, double t) { return pl(s, t); };
    r.fader(1, 0.5f);
    for (int s : {1, 2, 4, 7, 8, 6}) { f->serialLine(("load " + std::to_string(s)).c_str(), quiet); r.run(6); }
    finish(r, "demos/8-fish.wav"); }
}

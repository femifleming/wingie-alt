// Host simulator: drives a Personality exactly like the firmware does
// (control every 2 ms on "core 1", audio in 64-sample blocks on "core 0").
#pragma once
#include <vector>
#include <string>
#include <functional>
#include <map>
#include <chrono>
#include <cstdio>
#include <cmath>
#include "../engine/uibuilder.h"
#include "../personalities/select.h"

namespace wa {

// in-memory store so tests are hermetic
struct MemStore : Store {
  std::map<std::string, std::string> files;
  int read(const char *key, char *buf, int cap) override {
    auto it = files.find(key);
    if (it == files.end()) return -1;
    int n = (int)it->second.size(); if (n > cap) n = cap;
    memcpy(buf, it->second.data(), n);
    return n;
  }
  bool write(const char *key, const char *data, int len) override { files[key] = std::string(data, len); return true; }
  bool remove(const char *key) override { files.erase(key); return true; }
};

struct Rig {
  Personality *p = nullptr;
  UiBuilder ub;
  RawPanel raw;
  Ui ui;
  uint32_t ms = 0;
  double samplePos = 0;
  std::vector<float> outL, outR;
  std::function<float(int, double)> input;   // (side, seconds) -> sample
  std::vector<MidiEvent> midiQueue;
  int saves = 0;
  std::vector<uint8_t> saved;
  double audioSeconds = 0;   // CPU time spent in audio()
  long blocks = 0;

  explicit Rig(Personality *pp) : p(pp) {
    memset(&raw, 0, sizeof raw);
    memset(&ui, 0, sizeof ui);
    raw.fader[0] = 1.0f; raw.fader[1] = 0.5f; raw.fader[2] = 0.5f;
    input = [](int, double) { return 0.0f; };
    p->init();
  }
  ~Rig() { delete p; }

  void press(int s, int k) { raw.key[s][k] = true; }
  void release(int s, int k) { raw.key[s][k] = false; }
  void tap(int s, int k) { press(s, k); run(0.03); release(s, k); run(0.03); }
  void tapMode(int s) { raw.mode[s] = true; run(0.1); raw.mode[s] = false; run(0.03); }
  void modeDown(int s) { raw.mode[s] = true; }
  void modeUp(int s) { raw.mode[s] = false; }
  void shift(int s, int side, int k) { raw.mode[s] = true; run(0.02); tap(side, k); raw.mode[s] = false; run(0.03); }
  void fader(int i, float v) { raw.fader[i] = v; }
  void oct(int s, int o) { raw.oct[s] = o; }
  void midi(uint8_t type, uint8_t a, uint8_t b) { midiQueue.push_back({type, 1, a, b}); }

  // Advance simulated time, interleaving control ticks and audio blocks.
  void run(double seconds, bool record = true) {
    const int N = 64;
    float inL[N], inR[N], oL[N], oR[N];
    double end = samplePos + seconds * 44100.0;
    while (samplePos < end) {
      // control tick every 2 ms (~88 samples); run one before each audio block
      uint32_t nowMs = (uint32_t)(samplePos / 44.1);
      while (ms <= nowMs) {
        raw.ms = ms;
        if (ub.build(raw, ui)) {
          saves++;
          uint8_t buf[512]; int n = p->saveState(buf, sizeof buf);
          saved.assign(buf, buf + n);
        }
        ui.midiCount = 0;
        for (auto &e : midiQueue) if (ui.midiCount < 16) ui.midi[ui.midiCount++] = e;
        midiQueue.clear();
        p->control(ui);
        p->idle();
        ms += 2;
      }
      for (int i = 0; i < N; i++) {
        double t = (samplePos + i) / 44100.0;
        inL[i] = input(0, t); inR[i] = input(1, t);
      }
      auto t0 = std::chrono::steady_clock::now();
      p->audio(inL, inR, oL, oR, N);
      auto t1 = std::chrono::steady_clock::now();
      audioSeconds += std::chrono::duration<double>(t1 - t0).count();
      blocks++;
      if (record) for (int i = 0; i < N; i++) { outL.push_back(oL[i]); outR.push_back(oR[i]); }
      samplePos += N;
    }
  }

  // ---- analysis helpers
  static double rms(const std::vector<float> &v, size_t a = 0, size_t b = SIZE_MAX) {
    if (b > v.size()) b = v.size();
    double s = 0; size_t n = 0;
    for (size_t i = a; i < b; i++) { s += v[i] * v[i]; n++; }
    return n ? std::sqrt(s / n) : 0;
  }
  static double peak(const std::vector<float> &v, size_t a = 0, size_t b = SIZE_MAX) {
    if (b > v.size()) b = v.size();
    double m = 0; for (size_t i = a; i < b; i++) m = std::max(m, (double)std::fabs(v[i]));
    return m;
  }
  static bool allFinite(const std::vector<float> &v) { for (float x : v) if (!std::isfinite(x)) return false; return true; }
  size_t at(double sec) const { return (size_t)(sec * 44100.0); }
  void clear() { outL.clear(); outR.clear(); }

  // Strongest frequency in a window by a fine DFT scan between lo and hi Hz.
  static double dominantHz(const std::vector<float> &v, size_t a, size_t n, double lo, double hi) {
    double best = 0, bestHz = 0;
    for (double f = lo; f <= hi; f *= 1.002) {
      double re = 0, im = 0, w = 2 * M_PI * f / 44100.0;
      for (size_t i = 0; i < n && a + i < v.size(); i++) {
        double win = 0.5 - 0.5 * std::cos(2 * M_PI * i / (n - 1));
        re += v[a + i] * win * std::cos(w * i); im += v[a + i] * win * std::sin(w * i);
      }
      double m = re * re + im * im;
      if (m > best) { best = m; bestHz = f; }
    }
    return bestHz;
  }

  bool writeWav(const char *path, size_t a = 0, size_t b = SIZE_MAX) const {
    if (b > outL.size()) b = outL.size();
    FILE *f = fopen(path, "wb"); if (!f) return false;
    uint32_t n = (uint32_t)(b - a), dataBytes = n * 4, sr = 44100, br = sr * 4;
    uint16_t ch = 2, bits = 16, align = 4, fmt = 1; uint32_t sz = 36 + dataBytes, fmtLen = 16;
    fwrite("RIFF", 1, 4, f); fwrite(&sz, 4, 1, f); fwrite("WAVEfmt ", 1, 8, f);
    fwrite(&fmtLen, 4, 1, f); fwrite(&fmt, 2, 1, f); fwrite(&ch, 2, 1, f); fwrite(&sr, 4, 1, f);
    fwrite(&br, 4, 1, f); fwrite(&align, 2, 1, f); fwrite(&bits, 2, 1, f);
    fwrite("data", 1, 4, f); fwrite(&dataBytes, 4, 1, f);
    for (size_t i = a; i < b; i++) {
      int16_t l = (int16_t)std::lrint(std::max(-1.0f, std::min(1.0f, outL[i])) * 32767);
      int16_t r = (int16_t)std::lrint(std::max(-1.0f, std::min(1.0f, outR[i])) * 32767);
      fwrite(&l, 2, 1, f); fwrite(&r, 2, 1, f);
    }
    fclose(f); return true;
  }
};

// Test inputs
struct Noise { uint32_t s = 12345; float operator()() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (s >> 8) * (2.0f / 16777216.0f) - 1.0f; } };

}  // namespace wa

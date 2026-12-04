// wingie-alt host test suite.  Build + run: tools/test.sh
#include "../host/rig.h"
#include "../engine/roomtune.h"
#include <cstdarg>

namespace wa { Store *store = nullptr; void (*sleepMs)(int) = nullptr; volatile float cpuLoad = 0, cpuPeak = 0; }
using namespace wa;

static int g_pass = 0, g_fail = 0;
static const char *g_test = "";
#define CHECK(cond, ...) do { if (cond) g_pass++; else { g_fail++; printf("  FAIL [%s] %s:%d  ", g_test, __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
#define TEST(name) static void name(); struct Reg_##name { Reg_##name() { tests().push_back({#name, name}); } } reg_##name; static void name()
struct T { const char *name; void (*fn)(); };
static std::vector<T> &tests() { static std::vector<T> t; return t; }

static std::vector<std::string> g_replies;
static void reply(const char *m) { g_replies.push_back(m); }
static bool replied(const char *needle) { for (auto &r : g_replies) if (r.find(needle) != std::string::npos) return true; return false; }

static double near(double a, double b) { return fabs(a - b) / b; }

// =================================================================== engine
TEST(modal_pitch_and_decay) {
  for (float hz : {110.0f, 440.0f, 1000.0f, 3000.0f}) {
    ModalBank<9> b; b.setDecay(1.0f);
    for (int m = 0; m < 9; m++) b.setGain(m, m == 0 ? 1.0f : 0.0f), b.m[m].gainSm = m == 0;
    b.setFreq(0, hz);
    std::vector<float> v; for (int i = 0; i < 88200; i++) v.push_back(b.process(i == 0 ? 0.01f : 0.0f));
    double f = Rig::dominantHz(v, 2000, 8192, hz * 0.8, hz * 1.2);
    CHECK(near(f, hz) < 0.005, "mode at %.0f measured %.2f", hz, f);
    // T60: amplitude 1 s after the start should be ~ -60 dB of the start
    double a0 = Rig::peak(v, 100, 2000), a1 = Rig::peak(v, 44100 - 1000, 44100 + 1000);
    double db = 20 * log10(a1 / a0);
    CHECK(db < -54 && db > -66, "T60 1 s at %.0f Hz: %.1f dB after 1 s", hz, db);
  }
}

TEST(modal_anti_feedback_bounds) {
  double mx[2] = {0, 0};
  for (int g = 0; g < 2; g++) {
    ModalBank<9> b; b.setDecay(10.0f); b.setShape(220, SHAPE_STRING); b.antiFeedback = g == 1;
    for (int i = 0; i < 44100 * 5; i++) { float y = b.process(0.5f * sinf(2 * kPi * 220 * i / SR)); mx[g] = std::max(mx[g], (double)fabs(y)); }
  }
  CHECK(std::isfinite(mx[1]) && mx[1] * 10 < mx[0], "anti-feedback guard holds a resonant overload down (%.1f vs %.1f unguarded)", mx[1], mx[0]);
}

TEST(coco_delay_freeze_flip) {
  static int8_t mem[1000];
  Coco c; c.attach(mem, 1000); c.rate = 1.0f; c.feedback = 0;
  std::vector<float> o;
  for (int i = 0; i < 3000; i++) o.push_back(c.process(i == 10 ? 0.5f : 0.0f));
  int first = -1; for (int i = 11; i < 3000; i++) if (fabs(o[i]) > 0.3f) { first = i; break; }
  CHECK(first >= 1005 && first <= 1015, "impulse returns after one buffer length (at %d)", first);
  // half clock = twice the delay
  Coco c2; c2.attach(mem, 1000); c2.rate = 0.5f; c2.feedback = 0; o.clear();
  for (int i = 0; i < 5000; i++) o.push_back(c2.process(i < 4 ? 0.5f : 0.0f));
  first = -1; for (int i = 10; i < 5000; i++) if (fabs(o[i]) > 0.2f) { first = i; break; }
  CHECK(first >= 1990 && first <= 2020, "half clock doubles delay (at %d)", first);
  // freeze keeps repeating
  Coco c3; c3.attach(mem, 1000); c3.rate = 1.0f; c3.feedback = 0;
  for (int i = 0; i < 1000; i++) c3.process(0.4f * sinf(i * 0.05f));
  c3.freeze = true; double e = 0;
  for (int i = 0; i < 5000; i++) e += fabs(c3.process(0));
  CHECK(e > 1000, "frozen loop keeps sounding (energy %.0f)", e);
  // 8-bit quantisation
  CHECK(fabs(Coco::q8(0.5f) / 127.0f - 0.5f) < 1.0f / 127, "8-bit quantise");
  c3.flip(); CHECK(c3.dir < 0, "flip reverses");
}

TEST(rungler_loop_repeats) {
  Rungler r; r.reg = 0x9D; r.loop = true;
  int seq[32]; for (int i = 0; i < 32; i++) seq[i] = r.clockIn(i % 3 == 0);
  bool periodic = true; for (int i = 0; i < 24; i++) if (seq[i] != seq[i + 8]) periodic = false;
  CHECK(periodic, "locked register repeats every 8 clocks");
  Rungler q; q.reg = 0x9D; q.loop = false; int changes = 0, prev = -1;
  for (int i = 0; i < 64; i++) { int v = q.clockIn((i * 7) % 5 < 2); if (v != prev) changes++; prev = v; }
  CHECK(changes > 10, "open register keeps changing (%d)", changes);
}

TEST(relabi_pulses) {
  Relabi g; g.base = 1.0f; int n = 0;
  for (int i = 0; i < 5000; i++) if (g.tick(0.002f) > 0) n++;
  CHECK(n >= 4 && n <= 40, "relabi at 1 Hz gives a handful of pulses in 10 s (%d)", n);
}

TEST(room_listener_finds_modes) {
  RoomListener *L = new RoomListener(); L->init();
  Noise nz; const float f[3] = {180.0f, 523.0f, 1250.0f};
  for (int i = 0; i < 44100 * 2; i++) {
    float x = 0.02f * nz();
    for (float hz : f) x += 0.1f * sinf(2 * kPi * hz * i / SR);
    L->push(x);
    if ((i & 1023) == 0) L->analyse();
  }
  L->analyse();
  float found[9]; int n = L->pickPeaks(found, 3, 3);
  CHECK(n == 3, "three peaks found (%d)", n);
  for (int k = 0; k < 3 && k < n; k++) CHECK(near(found[k], f[k]) < 0.02, "peak %d: want %.0f got %.1f", k, f[k], found[k]);
  delete L;
}

TEST(ui_builder_taps_long_shift_save) {
  UiBuilder ub; RawPanel p; memset(&p, 0, sizeof p); Ui ui;
  auto step = [&](uint32_t ms) { p.ms = ms; return ub.build(p, ui); };
  step(0); p.mode[0] = true; step(10); p.mode[0] = false; step(200);
  CHECK(ui.modeTap[0], "short press = tap");
  p.mode[0] = true; step(300); step(1000); CHECK(ui.modeLong[0], "long hold flagged at 600 ms");
  p.mode[0] = false; step(1100); CHECK(!ui.modeTap[0], "long hold is not a tap");
  p.mode[1] = true; step(1200); p.key[0][3] = true; step(1210); CHECK(ui.keyDown[0][3] && ui.mode[1], "key while mode held");
  p.key[0][3] = false; p.mode[1] = false; step(1300); CHECK(!ui.modeTap[1], "shift use suppresses tap");
  p.mode[0] = p.mode[1] = true; step(2000); bool fired = false;
  for (uint32_t t = 2000; t < 5200; t += 50) fired |= step(t);
  CHECK(fired, "both held 3 s = save");
  p.mode[0] = p.mode[1] = false; step(5300); CHECK(!ui.modeTap[0] && !ui.modeTap[1], "no tap after save");
}

// =================================================================== fish
static FishP *fishRig(Rig *&r) { FishP *f = new FishP(); r = new Rig(f); return f; }

TEST(fish_compile_errors) {
  struct C { const char *src, *want; } cases[] = {
    {"{ (out (flute 60)) }", "unknown word 'flute'"},
    {"{ (out (sine 60) }", "missing )"},
    {"{ (out (sine)) }", "reads a name never given"},
    {"{ (out (sine 60 1 2 3)) }", "takes"},
    {"{ (out (ring (mic) 40) (ringb (mic) 41) (ringc (mic) 42) (ringd (mic) 43) (ringe (mic) 44)) }", "only 4 rings"},
    {"{ (out (coco (mic)) (cocob (mic)) (cococ (mic))) }", "only 2 cocos"},
    {"{ out }", "expected ("},
    {"{ }", "empty program"},
  };
  for (auto &c : cases) {
    fish::Program *p = new fish::Program(); fish::Error e; fish::Compiler cc(c.src, *p, e);
    bool ok = cc.compile();
    CHECK(!ok && strstr(e.msg, c.want), "'%s' -> '%s' (got '%s')", c.src, c.want, e.msg);
    delete p;
  }
  fish::Program *p = new fish::Program(); fish::Error e;
  fish::Compiler cc("{\n  (out\n    (sine 60 (blah)))\n}", *p, e); cc.compile();
  CHECK(e.line == 3, "error reports the right line (%d)", e.line);
  delete p;
}

TEST(fish_every_word_runs) {
  MemStore ms; store = &ms;
  for (int w = 0; w < fish::NUM_WORDS; w++) {
    const fish::WordInfo &wi = fish::WORDS[w];
    if (wi.op == fish::OP_JUMP) continue;
    std::string prog = "{ (out (times 0.1 (" + std::string(wi.name);
    int n = std::max<int>(wi.minArgs, wi.maxArgs < 0 ? wi.minArgs + 2 : std::min<int>(wi.maxArgs, wi.minArgs + 1));
    for (int i = 0; i < n; i++) prog += i == 0 ? " (sine 30)" : " 48";
    prog += "))) }";
    Rig *r; FishP *f = fishRig(r); g_replies.clear();
    Noise nz; r->input = [&](int, double) { return nz() * 0.1f; };
    f->serialLine(prog.c_str(), reply);
    CHECK(replied("ok"), "%s compiles: %s", prog.c_str(), g_replies.empty() ? "" : g_replies[0].c_str());
    r->run(0.5);
    CHECK(Rig::allFinite(r->outL) && Rig::peak(r->outL) <= 1.0, "(%s) output finite and bounded", wi.name);
    delete r;
  }
}

TEST(fish_pitch_and_feedback) {
  MemStore ms; store = &ms;
  Rig *r; FishP *f = fishRig(r);
  f->serialLine("{ (out (times 0.3 (sine 69))) }", reply); r->run(1.0);
  CHECK(near(Rig::dominantHz(r->outL, 10000, 16384, 300, 600), 440) < 0.005, "(sine 69) is 440 Hz");
  delete r;
  fishRig(r)->serialLine("{ (out (times 0.2 (sine -36))) }", reply); r->run(3.0);
  int zc = 0; for (size_t i = r->at(0.5); i + 1 < r->at(2.5); i++) if (r->outL[i] <= 0 && r->outL[i + 1] > 0) zc++;
  CHECK(zc >= 1 && zc <= 3, "(sine -36) is about 1 Hz (%d cycles in 2 s)", zc);
  delete r;
  // feedback through a reference: a leaky loop rings on after the pulse
  g_replies.clear();
  fishRig(r)->serialLine("{ (out (times 0.2 (leak (plus (pulse -40) (times 0.97 (leak))) 120))) }", reply);
  CHECK(replied("ok"), "feedback program compiles");
  r->run(2.0);
  CHECK(Rig::allFinite(r->outL) && Rig::rms(r->outL) > 1e-4, "feedback produces signal (rms %.5f)", Rig::rms(r->outL));
  delete r;
}

TEST(fish_sequencing_words) {
  MemStore ms; store = &ms;
  // togo steps 1,2,3 on a 10 Hz pulse; output = value/10 so we can read it
  auto top = [](FishP *f) { fish::Program *p = f->progs[f->active]; return p->nodes[p->tops[0]].buf[0]; };
  Rig *r; FishP *f = fishRig(r); f->serialLine("{ (out (togo (pulse 3.3) 0 1 2 3)) }", reply);
  std::vector<int> seen; for (int i = 0; i < 100; i++) { r->run(0.01); int v = (int)lrint(top(f)); if (seen.empty() || seen.back() != v) seen.push_back(v); }
  bool order = seen.size() >= 6; for (size_t i = 1; i < seen.size(); i++) if (seen[i] != (seen[i - 1] % 3) + 1) order = false;
  CHECK(order, "togo cycles 1 2 3 (%zu changes)", seen.size());
  delete r;
  f = fishRig(r); f->serialLine("{ (out (count (pulse 3.3) 4)) }", reply);
  float mx = 0; for (int i = 0; i < 100; i++) { r->run(0.01); mx = std::max(mx, top(f)); }
  CHECK(fabs(mx - 3) < 0.01, "count 4 reaches 3 (max %.3f)", mx);
  delete r;
  f = fishRig(r); f->serialLine("{ (out (quant 61.4 0 4 7)) }", reply); r->run(0.05);
  CHECK(fabs(top(f) - 60) < 0.01, "quant 61.4 to C major triad = 60 (%.2f)", top(f));
  delete r;
  f = fishRig(r); f->serialLine("{ (out (flip (pulse 3.3))) }", reply);
  int flips = 0; float prev = 0; for (int i = 0; i < 100; i++) { r->run(0.01); if (top(f) != prev) flips++; prev = top(f); }
  CHECK(flips >= 8 && flips <= 12, "flip toggles on each pulse (%d)", flips);
  delete r;
}

TEST(fish_nan_guard) {
  MemStore ms; store = &ms;
  Rig *r; FishP *f = fishRig(r);
  f->serialLine("{ (out (times 1e30 1e30 (noise))) }", reply);
  r->run(0.2);
  CHECK(Rig::allFinite(r->outL), "inf is caught");
  CHECK(f->vm.nanResets > 0, "nan guard counted resets (%d)", f->vm.nanResets);
  delete r;
}

TEST(fish_serial_and_slots) {
  MemStore ms; store = &ms;
  Rig *r; FishP *f = fishRig(r); g_replies.clear();
  f->serialLine("ls", reply);
  CHECK(g_replies.size() == 12 && replied("pleasantly drunk"), "ls lists 12 slots with titles");
  g_replies.clear();
  f->serialLine("{ ; my test", reply);
  f->serialLine("  (out (times 0.2 (sine 57))) }", reply);
  CHECK(replied("ok"), "multi-line program compiles");
  f->serialLine("save 5", reply); CHECK(replied("saved to slot 5"), "save");
  f->serialLine("load 0", reply); CHECK(f->slot == 0, "load 0");
  g_replies.clear(); f->serialLine("cat 5", reply); CHECK(replied("my test"), "cat shows saved text");
  f->serialLine("load 5", reply); r->run(0.5);
  CHECK(near(Rig::dominantHz(r->outL, r->outL.size() - 8192, 8192, 150, 300), 220) < 0.01, "slot 5 runs the saved program");
  f->serialLine("rm 5", reply); g_replies.clear(); f->serialLine("cat 5", reply);
  CHECK(replied("underpass") || !replied("my test"), "rm restores factory");
  g_replies.clear(); f->serialLine("{ (out (nope)) }", reply);
  CHECK(replied("error 1:"), "errors report line:col");
  CHECK(f->slot == 5, "a bad program keeps the old one running");
  g_replies.clear(); f->serialLine("words", reply); CHECK((int)g_replies.size() == fish::NUM_WORDS, "words lists the dictionary");
  g_replies.clear(); f->serialLine("stat", reply); CHECK(replied("nodes"), "stat");
  delete r;
}

TEST(fish_overload_falls_back) {
  MemStore ms; store = &ms;
  Rig *r; FishP *f = fishRig(r);
  f->serialLine("{ (out (times 0.2 (sine 57))) }", reply); r->run(0.2);
  f->serialLine("{ (out (times 0.2 (sine 69))) }", reply); r->run(0.2);
  f->cpuOverload(); r->run(0.5);
  CHECK(near(Rig::dominantHz(r->outL, r->outL.size() - 8192, 8192, 150, 600), 220) < 0.01, "overload reverts to the previous program");
  CHECK(f->overloadNotice, "and flags a notice for the serial port");
  f->cpuOverload(); r->clear(); r->run(0.3);
  CHECK(Rig::peak(r->outL) < 1e-3, "a second overload goes silent");
  delete r;
}

TEST(fish_panel_navigation) {
  MemStore ms; store = &ms;
  Rig *r; FishP *f = fishRig(r);
  r->run(0.2);
  int s0 = f->slot;
  r->tapMode(0); CHECK(f->slot == (s0 + 1) % 12, "Mode L tap = next program (%d)", f->slot);
  r->tapMode(1); CHECK(f->slot == s0, "Mode R tap = previous program");
  r->shift(0, 0, 7); CHECK(f->slot == 7, "hold Mode L + left key 7 loads slot 7 (%d)", f->slot);
  f->serialLine("{ (jump (pulse -20) 3) (out (sine 60)) }", reply);
  r->run(1.0);
  CHECK(f->slot == 3, "(jump trig 3) loads slot 3 (%d)", f->slot);
  delete r;
}

TEST(fish_factory_programs) {
  // Self-playing programs must sound with no input; input programs must be
  // silent without input and sound with it.  All must stay finite and < 1.
  const bool selfPlaying[12] = {false, true, true, true, true, false, true, true, true, false, false, false};
  for (int s = 0; s < 12; s++) {
    MemStore ms; store = &ms;
    for (int pass = 0; pass < 2; pass++) {
      Rig *r; FishP *f = fishRig(r); g_replies.clear();
      Noise nz; r->input = [&](int, double) { return pass ? nz() * 0.05f : 0.0f; };
      f->serialLine(("load " + std::to_string(s)).c_str(), reply);
      CHECK(replied("ok"), "factory %d compiles", s);
      r->raw.key[0][0] = false;
      r->run(6.0);
      double rl = Rig::rms(r->outL, r->at(1)), rr = Rig::rms(r->outR, r->at(1));
      double pk = std::max(Rig::peak(r->outL), Rig::peak(r->outR));
      bool finite = Rig::allFinite(r->outL) && Rig::allFinite(r->outR);
      CHECK(finite && pk < 0.999, "factory %d (%s) finite, peak %.3f", s, FISH_FACTORY[s].name, pk);
      if (pass == 0 && selfPlaying[s]) CHECK(rl + rr > 0.004, "factory %d (%s) plays by itself (rms %.4f %.4f)", s, FISH_FACTORY[s].name, rl, rr);
      if (pass == 0 && !selfPlaying[s]) CHECK(rl + rr < 1e-3, "factory %d (%s) silent without input (%.5f)", s, FISH_FACTORY[s].name, rl + rr);
      if (pass == 1) CHECK(rl + rr > 0.004 && rl + rr < 0.6, "factory %d (%s) level with input (rms %.4f %.4f)", s, FISH_FACTORY[s].name, rl, rr);
      if (pass == 1) printf("    factory %2d %-30s rms %.3f %.3f  peak %.3f  cost %d\n", s, FISH_FACTORY[s].name, rl, rr, pk, f->progs[f->active]->cost);
      delete r;
    }
  }
}

// =================================================================== personalities
TEST(all_personalities_safe) {
  for (int id = 1; id <= 8; id++) {
    MemStore ms; store = &ms;
    for (int pass = 0; pass < 3; pass++) {
      Rig r(makePersonalityById(id));
      Noise nz;
      // pass 0 silence, 1 noise, 2 loud clipped noise + every fader extreme
      r.input = [&](int, double) { return pass == 0 ? 0.0f : (pass == 1 ? nz() * 0.05f : std::max(-1.0f, std::min(1.0f, nz() * 3.0f))); };
      if (pass == 2) { r.fader(0, 1); r.fader(1, 1); r.fader(2, 1); }
      r.run(3.0);
      for (int k = 0; k < 12; k++) { r.tap(0, k); r.tap(1, 11 - k); }
      r.tapMode(0); r.tapMode(1); r.run(2.0);
      for (int k = 0; k < 12; k++) { r.shift(0, 0, k); r.shift(0, 1, k); r.shift(1, 0, k); r.shift(1, 1, k); }
      r.oct(0, 1); r.oct(1, -1); r.run(2.0);
      double pk = std::max(Rig::peak(r.outL), Rig::peak(r.outR));
      CHECK(Rig::allFinite(r.outL) && Rig::allFinite(r.outR), "%s pass %d finite", r.p->name(), pass);
      CHECK(pk <= 1.0, "%s pass %d bounded (peak %.3f)", r.p->name(), pass, pk);
    }
  }
}

TEST(state_save_roundtrip) {
  for (int id = 1; id <= 7; id++) {
    MemStore ms; store = &ms;
    Rig a(makePersonalityById(id));
    for (int k = 0; k < 5; k++) { a.tap(0, 2 * k + 1); a.shift(0, 1, k + 3); }
    a.modeDown(0); a.modeDown(1); a.run(3.2); a.modeUp(0); a.modeUp(1); a.run(0.1);
    CHECK(a.saves == 1 && !a.saved.empty(), "%s: both Mode 3 s saves (%d, %zu bytes)", a.p->name(), a.saves, a.saved.size());
    Rig b(makePersonalityById(id));
    b.p->loadState(a.saved.data(), (int)a.saved.size());
    uint8_t buf[512]; int n = b.p->saveState(buf, sizeof buf);
    CHECK(n == (int)a.saved.size() && !memcmp(buf, a.saved.data(), n), "%s: state survives a reload", a.p->name());
  }
}

static std::vector<float> impulseIn(Rig &r, int side, double at) {
  (void)r; (void)side; (void)at; return {};
}

TEST(wingiequantus_behaviour) {
  Rig r(makePersonalityById(1)); auto *w = (Wingiequantus *)r.p;
  r.tap(0, 9);   // A
  CHECK(w->note[0] == 9, "left key sets note");
  CHECK(near(w->side[0].bank.m[0].freq, mtof(57)) < 0.001, "string fundamental A3");
  r.shift(0, 0, 0); CHECK(w->rateStep[0] == 0, "Mode L + left key 0 = slowest clock");
  r.shift(1, 1, 5); CHECK(w->fbStep[1] == 1, "Mode R + right key 5 = feedback 1");
  // freeze keeps sound after the input stops
  Noise nz; r.input = [&](int, double t) { return t < 3.5 ? nz() * 0.1f : 0.0f; };
  r.shift(0, 0, 11); r.run(2.0); r.tapMode(0);
  CHECK(w->coco[0].freeze, "Mode L tap freezes the left delay");
  r.fader(1, 0.0f); r.clear(); r.run(3.0);
  double tail = Rig::rms(r.outL, r.at(2.0));
  CHECK(tail > 1e-3, "frozen loop keeps playing after input stops (rms %.4f)", tail);
}

TEST(knot_behaviour) {
  Rig r(makePersonalityById(2)); auto *k = (Knot *)r.p;
  r.run(4.0);
  CHECK(Rig::rms(r.outL, r.at(1)) > 0.003, "Knot plays by itself (rms %.4f)", Rig::rms(r.outL, r.at(1)));
  r.shift(0, 1, 3); CHECK(k->reg[0].loop, "Mode L + right key 3 locks the register");
  r.tapMode(0); CHECK(k->behaviour[0] == 1, "Mode L tap: strike -> melody");
  std::vector<int> vals; for (int i = 0; i < 40; i++) { r.run(0.02); }
  (void)vals;
  r.shift(1, 1, 1); CHECK(k->clockSrc[1] == 1, "right side clocked by input hits");
}

TEST(fourbit_behaviour) {
  Rig r(makePersonalityById(3)); auto *f = (FourBit *)r.p;
  int ones = __builtin_popcountll(f->pattern);
  CHECK(ones > 16 && ones < 48, "default pattern is noise-like (%d ones)", ones);
  r.run(9.0);   // 64 steps + margin
  CHECK(f->v[0].pass >= 1 && f->v[2].pass >= 0, "loops advance (violin pass %d)", f->v[0].pass);
  CHECK(f->v[0].loopLen == 64 && f->v[1].loopLen == 68 && f->v[2].loopLen == 72, "loop lengths 4, 4 1/4, 4 1/2 bars");
  CHECK(Rig::rms(r.outL, r.at(1)) > 0.002, "plays by itself (%.4f)", Rig::rms(r.outL, r.at(1)));
  // capture a new pattern from a square-wave input (sign pattern)
  uint64_t before = f->pattern;
  Noise nz; r.input = [&](int, double) { return nz() * 0.2f; };
  r.tapMode(0); CHECK(f->capturing, "Mode L tap starts capture");
  r.run(2.5); CHECK(!f->capturing && f->pattern != before, "capture produced a new pattern");
  r.tapMode(1); CHECK(f->movement == 1, "Mode R = movement II");
  double sps2 = f->stepsPerSecond();
  CHECK(fabs(sps2 - 12.0) < 0.01, "movement II is triplets: 12 steps/s at 120 (%.2f)", sps2);
  r.tapMode(1); CHECK(f->movement == 2 && f->v[0].loopLen == 12, "movement III starts with a 3-beat loop");
  r.input = [](int, double) { return 0.0f; };
  r.run(170.0, false);
  CHECK(f->movement == 3, "movement III dissolves to silence (movement %d, seq %d, collapse %.2f)", f->movement, f->seqPasses, f->collapse);
  r.tapMode(1); CHECK(f->movement == 0, "Mode R after the end restarts movement I");
}

TEST(ground_behaviour) {
  Rig r(makePersonalityById(4)); auto *g = (Ground *)r.p;
  const float want[4] = {150.0f, 330.0f, 780.0f, 1700.0f};
  Noise nz;
  r.input = [&](int, double t) { float x = 0.01f * nz(); for (float hz : want) x += 0.08f * sinf(2 * kPi * hz * t); return x; };
  r.fader(0, 0.0f);   // listen dry
  r.modeDown(0); r.run(3.0); CHECK(g->listening, "long Mode L hold = listening");
  r.modeUp(0); r.run(0.05); CHECK(!g->listening, "release locks in");
  for (int s = 0; s < 2; s++)
    for (float hz : want) {
      double best = 1;
      for (int m = 0; m < 9; m++) best = std::min(best, near(g->rooms[g->slot][s][m], hz));
      CHECK(best < 0.02, "side %d tuned to %.0f Hz (closest off by %.1f%%)", s, hz, best * 100);
    }
  r.tap(0, 2); CHECK(g->mute[0][2], "key 2 mutes mode 2");
  r.tapMode(1); CHECK(g->slot == 1, "Mode R tap = next room");
  r.tapMode(0); CHECK(g->sitting, "Mode L tap = sitting in a room");
}

TEST(relabi_behaviour) {
  Rig r(makePersonalityById(5)); auto *p = (RelabiP *)r.p;
  r.run(5.0); CHECK(Rig::rms(r.outL, r.at(1)) > 0.003, "plays by itself");
  r.tapMode(0); CHECK(p->drunk[0], "Mode L tap = drunk");
  r.shift(0, 1, 11); CHECK(p->rateStep[0] == 11, "Mode L + right key 11 = fastest");
  r.shift(1, 0, 6); CHECK(p->ratioSet[1] == 6, "Mode R + left key 6 = ratio set 6");
}

TEST(metastaseis_behaviour) {
  Rig r(makePersonalityById(6)); auto *m = (Metastaseis *)r.p;
  r.shift(0, 0, 0);   // 2 s gliss
  r.tapMode(0); CHECK(m->dir == 1, "Mode L starts the glissando");
  r.run(2.5);
  CHECK(m->pos == 1.0f && m->dir == 0, "arrives at chord B (pos %.2f)", m->pos);
  float a[12], b[12]; int nb = m->collect(m->chordB, 0, b); (void)a;
  bool onB = false; for (int i = 0; i < nb; i++) if (fabs(m->voicePitch[0] - (b[0] - 12)) < 0.01) onB = true;
  CHECK(onB, "voice 0 sits on chord B (%.2f)", m->voicePitch[0]);
  r.tapMode(0); r.run(2.5); CHECK(m->pos == 0.0f, "and back to A");
  r.tap(1, 4); CHECK(m->chordB[4], "right key toggles chord B notes");
  r.tapMode(1); CHECK(m->cycle, "Mode R = continuous cycle");
  r.run(3.0); CHECK(Rig::rms(r.outL, r.at(1)) > 0.001, "dust keeps it sounding");
}

TEST(talkingdrum_behaviour) {
  Rig r(makePersonalityById(7)); auto *d = (TalkingDrum *)r.p;
  r.shift(0, 0, 11);   // 12 semitones depth
  Noise nz; float amp = 0.02f;
  r.input = [&](int, double) { return nz() * amp; };
  r.run(2.0); float quiet = d->bend[0];
  amp = 0.5f; r.run(2.0); float loud = d->bend[0];
  CHECK(loud > quiet + 3, "louder input bends higher (%.2f -> %.2f st)", quiet, loud);
  r.tapMode(0); CHECK(d->fall[0], "Mode L tap = fall mode");
}

int main(int argc, char **argv) {
  MemStore ms; store = &ms;
  for (auto &t : tests()) {
    if (argc > 1 && !strstr(t.name, argv[1])) continue;
    g_test = t.name;
    int before = g_fail;
    auto t0 = std::chrono::steady_clock::now();
    t.fn();
    double dt = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
    printf("%s %-36s %.2fs\n", g_fail == before ? "ok  " : "FAIL", t.name, dt);
  }
  printf("\n%d checks passed, %d failed\n", g_pass, g_fail);
  return g_fail ? 1 : 0;
}

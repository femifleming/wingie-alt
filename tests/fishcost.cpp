// Measures the host cost of every Fish word (per instance, per 64-sample
// block) relative to the stock Wingie2 DSP, to calibrate fish::WORDS[].cost.
#include <faust/dsp/dsp.h>
#include <faust/gui/MapUI.h>
#include <faust/gui/meta.h>
#include "stock/stock_dsp.h"
#include "../host/rig.h"
namespace wa { Store *store = nullptr; void (*sleepMs)(int) = nullptr; volatile float cpuLoad = 0, cpuPeak = 0; }
using namespace wa;
static void quiet(const char *) {}
static double fishUs(const std::string &prog) {
  MemStore ms; store = &ms;
  FishP *f = new FishP(); Rig r(f);
  Noise nz; r.input = [&](int, double) { return nz() * 0.1f; };
  bool ok = true; f->serialLine(prog.c_str(), [](const char *m) { if (strncmp(m, "ok", 2)) printf("!! %s\n", m); });
  (void)ok; r.run(0.2, false); r.audioSeconds = 0; r.blocks = 0;
  r.run(6.0, false);
  return r.audioSeconds / r.blocks * 1e6;
}
int main() {
  StockDsp d; d.init(44100); MapUI ui; d.buildUserInterface(&ui);
  ui.setParamValue("mode0", 1); ui.setParamValue("mode1", 1);
  float inL[64], inR[64], oL[64], oR[64]; float *ins[2] = {inL, inR}, *outs[2] = {oL, oR};
  Noise nz; long blocks = 44100 * 10 / 64;
  auto t0 = std::chrono::steady_clock::now();
  for (long b = 0; b < blocks; b++) { for (int i = 0; i < 64; i++) { inL[i] = nz() * 0.1f; inR[i] = nz() * 0.1f; } d.compute(64, ins, outs); }
  double stock = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() / blocks * 1e6;
  double base = fishUs("{ (out (mic)) }");
  printf("stock %.3f us/block, fish baseline %.3f\n", stock, base);
  const int K = 8;
  for (int w = 0; w < fish::NUM_WORDS; w++) {
    const fish::WordInfo &wi = fish::WORDS[w];
    if (wi.op == fish::OP_JUMP || !strcmp(wi.name, "+") || !strcmp(wi.name, "-") || !strcmp(wi.name, "*") || !strcmp(wi.name, "/")) continue;
    int k = wi.op == fish::OP_RING ? 4 : (wi.op == fish::OP_COCO ? 2 : K);
    std::string prog = "{ (out (plus";
    for (int j = 0; j < k; j++) {
      prog += " (times 0.01 (" + std::string(wi.name) + std::string(1, 'a' + j);
      int n = std::max<int>(wi.minArgs, wi.maxArgs < 0 ? wi.minArgs + 2 : std::min<int>(wi.maxArgs, wi.minArgs + 1));
      if (wi.op == fish::OP_RING) n = 3;
      for (int i = 0; i < n; i++) prog += i == 0 ? " (mic)" : " 48";
      prog += "))";
    }
    prog += ")) }";
    double us = fishUs(prog);
    double per = (us - base) / k;
    // cost units: 1000 = stock DSP cost
    printf("%-8s %7.3f us/instance  -> cost %4d   (declared %d)\n", wi.name, per, (int)ceil(per / stock * 1000), wi.cost);
  }
  printf("baseline cost %d\n", (int)ceil(base / stock * 1000));
  printf("\nfactory programs and a maximal program: declared cost vs measured\n");
  std::vector<std::string> progs;
  for (int s = 0; s < 12; s++) progs.push_back(FISH_FACTORY[s].src);
  progs.push_back("{ (left (plus (ring (plus (mic) (times 6 (dust (wheel -30 20 -10)))) (plus (note) (times 12 (rungler (pulse -10) (square -7)))) 0) (coco (ring) (wheelb -50 0.4 0.5) 0.6))) (right (plus (ringb (plus (micb) (times 6 (dustb -12))) (plus (noteb) (times 7 (runglerb (pulseb -11) (squareb -8)))) 1) (cocob (ringb) 0.4 0.6))) (out (times 0.3 (ringc (relabi -20) (haze (dustc -40) 40 60 1) 2))) (out (times 0.3 (ringd (dustd -15) 36 3))) }");
  int bad = 0;
  for (auto &p : progs) {
    MemStore ms; store = &ms; fish::Program *pr = new fish::Program(); fish::Error e; fish::Compiler c(p.c_str(), *pr, e);
    if (!c.compile()) { printf("  compile error: %s\n", e.msg); continue; }
    double us = fishUs(p);
    double meas = us / stock * 1000;
    printf("  cost %4d   measured %4.0f   (%.2fx stock)  %s\n", pr->cost, meas, us / stock, pr->cost >= meas * 0.97 ? "ok" : "UNDER-ESTIMATE");
    if (pr->cost < meas * 0.97) bad++;
    delete pr;
  }
  return bad ? 1 : 0;
}

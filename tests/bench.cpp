// Compares the host cost and output level of each personality with the stock
// Wingie2 Faust DSP (generated from the original Wingie2.dsp).
#include <faust/dsp/dsp.h>
#include <faust/gui/MapUI.h>
#include <faust/gui/meta.h>
#include "stock/stock_dsp.h"
#include "../host/rig.h"
namespace wa { Store *store = nullptr; void (*sleepMs)(int) = nullptr; volatile float cpuLoad = 0, cpuPeak = 0; }
using namespace wa;

int main(int argc, char **argv) {
  MemStore mst; store = &mst;
  const int N = 64; const double secs = argc > 1 ? atof(argv[1]) : 20.0;
  StockDsp d; d.init(44100); MapUI ui; d.buildUserInterface(&ui);
  auto set = [&](const char *k, float v) { ui.setParamValue(k, v); };
  set("mode0", 1); set("mode1", 1); set("mix0", 1); set("mix1", 1);
  set("volume0", 0.5f); set("volume1", 0.5f); set("/Wingie/left/decay", faderToDecay(0.5f)); set("/Wingie/right/decay", faderToDecay(0.5f));
  set("pre_clip_gain", 0.2475f); set("post_clip_gain", 0.825f); set("resonator_input_gain", 0.25f);
  float inL[N], inR[N], oL[N], oR[N]; float *ins[2] = {inL, inR}, *outs[2] = {oL, oR};
  Noise nz; double sum = 0; long cnt = 0;
  auto t0 = std::chrono::steady_clock::now();
  long blocks = (long)(secs * 44100 / N);
  for (long b = 0; b < blocks; b++) {
    for (int i = 0; i < N; i++) { inL[i] = nz() * 0.1f; inR[i] = nz() * 0.1f; }
    d.compute(N, ins, outs);
    if (b > blocks / 4) for (int i = 0; i < N; i++) { sum += oL[i] * oL[i]; cnt++; }
  }
  double stockT = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  printf("%-24s rms %.4f  cpu %.3f us/block  (1.00x)\n", "stock Wingie2 (cave)", sqrt(sum / cnt), stockT / blocks * 1e6);
  for (int id = 1; id <= 8; id++) {
    Rig r(makePersonalityById(id));
    Noise n2; r.input = [&](int, double) { return n2() * 0.1f; };
    r.run(secs);
    double rr = Rig::rms(r.outL, r.outL.size() / 4);
    printf("%-24s rms %.4f  cpu %.3f us/block  (%.2fx)  peak %.3f\n", r.p->name(), rr, r.audioSeconds / r.blocks * 1e6,
           (r.audioSeconds / r.blocks) / (stockT / blocks), Rig::peak(r.outL));
  }
}

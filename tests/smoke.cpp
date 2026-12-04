#include "../host/rig.h"
namespace wa { Store *store = nullptr; void (*sleepMs)(int) = nullptr; volatile float cpuLoad = 0, cpuPeak = 0; }
using namespace wa;
int main() {
  MemStore ms; store = &ms;
  for (int id = 1; id <= 8; id++) {
    Rig r(makePersonalityById(id));
    Noise nz; r.input = [&](int, double) { return nz() * 0.1f; };
    r.run(2.0);
    printf("%d %-22s rms L %.4f R %.4f peak %.3f finite %d\n", id, r.p->name(), Rig::rms(r.outL), Rig::rms(r.outR), Rig::peak(r.outL), Rig::allFinite(r.outL));
  }
}

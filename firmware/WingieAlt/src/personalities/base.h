// Shared plumbing for the native personalities: two stock-style sides
// (input chain + 9-mode bank), fader handling, LED helpers, key-shift helpers.
#pragma once
#include "../engine/personality.h"
#include "../engine/modal.h"
#include "../engine/generators.h"

namespace wa {

struct Side {
  SideChain chain;
  ModalBank<9> bank;
  Exciter exc;
  AmpFollower env;
  float extra = 0;       // per-sample extra excitation written by the personality
};

class Base : public Personality {
 public:   // public so the host tests can inspect
  Side side[2];
  // fader values copied from the control thread
  volatile float mix = 1.0f, vol = 0.5f, decayS = 5.0f;
  float hitGain = 0.35f;   // exciter level into the modes (calibrated in tests)
  uint32_t blinkMs = 0;

  void baseInit() {
    for (int s = 0; s < 2; s++) {
      side[s].bank.reset();
      side[s].exc.rng.seed(0xABCD + 77 * s);
    }
  }
  void readFaders(const Ui &ui) {
    mix = ui.fader[0];
    decayS = faderToDecay(ui.fader[1]);
    vol = ui.fader[2];
  }
  // Process one side for one sample with the stock signal path.  `strike` is
  // extra excitation added after the input lowpass (self-played hits).
  inline float runSide(int s, float in, float strike) {
    Side &sd = side[s];
    float dry = sd.chain.input(in, vol);
    float x = sd.chain.toResonator(dry) + strike;
    float wet = sd.bank.process(x);
    return sd.chain.output(wet, dry, mix);
  }
  // LED blink helper: on for `ms` after flash().
  uint32_t flashUntil[2] = {0, 0};
  void flash(int s, uint32_t now, uint32_t ms = 60) { flashUntil[s] = now + ms; }
  bool flashing(int s, uint32_t now) const { return (int32_t)(flashUntil[s] - now) > 0; }

  // first key pressed this tick on a side (or -1)
  static int firstDown(const Ui &ui, int s) {
    for (int k = 0; k < 12; k++) if (ui.keyDown[s][k]) return k;
    return -1;
  }
  // When a Mode button is held, keys act as shift functions for that side.
  // Returns which Mode side is held (0/1) or -1.
  static int shiftSide(const Ui &ui) { return ui.mode[0] ? 0 : (ui.mode[1] ? 1 : -1); }
};

}  // namespace wa

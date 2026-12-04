// Turns raw panel state into the Ui struct (edges, taps, long holds, shift).
// Shared by the firmware and the host simulator so both behave identically.
#pragma once
#include "personality.h"

namespace wa {

struct RawPanel {
  float fader[3];
  int oct[2];
  bool key[2][12];
  bool mode[2];
  bool lineIn;
  uint32_t ms;
};

struct UiBuilder {
  static const uint32_t LONG_MS = 600;
  bool prevKey[2][12] = {{0}};
  bool prevMode[2] = {false, false};
  uint32_t modeDownAt[2] = {0, 0};
  bool modeKeyUsed[2] = {false, false};
  bool modeLongSent[2] = {false, false};
  bool bothHeld = false;
  uint32_t bothSince = 0;
  bool saveFired = false;

  // Returns true once when both Mode buttons have been held for 3 s (save).
  bool build(const RawPanel &p, Ui &ui) {
    for (int i = 0; i < 3; i++) ui.fader[i] = p.fader[i];
    ui.lineIn = p.lineIn;
    ui.ms = p.ms;
    for (int s = 0; s < 2; s++) {
      ui.oct[s] = p.oct[s];
      for (int k = 0; k < 12; k++) {
        ui.key[s][k] = p.key[s][k];
        ui.keyDown[s][k] = p.key[s][k] && !prevKey[s][k];
        ui.keyUp[s][k] = !p.key[s][k] && prevKey[s][k];
        prevKey[s][k] = p.key[s][k];
      }
    }
    bool anyKeyDown = false;
    for (int s = 0; s < 2; s++) for (int k = 0; k < 12; k++) if (ui.keyDown[s][k]) anyKeyDown = true;
    for (int s = 0; s < 2; s++) {
      ui.modeTap[s] = false;
      ui.modeLong[s] = false;
      if (p.mode[s] && !prevMode[s]) { modeDownAt[s] = p.ms; modeKeyUsed[s] = false; modeLongSent[s] = false; }
      if (p.mode[s] && anyKeyDown) modeKeyUsed[s] = true;
      if (p.mode[s] && !modeLongSent[s] && p.ms - modeDownAt[s] >= LONG_MS) { modeLongSent[s] = true; ui.modeLong[s] = true; }
      if (!p.mode[s] && prevMode[s]) {
        bool other = p.mode[1 - s] || prevMode[1 - s];
        if (!modeKeyUsed[s] && !modeLongSent[s] && !other && !saveFired) ui.modeTap[s] = true;
      }
      ui.mode[s] = p.mode[s];
      ui.shiftUsed[s] = modeKeyUsed[s];
    }
    // both buttons: 3 s hold = save. Neither button taps when used together.
    bool fire = false;
    if (p.mode[0] && p.mode[1]) {
      if (!bothHeld) { bothHeld = true; bothSince = p.ms; }
      if (!saveFired && p.ms - bothSince >= 3000) { saveFired = true; fire = true; }
      modeKeyUsed[0] = modeKeyUsed[1] = true;   // suppress taps
    } else {
      bothHeld = false;
      if (!p.mode[0] && !p.mode[1]) saveFired = false;
    }
    prevMode[0] = p.mode[0]; prevMode[1] = p.mode[1];
    ui.midiCount = 0;
    return fire;
  }
};

}  // namespace wa

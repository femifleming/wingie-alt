// 4. TUNED TO THE GROUND — the resonators tune themselves to the space.
//
// Hold the left Mode button and the Wingie listens through its stereo mic
// (clap, stomp, hum, or just let the room / traffic / highway sound).  Each
// side analyses its own channel; on release the nine strongest resonances
// become that side's resonator frequencies.  "Sitting in a Room" mode keeps
// listening and nudges the tuning toward what the room is reinforcing.
#pragma once
#include "base.h"
#include "../engine/roomtune.h"

namespace wa {

class Ground : public Base {
 public:
  RoomListener *ear[2] = {nullptr, nullptr};
  float rooms[3][2][9];          // three stored rooms, per side, Hz
  int slot = 0;
  bool mute[2][9] = {{0}};
  bool listening = false;
  bool sitting = false;
  uint32_t sitTimer = 0;
  int lastOct[2] = {9, 9};
  volatile bool retunePending = true;
  volatile int knock[2] = {-1, -1};   // -2 = all, 0..8 single mode
  int lastFound[2] = {0, 0};

  const char *name() const override { return "Tuned to the Ground"; }

  void init() override {
    baseInit();
    for (int s = 0; s < 2; s++) { if (!ear[s]) ear[s] = new RoomListener(); ear[s]->init(); }
    for (int r = 0; r < 3; r++) for (int s = 0; s < 2; s++) for (int m = 0; m < 9; m++)
      rooms[r][s][m] = CAVE_LOW[m] * (r == 0 ? 1.0f : r == 1 ? 1.5f : 0.75f) * (s ? 1.01f : 1.0f);
    applyTuning(0, 0);
  }

  void applyTuning(int octL, int octR) {
    for (int s = 0; s < 2; s++) {
      float k = powf(2.0f, (float)(s ? octR : octL));
      for (int m = 0; m < 9; m++) {
        float f = rooms[slot][s][m] * k;
        side[s].bank.setFreq(m, f);
        side[s].bank.setGain(m, (mute[s][m] || f > 16000.0f) ? 0.0f : 1.0f);
      }
    }
  }

  void lockIn(int s, float blend, int oct) {
    float found[9];
    int n = ear[s]->pickPeaks(found, 9, 3);
    lastFound[s] = n;
    if (n == 0) return;
    // undo the octave transpose so the stored room is the real room
    for (int m = 0; m < 9; m++) {
      float target = found[m < n ? m : (m % n)] * (m >= n ? 2.0f : 1.0f);
      if (blend >= 1.0f) { rooms[slot][s][m] = target; continue; }
      // drift: move the nearest stored mode toward this peak in log frequency
      float cur = rooms[slot][s][m];
      int best = 0; float bd = 1e9f;
      for (int j = 0; j < n; j++) { float d = fabsf(log2f(found[j] / cur)); if (d < bd) { bd = d; best = j; } }
      if (bd < 1.0f) rooms[slot][s][m] = cur * powf(found[best] / cur, blend);
    }
    (void)oct;
  }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    // listening = long hold of the left Mode button with no keys pressed
    bool wantListen = ui.mode[0] && !ui.shiftUsed[0] && !ui.mode[1];
    if (ui.modeLong[0] && wantListen && !listening) {
      listening = true;
      clearReq = true;
    }
    if (listening && !ui.mode[0]) {
      listening = false;
      for (int s = 0; s < 2; s++) lockIn(s, 1.0f, ui.oct[s]);
      applyTuning(ui.oct[0], ui.oct[1]);
      knock[0] = knock[1] = -2;   // play the new tuning once
    }
    if (ui.modeTap[0]) { sitting = !sitting; sitTimer = ui.ms; clearReq = true; }
    if (ui.modeTap[1]) { slot = (slot + 1) % 3; applyTuning(ui.oct[0], ui.oct[1]); }

    int sh = shiftSide(ui);
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh == 1) { if (k < 9) knock[s] = k; continue; }     // play the room like bars
      if (sh == 0) continue;                                    // reserved while listening
      if (k < 9) { mute[s][k] = !mute[s][k]; }
      else if (k == 9) { for (int m = 0; m < 9; m++) mute[s][m] = false; }
      else if (k == 10) {   // swap: give this side the other side's room
        for (int m = 0; m < 9; m++) rooms[slot][s][m] = rooms[slot][1 - s][m] * (s ? 1.003f : 0.997f);
      }
      else if (k == 11) knock[s] = -2;
      applyTuning(ui.oct[0], ui.oct[1]);
    }
    if (ui.oct[0] != lastOct[0] || ui.oct[1] != lastOct[1]) { lastOct[0] = ui.oct[0]; lastOct[1] = ui.oct[1]; applyTuning(ui.oct[0], ui.oct[1]); }

    // Sitting in a Room: every 6 s, nudge 20% toward what the room rings at
    if (sitting && !listening && ui.ms - sitTimer > 6000) {
      sitTimer = ui.ms;
      for (int s = 0; s < 2; s++) lockIn(s, 0.2f, ui.oct[s]);
      clearReq = true;
      applyTuning(ui.oct[0], ui.oct[1]);
    }

    // left LED = room slot (white, yellow, purple); right LED = purple while
    // Sitting in a Room, else white.  Listening: both blink purple.
    static const LedColor slotCol[3] = {LED_WHITE, LED_YELLOW, LED_PURPLE};
    for (int s = 0; s < 2; s++) {
      if (listening) { ui.led[s] = LED_PURPLE; ui.ledOn[s] = (ui.ms / 120) & 1; }
      else if (s == 0) { ui.led[0] = slotCol[slot]; ui.ledOn[0] = true; }
      else { ui.led[1] = sitting ? LED_PURPLE : LED_WHITE; ui.ledOn[1] = true; }
    }
  }

  // analysis runs on the loop task; clears are requested from control so the
  // two never touch the spectra at the same time
  volatile bool clearReq = false;
  void idle() override {
    if (clearReq) { clearReq = false; for (int s = 0; s < 2; s++) ear[s]->clear(); }
    if (listening || sitting) for (int s = 0; s < 2; s++) ear[s]->analyse();
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    for (int s = 0; s < 2; s++) {
      int k = knock[s];
      if (k == -2) { side[s].bank.strikeAll(0.25f); knock[s] = -1; }
      else if (k >= 0) { side[s].bank.strike(k, 0.5f); knock[s] = -1; }
    }
    bool feed = listening || sitting;
    for (int i = 0; i < n; i++) {
      if (feed) { ear[0]->push(inL[i]); ear[1]->push(inR[i]); }
      outL[i] = runSide(0, inL[i], 0);
      outR[i] = runSide(1, inR[i], 0);
    }
  }

  int saveState(uint8_t *b, int cap) override {
    int need = (int)sizeof(rooms) + 4;
    if (cap < need) return 0;
    memcpy(b, rooms, sizeof(rooms));
    b[sizeof(rooms)] = slot;
    uint16_t mm = 0; for (int m = 0; m < 9; m++) mm |= mute[0][m] << m;
    uint16_t mr = 0; for (int m = 0; m < 9; m++) mr |= mute[1][m] << m;
    b[sizeof(rooms) + 1] = mm & 0xFF; b[sizeof(rooms) + 2] = (mm >> 8) | ((mr & 0x7F) << 1);
    b[sizeof(rooms) + 3] = mr >> 7;
    return need;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < (int)sizeof(rooms) + 4) return;
    float tmp[3][2][9]; memcpy(tmp, b, sizeof(tmp));
    for (int r = 0; r < 3; r++) for (int s = 0; s < 2; s++) for (int m = 0; m < 9; m++)
      if (!(tmp[r][s][m] >= 16.0f && tmp[r][s][m] <= 16000.0f)) return;   // reject junk
    memcpy(rooms, tmp, sizeof(rooms));
    slot = b[sizeof(rooms)] % 3;
    uint16_t mm = b[sizeof(rooms) + 1] | ((b[sizeof(rooms) + 2] & 1) << 8);
    uint16_t mr = (b[sizeof(rooms) + 2] >> 1) | (b[sizeof(rooms) + 3] << 7);
    for (int m = 0; m < 9; m++) { mute[0][m] = (mm >> m) & 1; mute[1][m] = (mr >> m) & 1; }
    applyTuning(0, 0);
  }
};

}  // namespace wa

// 3. FOUR BIT MODULO — "Four Bit Modulo Phase Triplex for Violin, Piano and
// Cello" (2023) as a self-playing Wingie.
//
// A 64-bit pattern (4 bars of 16ths) is sampled from noise at the input — the
// way the score was made from the underpass recording at 41.814011,
// -71.406527.  1 = a staccato note, 0 = a rest.  Three loops phase against each
// other: violin 4 bars (64 steps), piano 4 1/4 bars (68), cello 4 1/2 bars (72).
//
//   Movement I   120 BPM 16ths. Each loop ff->pp over 12 passes, then fff->ppp.
//                Snap pizzicato (accent) at random loop onsets while loud.
//   Movement II  16th-note triplets; new pitch at each loop start; one long
//                crescendo mf->fff over three minutes.
//   Movement III 130 BPM; loop lengths cycle 3->7->8->4 beats.  3 passes strict,
//                3 with tempo drift, 3 with tempo + dynamics + octave drift and
//                random pizzicati, then disintegration until silence.
//
// Resonators: left bank modes 0-5 = violin, right bank 0-5 = cello, modes 6-8
// on both sides = piano (centre).
#pragma once
#include "base.h"

namespace wa {

class FourBit : public Base {
 public:
  uint64_t pattern = 0;
  int movement = 0;        // 0,1,2 ; 3 = finished (silence)
  bool playing = true;
  int violinKey = 7, celloKey = 0, pianoKey = 4;   // G, C, E
  int tempoStep = 6;
  bool muted[3] = {false, false, false};

  struct Voice {
    int loopLen;          // steps
    int pos = 0;          // step within loop
    int pass = 0;         // completed loops
    float phase = 0;      // step phase accumulator
    float drift = 1.0f;   // tempo deviation factor
    int transpose = 0;    // semitones (movement II new material, III octave)
  } v[3];

  // capture
  bool capturing = false;
  uint32_t captureStart = 0;
  int captureBits = 0;
  uint64_t captureAcc = 0;
  volatile float lastIn = 0;
  DcBlock capDc;

  // III bookkeeping
  int seqIndex = 0;        // which of 3,7,8,4
  int seqPasses = 0;       // completed full 22-beat sequences
  float collapse = 0;      // 0..1
  float movementTime = 0;  // seconds since movement start
  Rng rng;

  // control -> audio strike queue
  struct Hit { int8_t voice; float amp; bool pizz; };
  Hit queue[16];
  volatile int qHead = 0, qTail = 0;

  const char *name() const override { return "Four Bit Modulo"; }

  void init() override {
    baseInit();
    rng.seed(41814011u ^ 71406527u);
    // default pattern: noise seeded from the underpass coordinates
    pattern = 0;
    for (int i = 0; i < 64; i++) if (rng.uni() > 0.5f) pattern |= (uint64_t)1 << i;
    startMovement(0);
    retuneAll(0, 0);
  }

  int pitchOf(int voice, int octL, int octR) const {
    if (voice == 0) return 60 + violinKey + octL * 12 + v[0].transpose;   // violin around C4
    if (voice == 2) return 36 + celloKey + octR * 12 + v[2].transpose;    // cello around C2
    return 48 + pianoKey + v[1].transpose;                                // piano around C3
  }
  void retuneAll(int octL, int octR) {
    float fv = mtof((float)pitchOf(0, octL, octR)), fc = mtof((float)pitchOf(2, octL, octR));
    float fp = mtof((float)pitchOf(1, octL, octR));
    for (int m = 0; m < 6; m++) {
      side[0].bank.setFreq(m, fv * (m + 1)); side[0].bank.setGain(m, fv * (m + 1) < 16000 ? 1.0f / (1 + 0.4f * m) : 0);
      side[1].bank.setFreq(m, fc * (m + 1)); side[1].bank.setGain(m, 1.0f / (1 + 0.25f * m));
    }
    static const float pr[3] = {1.0f, 2.005f, 3.012f};   // slightly stretched piano partials
    for (int s = 0; s < 2; s++) for (int m = 0; m < 3; m++) {
      side[s].bank.setFreq(6 + m, fp * pr[m] * (s ? 1.002f : 0.998f));
      side[s].bank.setGain(6 + m, 1.0f / (1 + m));
    }
  }

  void startMovement(int m) {
    movement = m;
    movementTime = 0; seqIndex = 0; seqPasses = 0; collapse = 0;
    static const int lens[3] = {64, 68, 72};
    for (int i = 0; i < 3; i++) { v[i] = Voice(); v[i].loopLen = lens[i]; v[i].transpose = 0; }
    if (m == 2) for (int i = 0; i < 3; i++) v[i].loopLen = 12;   // 3 beats first
  }

  float bpm() const { return movement == 2 ? 130.0f : 120.0f; }
  float stepsPerSecond() const {
    float base = bpm() / 60.0f * 4.0f;            // 16ths
    if (movement == 1) base *= 1.5f;              // triplets
    return base * powf(2.0f, (tempoStep - 6) / 6.0f);
  }
  bool bitAt(int step) const { return (pattern >> (step & 63)) & 1; }

  // dynamics in 0..1 (ppp .. fff)
  float dynamic(int voice) const {
    const Voice &vo = v[voice];
    if (movement == 0) {
      int p = vo.pass % 24;
      if (p < 12) return lerpf(0.75f, 0.18f, p / 11.0f);        // ff -> pp
      return lerpf(1.0f, 0.08f, (p - 12) / 11.0f);              // fff -> ppp
    }
    if (movement == 1) return lerpf(0.5f, 1.0f, clampf(movementTime / 180.0f, 0, 1));  // mf -> fff
    return 0.6f;
  }

  void push(int voice, float amp, bool pizz) {
    int h = qHead, nh = (h + 1) & 15;
    if (nh == qTail) return;
    queue[h].voice = (int8_t)voice; queue[h].amp = amp; queue[h].pizz = pizz;
    qHead = nh;
  }

  void stepVoice(int i, int octL, int octR) {
    Voice &vo = v[i];
    int step = vo.pos;
    bool onset = step == 0;
    // movement III: deviations
    int stage = seqPasses;   // 0-2 strict, 3-5 tempo, 6-8 tempo+dyn+oct, 9+ collapse
    bool play = bitAt(step);
    float amp = dynamic(i);
    bool pizz = false;
    if (movement == 0 && onset && amp > 0.6f && rng.uni() < 0.5f) pizz = true;
    if (movement == 1 && onset) pizz = true;
    if (movement == 2) {
      if (stage >= 6) { amp = clampf(amp + rng.bi() * 0.35f, 0.05f, 1.0f); if (rng.uni() < 0.08f && i != 1) pizz = true; }
      if (stage >= 9 && rng.uni() < collapse) play = false;
      if (onset && i == 2) pizz = true;   // single cello sfz at loop onset
    }
    if (play && playing && !muted[i]) push(i, amp, pizz);
    vo.pos++;
    if (vo.pos >= vo.loopLen) {
      vo.pos = 0;
      vo.pass++;
      if (movement == 1) {   // new preset pitch material each loop
        static const int mat[6] = {0, 3, 5, 7, -2, -5};
        vo.transpose = mat[rng.below(6)];
        retuneAll(octL, octR);
      }
    }
  }

  void control(Ui &ui) override {
    readFaders(ui);
    for (int s = 0; s < 2; s++) side[s].bank.setDecay(decayS);
    int sh = shiftSide(ui);
    for (int s = 0; s < 2; s++) {
      int k = firstDown(ui, s);
      if (k < 0) continue;
      if (sh < 0) { if (s == 0) violinKey = k; else celloKey = k; retuneAll(ui.oct[0], ui.oct[1]); }
      else if (sh == 0 && s == 0) tempoStep = k;
      else if (sh == 0 && s == 1) {
        if (k == 0) playing = !playing;
        else if (k == 1) startMovement(movement > 2 ? 0 : movement);
        flash(0, ui.ms, 150);
      } else if (sh == 1 && s == 0) { pianoKey = k; retuneAll(ui.oct[0], ui.oct[1]); }
      else if (sh == 1 && s == 1) { if (k < 3) muted[k] = !muted[k]; flash(1, ui.ms, 150); }
    }
    if (ui.oct[0] != lastOct[0] || ui.oct[1] != lastOct[1]) { lastOct[0] = ui.oct[0]; lastOct[1] = ui.oct[1]; retuneAll(ui.oct[0], ui.oct[1]); }
    if (ui.modeTap[0] && !capturing) { capturing = true; captureStart = ui.ms; captureBits = 0; captureAcc = 0; }
    if (ui.modeTap[1]) { startMovement(movement >= 2 ? 0 : movement + 1); retuneAll(ui.oct[0], ui.oct[1]); }

    // capture: 64 random-ish instants across 2 seconds; bit = sign of the input
    if (capturing) {
      uint32_t t = ui.ms - captureStart;
      int due = (int)(t / 31);   // ~32 ms apart
      while (captureBits < due && captureBits < 64) {
        if (lastIn > 0.0f) captureAcc |= (uint64_t)1 << captureBits;
        captureBits++;
      }
      if (captureBits >= 64) { pattern = captureAcc ? captureAcc : pattern; capturing = false; startMovement(movement); }
    }

    const float dt = 0.002f;
    if (movement <= 2 && playing && !capturing) {
      movementTime += dt;
      float sps = stepsPerSecond();
      for (int i = 0; i < 3; i++) {
        Voice &vo = v[i];
        float drift = 1.0f;
        if (movement == 2 && seqPasses >= 3) {
          vo.drift = clampf(vo.drift + rng.bi() * 0.004f, 0.9f, 1.1f);
          drift = vo.drift;
          if (seqPasses >= 9) drift *= 1.0f - 0.5f * collapse;
        }
        vo.phase += sps * drift * dt;
        while (vo.phase >= 1.0f) { vo.phase -= 1.0f; stepVoice(i, ui.oct[0], ui.oct[1]); }
      }
      if (movement == 2) {
        // loop-length sequence advances with the violin (the reference voice)
        static const int beats[4] = {3, 7, 8, 4};
        if (v[0].pos == 0 && v[0].phase < sps * dt * 1.01f && v[0].pass > 0) {
          seqIndex++;
          if (seqIndex >= 4) {
            seqIndex = 0; seqPasses++;
            if (seqPasses >= 6) {   // octave displacement
              for (int i = 0; i < 3; i++) v[i].transpose = (rng.uni() < 0.3f) ? (rng.uni() < 0.5f ? 12 : -12) : 0;
              retuneAll(ui.oct[0], ui.oct[1]);
            }
          }
          for (int i = 0; i < 3; i++) v[i].loopLen = beats[seqIndex] * 4;
          v[0].pass = 0;
        }
        if (seqPasses >= 9) {
          collapse = clampf(collapse + dt / 40.0f, 0.0f, 1.0f);   // ~40 s to dissolve
          if (collapse >= 1.0f) movement = 3;
        }
      }
    }

    // movement I white, II yellow, III purple; red = finished. Capture: fast
    // white blink.  The LEDs pulse with the violin (left) and cello (right).
    static const LedColor mc[4] = {LED_WHITE, LED_YELLOW, LED_PURPLE, LED_RED};
    for (int s = 0; s < 2; s++) {
      if (capturing) { ui.led[s] = LED_WHITE; ui.ledOn[s] = ((ui.ms / 80) & 1); continue; }
      ui.led[s] = mc[movement];
      if (movement >= 3) ui.ledOn[s] = false;
      else if (!playing) ui.ledOn[s] = (ui.ms / 500) & 1;
      else ui.ledOn[s] = flashing(s, ui.ms) || bitAt(v[s ? 2 : 0].pos);   // violin / cello pattern
    }
  }
  int lastOct[2] = {9, 9};

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    while (qTail != qHead) {
      Hit h = queue[qTail];
      qTail = (qTail + 1) & 15;
      float a = h.amp * (h.pizz ? 1.6f : 1.0f) * 0.5f;
      if (h.voice == 0) for (int m = 0; m < 6; m++) side[0].bank.strike(m, a / (1 + m));
      else if (h.voice == 2) for (int m = 0; m < 6; m++) side[1].bank.strike(m, a / (1 + 0.5f * m));
      else for (int s = 0; s < 2; s++) for (int m = 6; m < 9; m++) side[s].bank.strike(m, a * 0.7f);
      // staccato: a short exciter click on top for the attack
      int sd = h.voice == 0 ? 0 : (h.voice == 2 ? 1 : -1);
      if (sd >= 0) side[sd].exc.hit(h.amp * hitGain * 0.25f, h.pizz ? 1.0f : 2.5f);
    }
    for (int i = 0; i < n; i++) {
      lastIn = capDc.process(inL[i] + inR[i]);
      for (int s = 0; s < 2; s++) {
        float in = s ? inR[i] : inL[i];
        (s ? outR : outL)[i] = runSide(s, in, side[s].exc.process());
      }
    }
  }

  int saveState(uint8_t *b, int cap) override {
    if (cap < 16) return 0;
    memcpy(b, &pattern, 8);
    b[8] = violinKey; b[9] = celloKey; b[10] = pianoKey; b[11] = tempoStep;
    return 12;
  }
  void loadState(const uint8_t *b, int len) override {
    if (len < 12) return;
    uint64_t p; memcpy(&p, b, 8); if (p) pattern = p;
    violinKey = b[8] % 12; celloKey = b[9] % 12; pianoKey = b[10] % 12; tempoStep = b[11] % 12;
    retuneAll(0, 0);
  }
};

}  // namespace wa

// 8. FISH FOR WINGIE — write your own Wingie in a fish-like patch language.
//
// Programs live in 12 slots (LittleFS).  Edit them over USB serial (any serial
// terminal at 115200, or tools/fish-editor.html in Chrome) and they swap in
// live, without a click.  Mode left/right = next/previous program.
#pragma once
#include "base.h"
#include "../engine/fish.h"
#include "fish_programs.h"

namespace wa {

class FishP : public Personality {
 public:
  static const int SRC_MAX = 4096;
  static const int COCO_LEN = 32000;
  fish::Program *progs[2] = {nullptr, nullptr};
  fish::Vm vm;
  fish::Io io;
  volatile int active = -1;        // which progs[] the audio thread should run
  volatile int audioUsing = -1;    // which one it is running
  int slot = 0;
  char src[SRC_MAX];
  char edit[SRC_MAX];
  int editLen = 0, depth = 0;
  bool editing = false;
  float masterVol = 0.5f;
  DcBlock dc[2];
  Smooth volS;
  uint32_t loadedAt = 0;
  bool usesLights = false;
  int8_t *cocoMem[2] = {nullptr, nullptr};
  char lastError[128] = {0};
  float tmpL[fish::BLK], tmpR[fish::BLK];
  volatile bool overloaded = false;
  bool prevValid = false;
  volatile bool overloadNotice = false;   // the firmware prints a warning

  const char *name() const override { return "Fish"; }

  void init() override {
    for (int i = 0; i < 2; i++) if (!progs[i]) progs[i] = new fish::Program();
    for (int i = 0; i < 2; i++) if (!cocoMem[i]) { cocoMem[i] = (int8_t *)malloc(COCO_LEN); memset(cocoMem[i], 0, COCO_LEN); }
    vm.io = &io;
    vm.cocoMem[0] = cocoMem[0]; vm.cocoMem[1] = cocoMem[1]; vm.cocoLen = COCO_LEN;
    // make sure every slot has something in it
    for (int s = 0; s < 12; s++) {
      char key[16]; snprintf(key, sizeof key, "/fish/%d.fish", s);
      if (store && store->read(key, edit, 8) < 0) store->write(key, FISH_FACTORY[s].src, (int)strlen(FISH_FACTORY[s].src));
    }
    int start = 0;
    if (store) { char b[4]; if (store->read("/fish/current", b, 3) > 0) start = atoi(b) % 12; }
    if (!loadSlot(start, nullptr)) loadSlot(0, nullptr);
  }

  // Read a slot's text (store first, factory fallback).
  bool readSlot(int s, char *out) {
    char key[16]; snprintf(key, sizeof key, "/fish/%d.fish", s);
    int n = store ? store->read(key, out, SRC_MAX - 1) : -1;
    if (n < 0) { snprintf(out, SRC_MAX, "%s", FISH_FACTORY[s].src); return true; }
    out[n] = 0;
    return true;
  }

  // Compile text into the idle program and swap it in.  Returns false (and
  // keeps the old program running) on a compile error.
  bool compileAndRun(const char *text, void (*reply)(const char *)) {
    // wait for the audio thread to pick up any previous swap
    for (int t = 0; t < 50 && audioUsing != active && active >= 0; t++) if (sleepMs) sleepMs(1);
    int idle = active == 0 ? 1 : 0;
    fish::Error err;
    // the compiler's tables are ~6 KB: keep them off the task stack
    fish::Compiler *c = new fish::Compiler(text, *progs[idle], err);
    bool ok = c->compile();
    delete c;
    if (!ok) {
      snprintf(lastError, sizeof lastError, "error %d:%d %s", err.line, err.col, err.msg);
      if (reply) reply(lastError);
      return false;
    }
    vm.bind(progs[idle]);   // resets the new program's state (old one keeps running)
    usesLights = false;
    for (int i = 0; i < progs[idle]->count; i++) {
      uint8_t op = progs[idle]->nodes[i].op;
      if (op == fish::OP_LIGHTS || op == fish::OP_LIGHTSB) usesLights = true;
    }
    prevValid = active >= 0;
    active = idle;
    if (reply) {
      char m[96]; snprintf(m, sizeof m, "ok  %d nodes, cost %d/%d", progs[idle]->count, progs[idle]->cost, fish::COST_LIMIT);
      reply(m);
    }
    return true;
  }

  bool loadSlot(int s, void (*reply)(const char *)) {
    readSlot(s, src);
    if (!compileAndRun(src, reply)) return false;
    slot = s;
    loadedAt = nowMs;
    if (store) { char b[4]; snprintf(b, sizeof b, "%d", s); store->write("/fish/current", b, (int)strlen(b)); }
    return true;
  }

  uint32_t nowMs = 0;

  void control(Ui &ui) override {
    nowMs = ui.ms;
    if (overloaded) { overloaded = false; overloadNotice = true; loadedAt = ui.ms; }
    io.bar[0] = ui.fader[0]; io.bar[1] = ui.fader[1]; io.bar[2] = ui.fader[2];
    masterVol = ui.fader[2];
    for (int s = 0; s < 2; s++) {
      io.oct[s] = ui.oct[s];
      io.major[s] = ui.mode[s];
      bool shift = ui.mode[0] || ui.mode[1];
      for (int k = 0; k < 12; k++) {
        io.key[s][k] = shift ? false : ui.key[s][k];
        if (ui.keyDown[s][k] && !shift) { io.lastKey[s] = k; io.keyHits[s]++; }
      }
    }
    for (int i = 0; i < ui.midiCount; i++) {
      const MidiEvent &e = ui.midi[i];
      if (e.type == 0x90 && e.b > 0) { io.mnote = e.a; io.mvel = e.b / 127.0f; io.mgate = true; }
      else if (e.type == 0x80 || (e.type == 0x90 && e.b == 0)) { if (e.a == (int)io.mnote) io.mgate = false; }
      else if (e.type == 0xB0) io.cc[e.a & 127] = e.b / 127.0f;
    }
    // Mode buttons: tap = next / previous slot; hold + left key n = load slot n,
    // hold right Mode + right key n = save the running program into slot n.
    // (loading and saving happen in idle(), on the same task as the serial
    // port, so two compiles can never overlap)
    if (ui.modeTap[0]) pendingLoad = (slot + 1) % 12;
    if (ui.modeTap[1]) pendingLoad = (slot + 11) % 12;
    for (int k = 0; k < 12; k++) {
      if (ui.mode[0] && ui.keyDown[0][k]) pendingLoad = k;
      if (ui.mode[1] && ui.keyDown[1][k]) { pendingSave = k; loadedAt = ui.ms; }
    }
    int jr = io.jumpRequest;
    if (jr != -2) { io.jumpRequest = -2; pendingLoad = jr < 0 ? (slot + 1) % 12 : jr; }

    static const LedColor cols[4] = {LED_WHITE, LED_YELLOW, LED_RED, LED_PURPLE};
    bool justLoaded = ui.ms - loadedAt < 900;
    for (int s = 0; s < 2; s++) {
      // just loaded: left = slot colour (0-3 white, yellow, red, purple),
      // right = off for slots 0-3, on for 4-7, blinking for 8-11
      if (justLoaded) {
        ui.led[s] = cols[slot % 4];
        ui.ledOn[s] = s == 0 ? true : (slot >= 8 ? ((ui.ms / 150) & 1) != 0 : slot >= 4);
      }
      else if (usesLights) { ui.led[s] = LED_WHITE; ui.ledOn[s] = io.led[s] > 0.2f; }
      else { ui.led[s] = cols[slot % 4]; ui.ledOn[s] = s == 0; }
    }
  }

  // Audio task overran: fall back to the program that was running before
  // (still compiled in the other buffer), or go silent.
  void cpuOverload() override {
    if (prevValid && active >= 0) { active = 1 - active; prevValid = false; }
    else active = -1;
    overloaded = true;
  }

  volatile int pendingLoad = -1, pendingSave = -1;
  void idle() override {
    int l = pendingLoad; if (l >= 0) { pendingLoad = -1; loadSlot(l, nullptr); }
    int v = pendingSave; if (v >= 0) { pendingSave = -1; saveSlot(v, src); slot = v; }
  }

  bool saveSlot(int s, const char *text) {
    if (!store) return false;
    char key[16]; snprintf(key, sizeof key, "/fish/%d.fish", s);
    return store->write(key, text, (int)strlen(text));
  }

  void audio(const float *inL, const float *inR, float *outL, float *outR, int n) override {
    int a = active;
    if (a < 0) { for (int i = 0; i < n; i++) outL[i] = outR[i] = 0; return; }
    if (vm.prog != progs[a]) { vm.prog = progs[a]; }
    audioUsing = a;
    float g = masterVol * masterVol * 2.0f;
    for (int off = 0; off < n; off += fish::BLK) {
      vm.run(inL + off, inR + off, tmpL, tmpR);
      for (int i = 0; i < fish::BLK; i++) {
        float v = volS.process(g);
        outL[off + i] = 0.98f * softclip(dc[0].process(tmpL[i]) * v);
        outR[off + i] = 0.98f * softclip(dc[1].process(tmpR[i]) * v);
      }
    }
  }

  // ------------------------------------------------------------ serial
  // Lines starting with { begin a program; it compiles when the braces close.
  // Commands: help, words, ls, load n, save n, cat [n], rm n, factory n, stat
  void serialLine(const char *line, void (*reply)(const char *)) override {
    if (editing || line[0] == '{') {
      if (!editing) { editing = true; editLen = 0; depth = 0; }
      for (const char *p = line; *p; p++) {
        if (editLen < SRC_MAX - 2) edit[editLen++] = *p;
        if (*p == ';') { while (p[1] && p[1] != '\n') { p++; if (editLen < SRC_MAX - 2) edit[editLen++] = *p; } }
        else if (*p == '{') depth++;
        else if (*p == '}') depth--;
      }
      if (editLen < SRC_MAX - 2) edit[editLen++] = '\n';
      edit[editLen] = 0;
      if (depth <= 0) {
        editing = false;
        if (compileAndRun(edit, reply)) memcpy(src, edit, editLen + 1);
      }
      return;
    }
    char cmd[16] = {0}; int arg = -1;
    sscanf(line, "%15s %d", cmd, &arg);
    char m[160];
    if (!strcmp(cmd, "help")) {
      reply("fish for wingie. paste a program { ... } to run it.");
      reply("commands: ls | load n | save n | cat [n] | rm n | factory n | words | stat");
    } else if (!strcmp(cmd, "words")) {
      for (int i = 0; i < fish::NUM_WORDS; i++) {
        snprintf(m, sizeof m, "(%s %s)  %s", fish::WORDS[i].name, fish::WORDS[i].args, fish::WORDS[i].help);
        reply(m);
      }
    } else if (!strcmp(cmd, "ls")) {
      for (int s = 0; s < 12; s++) {
        readSlot(s, edit);
        const char *c = strchr(edit, ';');
        char title[48] = {0};
        if (c) { c++; while (*c == ' ') c++; int k = 0; while (c[k] && c[k] != '\n' && k < 47) { title[k] = c[k]; k++; } }
        snprintf(m, sizeof m, "%c%2d  %s", s == slot ? '*' : ' ', s, title[0] ? title : "(no comment)");
        reply(m);
      }
      editLen = 0;
    } else if (!strcmp(cmd, "load") && arg >= 0 && arg < 12) {
      if (loadSlot(arg, reply)) { snprintf(m, sizeof m, "slot %d running", arg); reply(m); }
    } else if (!strcmp(cmd, "save") && arg >= 0 && arg < 12) {
      if (saveSlot(arg, src)) { slot = arg; snprintf(m, sizeof m, "saved to slot %d", arg); reply(m); }
      else reply("error: could not save");
    } else if (!strcmp(cmd, "cat")) {
      int s = arg >= 0 && arg < 12 ? arg : -1;
      const char *t = src;
      if (s >= 0) { readSlot(s, edit); t = edit; }
      // reply line by line
      const char *p = t;
      while (*p) {
        int k = 0; char ln[160];
        while (p[k] && p[k] != '\n' && k < 158) { ln[k] = p[k]; k++; }
        ln[k] = 0; reply(ln);
        p += k; if (*p == '\n') p++;
      }
    } else if (!strcmp(cmd, "rm") && arg >= 0 && arg < 12) {
      char key[16]; snprintf(key, sizeof key, "/fish/%d.fish", arg);
      if (store) store->remove(key);
      snprintf(m, sizeof m, "slot %d back to factory", arg); reply(m);
    } else if (!strcmp(cmd, "factory") && arg >= 0 && arg < 12) {
      saveSlot(arg, FISH_FACTORY[arg].src);
      snprintf(m, sizeof m, "slot %d restored", arg); reply(m);
    } else if (!strcmp(cmd, "stat")) {
      fish::Program *p = active >= 0 ? progs[active] : nullptr;
      snprintf(m, sizeof m, "slot %d  nodes %d  cost %d/%d  rings %d  cocos %d  cpu %d%% (peak %d%%)  nan-resets %d",
               slot, p ? p->count : 0, p ? p->cost : 0, fish::COST_LIMIT, p ? p->rings : 0, p ? p->cocos : 0,
               (int)(cpuLoad * 100), (int)(cpuPeak * 100), vm.nanResets);
      reply(m);
    } else if (cmd[0]) {
      reply("? type help");
    }
  }
};

}  // namespace wa

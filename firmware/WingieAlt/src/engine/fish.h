// wingie-alt engine: Fish for Wingie.
//
// A small s-expression patch language in the spirit of the Shbobo Shnth's
// "fish": words in parentheses, nested, with optional instance letters
// (leak, leakb, leakc ...).  A program is  { expr expr ... }.
//
//  * Every value is an audio-rate signal.  Numbers are constants.
//  * Pitches and rates share one scale: pitch numbers (60 = middle C,
//    69 = 440 Hz).  Negative numbers are slow: -36 is ~1 Hz, -60 ~0.25 Hz.
//  * A named word written with NO arguments, e.g. (leakb), reads the output of
//    the first (leakb ...) in the program.  That is how feedback is patched;
//    a read of something not yet computed is one 16-sample block late.
//  * (left x) / (right x) / (out x) send x out and pass it through.  A
//    top-level expression with no output word inside goes to both sides.
//
// The compiler turns the tree into a flat list of nodes in evaluation order;
// the VM runs each node over a 16-sample block, so dispatch cost is tiny.
#pragma once
#include "common.h"
#include "modal.h"
#include "coco.h"
#include "generators.h"
#include "personality.h"

namespace wa {
namespace fish {

static const int BLK = 16;
static const int MAX_NODES = 192;
static const int MAX_ARGS = 24;
static const int MAX_RINGS = 4;
static const int MAX_COCOS = 2;
static const int COST_LIMIT = 1500;   // 1000 = the stock Wingie2 DSP's load on the host (tests/fishcost.cpp)
static const int COST_BASE = 150;    // VM + output stage overhead, counted in every program

enum Op : uint8_t {
  OP_CONST, OP_REF,
  // inputs
  OP_MIC, OP_MICB, OP_IN, OP_BAR, OP_BARB, OP_BARC, OP_DECAY,
  OP_KEY, OP_KEYB, OP_NOTE, OP_NOTEB, OP_HIT, OP_HITB, OP_OCT, OP_OCTB,
  OP_MAJOR, OP_MAJORB, OP_MNOTE, OP_MGATE, OP_MVEL, OP_CC,
  // sources
  OP_SINE, OP_SAW, OP_TRI, OP_SQUARE, OP_PULSE, OP_NOISE, OP_DUST, OP_WHEEL,
  OP_HAZE, OP_TOGO, OP_RUNGLER, OP_RELABI,
  // processors
  OP_LEAK, OP_HIGH, OP_RES, OP_RING, OP_COCO, OP_THRESH, OP_SH, OP_FLIP,
  OP_COUNT, OP_SLEW, OP_SOFT, OP_WAVE, OP_CRUSH, OP_SRATE, OP_QUANT, OP_PICK,
  // math
  OP_PLUS, OP_MINUS, OP_TIMES, OP_DIV, OP_MIN, OP_MAX, OP_ABS, OP_GT, OP_LT,
  OP_MODO,
  // outputs / system
  OP_LEFT, OP_RIGHT, OP_OUT, OP_LIGHTS, OP_LIGHTSB, OP_JUMP,
  OP_COUNT_OPS
};

struct WordInfo {
  const char *name;
  Op op;
  int8_t minArgs, maxArgs;   // maxArgs -1 = variadic
  int16_t cost;              // rough per-block cost units
  const char *args;
  const char *help;
};

// The dictionary.  Also printed by the `words` serial command and used to
// generate the reference table in the manual.
static const WordInfo WORDS[] = {
  // --- the Wingie itself
  {"mic", OP_MIC, 0, 0, 2, "", "left input (mic or line, per the source switch), -1..1"},
  {"micb", OP_MICB, 0, 0, 2, "", "right input"},
  {"in", OP_IN, 0, 0, 2, "", "both inputs mixed to mono"},
  {"bar", OP_BAR, 0, 0, 3, "", "Mix fader, 0..1"},
  {"barb", OP_BARB, 0, 0, 2, "", "Decay fader, 0..1"},
  {"barc", OP_BARC, 0, 0, 3, "", "Volume fader, 0..1 (also always the master level)"},
  {"decay", OP_DECAY, 0, 0, 2, "", "Decay fader as seconds (0.1..10), stock curve"},
  {"key", OP_KEY, 0, 1, 2, "[n]", "gate: left key n (0-11) held; no n = any left key"},
  {"keyb", OP_KEYB, 0, 1, 2, "[n]", "gate: right key n held; no n = any right key"},
  {"note", OP_NOTE, 0, 0, 2, "", "pitch of last left key (C3 = 48, + octave switch)"},
  {"noteb", OP_NOTEB, 0, 0, 2, "", "pitch of last right key (C4 = 60, + octave switch)"},
  {"hit", OP_HIT, 0, 0, 2, "", "one-sample trigger when a left key is pressed"},
  {"hitb", OP_HITB, 0, 0, 2, "", "one-sample trigger when a right key is pressed"},
  {"oct", OP_OCT, 0, 0, 2, "", "left octave switch: -1, 0, 1"},
  {"octb", OP_OCTB, 0, 0, 2, "", "right octave switch: -1, 0, 1"},
  {"major", OP_MAJOR, 0, 0, 2, "", "gate: left Mode button held"},
  {"majorb", OP_MAJORB, 0, 0, 2, "", "gate: right Mode button held"},
  {"mnote", OP_MNOTE, 0, 0, 2, "", "last MIDI note number received"},
  {"mgate", OP_MGATE, 0, 0, 2, "", "gate: a MIDI note is held"},
  {"mvel", OP_MVEL, 0, 0, 2, "", "velocity of last MIDI note, 0..1"},
  {"cc", OP_CC, 1, 1, 2, "n", "MIDI CC n (any channel), 0..1"},
  // --- sources
  {"sine", OP_SINE, 1, 1, 56, "pitch", "sine wave"},
  {"saw", OP_SAW, 1, 1, 50, "pitch", "rising saw"},
  {"tri", OP_TRI, 1, 1, 52, "pitch", "triangle"},
  {"square", OP_SQUARE, 1, 2, 52, "pitch [width]", "square / pulse wave, width 0..1 (default 0.5)"},
  {"pulse", OP_PULSE, 1, 1, 59, "pitch", "one-sample impulse per cycle (a clock, or an exciter)"},
  {"noise", OP_NOISE, 0, 0, 7, "", "white noise"},
  {"dust", OP_DUST, 1, 1, 27, "rate", "random impulses, average rate as a pitch number; random heights 0..1"},
  {"wheel", OP_WHEEL, 2, 3, 59, "rate depth [center]", "center + depth * sine(rate): a slow turning value"},
  {"haze", OP_HAZE, 3, 4, 44, "trig lo hi [glide]", "on each trigger glide (seconds, default 0.05) to a random value in lo..hi"},
  {"togo", OP_TOGO, 3, -1, 36, "next jump v1 v2 ...", "step sequencer: next steps forward, jump goes to a random step"},
  {"rungler", OP_RUNGLER, 2, 3, 30, "clock data [loop]", "8-bit shift register; 3-bit output 0..1; loop > 0.5 locks the pattern"},
  {"relabi", OP_RELABI, 1, 2, 100, "rate [smear]", "four summed LFOs; pulses at each upward zero crossing"},
  // --- processors
  {"leak", OP_LEAK, 1, 2, 25, "x [pitch]", "one-pole lowpass (default pitch 84 = 1 kHz)"},
  {"high", OP_HIGH, 1, 2, 27, "x [pitch]", "one-pole highpass (default pitch 36)"},
  {"res", OP_RES, 2, 3, 56, "x pitch [q]", "resonant bandpass, q 0..1 (default 0.9)"},
  {"ring", OP_RING, 2, 4, 250, "x pitch [shape] [decay]", "the Wingie: 9 resonators. shape 0 string, 1 bar, 2 membrane, 3 cave; decay in seconds (default Decay fader). max 4"},
  {"coco", OP_COCO, 1, 4, 50, "x [rate] [feedback] [freeze]", "8-bit Coco delay; rate 0..1 is its clock (slower = longer, lower); max 2"},
  {"thresh", OP_THRESH, 1, 2, 32, "x [level]", "gate while the envelope of x is above level (default 0.1)"},
  {"sh", OP_SH, 2, 2, 6, "x trig", "sample and hold x on each trigger"},
  {"flip", OP_FLIP, 1, 1, 26, "trig", "toggles between 0 and 1 on each trigger"},
  {"count", OP_COUNT, 2, 2, 32, "trig n", "counts 0..n-1 on triggers"},
  {"slew", OP_SLEW, 2, 2, 13, "x seconds", "smooths x"},
  {"soft", OP_SOFT, 1, 2, 32, "x [drive]", "soft saturation, output stays within -1..1 (tame feedback loops)"},
  {"wave", OP_WAVE, 2, 2, 19, "x amount", "wavefolder, amount 0..1"},
  {"crush", OP_CRUSH, 2, 2, 6, "x bits", "bit reduction (1..16 bits)"},
  {"srate", OP_SRATE, 2, 2, 21, "x pitch", "sample-rate reduction: hold x at the rate of pitch"},
  {"quant", OP_QUANT, 2, -1, 68, "pitch d1 d2 ...", "snap pitch to the listed scale degrees (0-11)"},
  {"pick", OP_PICK, 2, -1, 17, "index a b ...", "choose input by index (wraps)"},
  // --- math
  {"plus", OP_PLUS, 1, -1, 17, "a b ...", "sum"},
  {"+", OP_PLUS, 1, -1, 17, "a b ...", "sum"},
  {"minus", OP_MINUS, 1, 2, 5, "a [b]", "a - b, or -a"},
  {"-", OP_MINUS, 1, 2, 5, "a [b]", "a - b, or -a"},
  {"times", OP_TIMES, 1, -1, 26, "a b ...", "product"},
  {"*", OP_TIMES, 1, -1, 26, "a b ...", "product"},
  {"div", OP_DIV, 2, 2, 7, "a b", "a / b (safe)"},
  {"/", OP_DIV, 2, 2, 7, "a b", "a / b (safe)"},
  {"modo", OP_MODO, 2, 2, 5, "a b", "ring modulation (a * b)"},
  {"min", OP_MIN, 1, -1, 13, "a b ...", "smallest"},
  {"max", OP_MAX, 1, -1, 15, "a b ...", "largest"},
  {"abs", OP_ABS, 1, 1, 2, "x", "absolute value"},
  {"gt", OP_GT, 2, 2, 5, "a b", "1 if a > b else 0"},
  {"lt", OP_LT, 2, 2, 3, "a b", "1 if a < b else 0"},
  // --- outputs
  {"left", OP_LEFT, 1, 1, 5, "x", "send x to the left output (passes x through)"},
  {"right", OP_RIGHT, 1, 1, 3, "x", "send x to the right output"},
  {"out", OP_OUT, 1, 1, 7, "x", "send x to both outputs"},
  {"lights", OP_LIGHTS, 1, 1, 2, "x", "left LED follows x (passes x through)"},
  {"lightsb", OP_LIGHTSB, 1, 1, 2, "x", "right LED follows x"},
  {"jump", OP_JUMP, 1, 2, 7, "trig [slot]", "on trigger, load the next program (or slot 0-11)"},
};
static const int NUM_WORDS = sizeof(WORDS) / sizeof(WORDS[0]);

// ---------------------------------------------------------------- runtime IO
struct Io {
  // set by the host each block / control tick
  const float *inL = nullptr, *inR = nullptr;
  float bar[3] = {0, 0.5f, 0.5f};
  bool key[2][12] = {{0}};
  int lastKey[2] = {0, 0};
  int keyHits[2] = {0, 0};        // incremented by control thread
  int oct[2] = {0, 0};
  bool major[2] = {false, false};
  float mnote = 60, mvel = 0; bool mgate = false;
  float cc[128] = {0};
  // written by the VM
  float led[2] = {0, 0};
  volatile int jumpRequest = -2;  // -2 none, -1 next, 0..11 slot
};

// ---------------------------------------------------------------- program
struct Node {
  uint8_t op;
  uint8_t nargs;
  bool constant;
  bool outputs;     // subtree contains an output word
  int16_t args[MAX_ARGS];
  int16_t target;   // OP_REF
  int16_t pool;     // ring/coco pool index
  float buf[BLK];
  float st[8];      // per-node state
  uint32_t rng;
};

struct Error {
  bool ok = true;
  int line = 0, col = 0;
  char msg[96] = {0};
};

struct Program {
  Node nodes[MAX_NODES];
  int count = 0;
  int16_t tops[48];
  bool topIsOutput[48];
  int ntops = 0;
  int cost = 0;
  int rings = 0, cocos = 0;
  ModalBank<9> ringBank[MAX_RINGS];
  Coco coco[MAX_COCOS];
};

// ---------------------------------------------------------------- compiler
class Compiler {
 public:
  Compiler(const char *src, Program &p, Error &e) : s(src), prog(p), err(e) {}

  bool compile() {
    prog.count = 0; prog.ntops = 0; prog.cost = COST_BASE; prog.rings = 0; prog.cocos = 0;
    nameCount = 0; pendingCount = 0;
    pos = 0; line = 1; col = 1;
    skipWs();
    bool braced = false;
    if (peek() == '{') { braced = true; adv(); }
    for (;;) {
      skipWs();
      char c = peek();
      if (c == 0) { if (braced) return fail("missing } at the end"); break; }
      if (c == '}') { if (!braced) return fail("unexpected }"); adv(); break; }
      if (c != '(') {
        // bare numbers at top level are allowed but useless; reject words.
        return fail("expected ( to start an expression");
      }
      int n = expr();
      if (n < 0) return false;
      if (prog.ntops >= 48) return fail("too many top-level expressions (48 max)");
      prog.tops[prog.ntops] = (int16_t)n;
      prog.topIsOutput[prog.ntops] = prog.nodes[n].outputs;
      prog.ntops++;
    }
    // resolve references
    for (int i = 0; i < pendingCount; i++) {
      int t = findName(pending[i].name);
      if (t < 0) {
        line = pending[i].line; col = pending[i].col;
        char m[96]; snprintf(m, sizeof m, "(%s) reads a name never given arguments", pending[i].name);
        return fail(m);
      }
      prog.nodes[pending[i].node].target = (int16_t)t;
    }
    if (prog.ntops == 0) return fail("empty program");
    if (prog.cost > COST_LIMIT) {
      char m[96]; snprintf(m, sizeof m, "too heavy: cost %d of %d (try fewer rings)", prog.cost, COST_LIMIT);
      return fail(m);
    }
    return true;
  }

 private:
  const char *s; Program &prog; Error &err;
  int pos = 0, line = 1, col = 1;
  struct Named { char name[16]; int node; } names[MAX_NODES];
  int nameCount = 0;
  struct Pending { char name[16]; int node, line, col; } pending[64];
  int pendingCount = 0;

  char peek() const { return s[pos]; }
  void adv() { if (s[pos] == '\n') { line++; col = 1; } else col++; pos++; }
  void skipWs() {
    for (;;) {
      char c = peek();
      if (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == ',') { adv(); continue; }
      if (c == ';') { while (peek() && peek() != '\n') adv(); continue; }   // ; comment
      break;
    }
  }
  bool fail(const char *m) {
    err.ok = false; err.line = line; err.col = col;
    snprintf(err.msg, sizeof err.msg, "%s", m);
    return false;
  }
  int findName(const char *n) {
    for (int i = 0; i < nameCount; i++) if (!strcmp(names[i].name, n)) return names[i].node;
    return -1;
  }
  static const WordInfo *lookup(const char *w) {
    for (int i = 0; i < NUM_WORDS; i++) if (!strcmp(WORDS[i].name, w)) return &WORDS[i];
    return nullptr;
  }
  // exact word, else word + instance letter a..h
  static const WordInfo *resolve(const char *w) {
    const WordInfo *wi = lookup(w);
    if (wi) return wi;
    int L = (int)strlen(w);
    if (L >= 2 && w[L - 1] >= 'a' && w[L - 1] <= 'h') {
      char base[16]; memcpy(base, w, L - 1); base[L - 1] = 0;
      return lookup(base);
    }
    return nullptr;
  }
  int newNode(uint8_t op) {
    if (prog.count >= MAX_NODES) { fail("program too big (192 nodes max)"); return -1; }
    Node &n = prog.nodes[prog.count];
    memset(&n, 0, sizeof(Node));
    n.op = op; n.target = -1; n.pool = -1;
    n.rng = 0x1234567u + 7919u * (uint32_t)prog.count;
    return prog.count++;
  }
  int constNode(float v) {
    int n = newNode(OP_CONST);
    if (n < 0) return -1;
    prog.nodes[n].constant = true;
    for (int i = 0; i < BLK; i++) prog.nodes[n].buf[i] = v;
    return n;
  }
  bool isNumStart(char c, char next) {
    return (c >= '0' && c <= '9') || (c == '.' && next >= '0' && next <= '9') ||
           (c == '-' && ((next >= '0' && next <= '9') || next == '.'));
  }
  int number() {
    char tmp[24]; int k = 0;
    while (k < 23) {
      char c = peek();
      if ((c >= '0' && c <= '9') || c == '.' || c == '-' || c == 'e') { tmp[k++] = c; adv(); }
      else break;
    }
    tmp[k] = 0;
    char *end; float v = strtof(tmp, &end);
    if (*end) { fail("bad number"); return -1; }
    return constNode(v);
  }
  int expr() {
    skipWs();
    char c = peek();
    if (isNumStart(c, s[pos + 1])) return number();
    if (c != '(') { fail("expected a number or ("); return -1; }
    int wl = line, wc = col;
    adv();
    skipWs();
    char word[16]; int k = 0;
    while (peek() && peek() != ' ' && peek() != '(' && peek() != ')' && peek() != '\n' &&
           peek() != '\t' && peek() != '\r' && peek() != '{' && peek() != '}' && peek() != ';') {
      if (k < 15) word[k++] = (char)tolowerc(peek());
      adv();
    }
    word[k] = 0;
    if (k == 0) { fail("empty ()"); return -1; }
    const WordInfo *wi = resolve(word);
    if (!wi) {
      char m[96]; snprintf(m, sizeof m, "unknown word '%s'", word);
      line = wl; col = wc; fail(m); return -1;
    }
    int args[MAX_ARGS]; int na = 0;
    for (;;) {
      skipWs();
      char d = peek();
      if (d == ')') { adv(); break; }
      if (d == 0 || d == '}') { line = wl; col = wc; fail("missing )"); return -1; }
      if (na >= MAX_ARGS) { fail("too many arguments"); return -1; }
      int a = expr();
      if (a < 0) return -1;
      args[na++] = a;
    }
    // zero-arg use of a word that needs args = reference
    if (na == 0 && wi->minArgs > 0) {
      int n = newNode(OP_REF);
      if (n < 0) return -1;
      prog.cost += 20;
      if (pendingCount >= 64) { fail("too many references"); return -1; }
      Pending &pd = pending[pendingCount++];
      snprintf(pd.name, sizeof pd.name, "%s", word); pd.node = n; pd.line = wl; pd.col = wc;
      return n;
    }
    if (na < wi->minArgs || (wi->maxArgs >= 0 && na > wi->maxArgs)) {
      char m[96];
      snprintf(m, sizeof m, "(%s %s) takes %d%s argument%s", wi->name, wi->args, wi->minArgs,
               wi->maxArgs < 0 ? "+" : (wi->maxArgs != wi->minArgs ? "+" : ""),
               wi->minArgs == 1 && wi->maxArgs == 1 ? "" : "s");
      line = wl; col = wc; fail(m); return -1;
    }
    int n = newNode(wi->op);
    if (n < 0) return -1;
    Node &nd = prog.nodes[n];
    nd.nargs = (uint8_t)na;
    bool outs = wi->op == OP_LEFT || wi->op == OP_RIGHT || wi->op == OP_OUT;
    for (int i = 0; i < na; i++) { nd.args[i] = (int16_t)args[i]; if (prog.nodes[args[i]].outputs) outs = true; }
    nd.outputs = outs;
    prog.cost += wi->cost;
    if (wi->op == OP_RING) {
      if (prog.rings >= MAX_RINGS) { line = wl; col = wc; fail("only 4 rings fit in one program"); return -1; }
      nd.pool = (int16_t)prog.rings++;
    }
    if (wi->op == OP_COCO) {
      if (prog.cocos >= MAX_COCOS) { line = wl; col = wc; fail("only 2 cocos fit in one program"); return -1; }
      nd.pool = (int16_t)prog.cocos++;
    }
    if (findName(word) < 0 && nameCount < MAX_NODES) {
      snprintf(names[nameCount].name, sizeof names[0].name, "%s", word);
      names[nameCount].node = n; nameCount++;
    }
    return n;
  }
  static int tolowerc(char c) { return (c >= 'A' && c <= 'Z') ? c + 32 : c; }
};

// ---------------------------------------------------------------- VM
struct Vm {
  Program *prog = nullptr;
  Io *io = nullptr;
  int8_t *cocoMem[MAX_COCOS] = {nullptr, nullptr};
  int cocoLen = 0;
  float outL[BLK], outR[BLK];
  int nanResets = 0;

  // Prepare a freshly compiled program (assigns pools, resets state).
  void bind(Program *p) {
    for (int i = 0; i < p->rings; i++) { p->ringBank[i].reset(); p->ringBank[i].setDecay(3.0f); }
    for (int i = 0; i < p->cocos; i++) {
      Coco &c = p->coco[i];
      c.buf = cocoMem[i]; c.len = cocoLen; c.pos = 0; c.lastIdx = -1; c.rng.seed(0xC0C0 + i);
    }
    // note: does not switch the running program; the audio thread does that
  }

  static inline float trig(float x, float &prev) { bool r = prev <= 0.0f && x > 0.0f; prev = x; return r; }

  // Run one 16-sample block. inL/inR point at this block's input.
  WA_HOT void run(const float *inL, const float *inR, float *oL, float *oR) {
    Program &P = *prog;
    for (int i = 0; i < BLK; i++) { outL[i] = 0; outR[i] = 0; }
    float ledAcc[2] = {-1, -1};
    for (int ni = 0; ni < P.count; ni++) {
      Node &n = P.nodes[ni];
      if (n.constant) continue;
      float *o = n.buf;
      const float *a = n.nargs > 0 ? P.nodes[n.args[0]].buf : nullptr;
      const float *b = n.nargs > 1 ? P.nodes[n.args[1]].buf : nullptr;
      const float *c = n.nargs > 2 ? P.nodes[n.args[2]].buf : nullptr;
      const float *d = n.nargs > 3 ? P.nodes[n.args[3]].buf : nullptr;
      float *st = n.st;
      switch (n.op) {
        case OP_REF: { const float *t = P.nodes[n.target].buf; for (int i = 0; i < BLK; i++) o[i] = t[i]; } break;
        case OP_MIC: for (int i = 0; i < BLK; i++) o[i] = inL[i]; break;
        case OP_MICB: for (int i = 0; i < BLK; i++) o[i] = inR[i]; break;
        case OP_IN: for (int i = 0; i < BLK; i++) o[i] = 0.5f * (inL[i] + inR[i]); break;
        case OP_BAR: case OP_BARB: case OP_BARC: {
          float v = io->bar[n.op - OP_BAR];
          for (int i = 0; i < BLK; i++) { st[0] += 0.02f * (v - st[0]); o[i] = st[0]; }
        } break;
        case OP_DECAY: { float v = faderToDecay(io->bar[1]); for (int i = 0; i < BLK; i++) o[i] = v; } break;
        case OP_KEY: case OP_KEYB: {
          int side = n.op == OP_KEYB;
          float v = 0;
          if (n.nargs) { int k = ((int)a[0] % 12 + 12) % 12; v = io->key[side][k]; }
          else { for (int k = 0; k < 12; k++) if (io->key[side][k]) v = 1; }
          for (int i = 0; i < BLK; i++) o[i] = v;
        } break;
        case OP_NOTE: case OP_NOTEB: {
          int side = n.op == OP_NOTEB;
          float v = (float)sideNote(side, io->lastKey[side], io->oct[side]);
          for (int i = 0; i < BLK; i++) o[i] = v;
        } break;
        case OP_HIT: case OP_HITB: {
          int side = n.op == OP_HITB;
          int h = io->keyHits[side];
          for (int i = 0; i < BLK; i++) o[i] = 0;
          if ((int)st[0] != h) { st[0] = (float)h; o[0] = 1; }
        } break;
        case OP_OCT: case OP_OCTB: { float v = (float)io->oct[n.op == OP_OCTB]; for (int i = 0; i < BLK; i++) o[i] = v; } break;
        case OP_MAJOR: case OP_MAJORB: { float v = io->major[n.op == OP_MAJORB]; for (int i = 0; i < BLK; i++) o[i] = v; } break;
        case OP_MNOTE: for (int i = 0; i < BLK; i++) o[i] = io->mnote; break;
        case OP_MGATE: for (int i = 0; i < BLK; i++) o[i] = io->mgate; break;
        case OP_MVEL: for (int i = 0; i < BLK; i++) o[i] = io->mvel; break;
        case OP_CC: { int k = ((int)a[0]) & 127; for (int i = 0; i < BLK; i++) o[i] = io->cc[k]; } break;

        case OP_SINE: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(a[i], st) * INV_SR; st[0] -= floorf(st[0]); o[i] = fastSin01(st[0]); } break;
        case OP_SAW: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(a[i], st) * INV_SR; st[0] -= floorf(st[0]); o[i] = st[0] * 2.0f - 1.0f; } break;
        case OP_TRI: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(a[i], st) * INV_SR; st[0] -= floorf(st[0]); float p = st[0]; o[i] = p < 0.5f ? p * 4 - 1 : 3 - p * 4; } break;
        case OP_SQUARE: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(a[i], st) * INV_SR; st[0] -= floorf(st[0]); float w = b ? clampf(b[i], 0.01f, 0.99f) : 0.5f; o[i] = st[0] < w ? 1.0f : -1.0f; } break;
        case OP_PULSE: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(a[i], st) * INV_SR; if (st[0] >= 1.0f) { st[0] -= floorf(st[0]); o[i] = 1; } else o[i] = 0; } break;
        case OP_NOISE: for (int i = 0; i < BLK; i++) o[i] = rnd(n) * 2.0f - 1.0f; break;
        case OP_DUST: for (int i = 0; i < BLK; i++) { float p = mtofFast(a[i], st) * INV_SR; o[i] = rnd(n) < p ? rnd(n) : 0.0f; } break;
        case OP_WHEEL: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(a[i], st) * INV_SR; st[0] -= floorf(st[0]); o[i] = (c ? c[i] : 0.0f) + b[i] * fastSin01(st[0]); } break;
        case OP_HAZE: {
          // st[0]=current st[1]=target st[2]=prev trig st[3]=coef
          for (int i = 0; i < BLK; i++) {
            if (trig(a[i], st[2])) {
              st[1] = b[i] + (c[i] - b[i]) * rnd(n);
              float g = d ? d[i] : 0.05f;
              st[3] = 1.0f - expf(-1.0f / (clampf(g, 0.0005f, 30.0f) * SR));
            }
            if (st[3] == 0) { st[3] = 0.01f; st[0] = st[1] = b[i]; }
            st[0] += st[3] * (st[1] - st[0]);
            o[i] = st[0];
          }
        } break;
        case OP_TOGO: {
          int steps = n.nargs - 2;
          for (int i = 0; i < BLK; i++) {
            if (trig(a[i], st[1])) st[0] = (float)(((int)st[0] + 1) % steps);
            if (trig(b[i], st[2])) st[0] = (float)((int)(rnd(n) * steps) % steps);
            o[i] = P.nodes[n.args[2 + (int)st[0]]].buf[i];
          }
        } break;
        case OP_RUNGLER: {
          // st[0]=register st[1]=prev clock
          for (int i = 0; i < BLK; i++) {
            if (trig(a[i], st[1])) {
              uint32_t reg = (uint32_t)st[0];
              uint32_t last = (reg >> 7) & 1;
              bool lock = c && c[i] > 0.5f;
              uint32_t in = lock ? last : ((b[i] > 0.0f ? 1u : 0u) ^ last);
              reg = ((reg << 1) | in) & 0xFF;
              st[0] = (float)reg;
            }
            o[i] = (float)(((uint32_t)st[0]) & 7) * (1.0f / 7.0f);
          }
        } break;
        case OP_RELABI: {
          // st[0..3] phases, st[4] prev sum
          static const float R[4] = {1.0f, 1.618f, 1.414f, 0.75f};
          for (int i = 0; i < BLK; i++) {
            float hz = mtofFast(a[i], st);
            float sm = b ? clampf(b[i], 0.0f, 1.0f) : 0.0f;
            float sum = 0;
            for (int k = 0; k < 4; k++) {
              float jit = 1.0f + sm * 0.3f * (rnd(n) - 0.5f);
              st[k] += hz * R[k] * jit * INV_SR; st[k] -= floorf(st[k]);
              sum += fastSin01(st[k]);
            }
            o[i] = (st[4] <= 0 && sum > 0) ? clampf(0.3f + 0.25f * (sum - st[4]) * SR / (hz * 4 + 1e-3f), 0.3f, 1.0f) : 0.0f;
            st[4] = sum;
          }
        } break;

        case OP_LEAK: case OP_HIGH: {
          float def = n.op == OP_LEAK ? 84.0f : 36.0f;
          float p = b ? b[0] : def;
          if (p != st[2] || st[3] == 0) { st[2] = p; st[3] = 1.0f - expf(-kTwoPi * clampf(mtof(p), 1.0f, 18000.0f) * INV_SR); }
          float k = st[3];
          for (int i = 0; i < BLK; i++) { st[0] += k * (a[i] - st[0]); o[i] = n.op == OP_LEAK ? st[0] : a[i] - st[0]; }
        } break;
        case OP_RES: {
          // Chamberlin SVF bandpass; st[0]=low st[1]=band; st[2]=last pitch st[3]=f
          float p = b[0];
          if (p != st[2] || st[3] == 0) { st[2] = p; st[3] = 2.0f * sinf(kPi * clampf(mtof(p), 10.0f, 7000.0f) * INV_SR); }
          float q = c ? clampf(c[0], 0.0f, 0.995f) : 0.9f;
          float damp = 2.0f * (1.0f - q) + 0.01f;
          float f = st[3];
          for (int i = 0; i < BLK; i++) {
            float low = st[0] + f * st[1];
            float high = a[i] - low - damp * st[1];
            float band = f * high + st[1];
            st[0] = low; st[1] = band;
            o[i] = band * damp;
          }
        } break;
        case OP_RING: {
          ModalBank<9> &rb = P.ringBank[n.pool];
          float pitch = b[0];
          int shape = c ? ((int)c[0]) : 0;
          float decay = d ? d[0] : faderToDecay(io->bar[1]);
          rb.setDecay(decay);
          if (pitch != st[0] || shape != (int)st[1]) {
            st[0] = pitch; st[1] = (float)shape;
            float f0 = mtof(pitch);
            if (shape == 3) {
              float k = f0 / 130.81f;   // cave bank follows the pitch relative to C3
              for (int m = 0; m < 9; m++) { rb.setFreq(m, CAVE_LOW[m] * k); rb.setGain(m, CAVE_LOW[m] * k < 16000 ? 1.0f : 0.0f); }
            } else {
              const float *sh = shape == 1 ? SHAPE_BAR : shape == 2 ? SHAPE_MEMBRANE : SHAPE_STRING;
              rb.setShape(f0, sh);
            }
          }
          // same input conditioning as the stock path: x * 0.0625 into the modes
          for (int i = 0; i < BLK; i++) o[i] = rb.process(a[i] * 0.0625f) * 0.1f;
        } break;
        case OP_COCO: {
          Coco &cc = P.coco[n.pool];
          float r = b ? b[0] : 0.5f;
          cc.rate = 0.03f + 0.97f * clampf(r, 0.0f, 1.0f);
          cc.feedback = c ? clampf(c[0], 0.0f, 0.98f) : 0.5f;
          cc.freeze = d ? d[0] > 0.5f : false;
          for (int i = 0; i < BLK; i++) o[i] = cc.process(a[i]);
        } break;
        case OP_THRESH: {
          float lvl = b ? b[0] : 0.1f;
          for (int i = 0; i < BLK; i++) {
            float x = fabsf(a[i]);
            st[0] = x > st[0] ? x : x + 0.99994f * (st[0] - x);
            o[i] = st[0] > lvl ? 1.0f : 0.0f;
          }
        } break;
        case OP_SH: for (int i = 0; i < BLK; i++) { if (trig(b[i], st[1])) st[0] = a[i]; o[i] = st[0]; } break;
        case OP_FLIP: for (int i = 0; i < BLK; i++) { if (trig(a[i], st[1])) st[0] = st[0] > 0.5f ? 0 : 1; o[i] = st[0]; } break;
        case OP_COUNT: for (int i = 0; i < BLK; i++) { int m = (int)b[i]; if (m < 1) m = 1; if (trig(a[i], st[1])) st[0] = (float)(((int)st[0] + 1) % m); o[i] = st[0]; } break;
        case OP_SLEW: { float k = 1.0f - expf(-1.0f / (clampf(b[0], 0.0005f, 30.0f) * SR)); for (int i = 0; i < BLK; i++) { st[0] += k * (a[i] - st[0]); o[i] = st[0]; } } break;
        case OP_SOFT: for (int i = 0; i < BLK; i++) o[i] = softclip(a[i] * (b ? b[i] : 1.0f)); break;
        case OP_WAVE: for (int i = 0; i < BLK; i++) { float g = 1.0f + 8.0f * clampf(b[i], 0.0f, 1.0f); float x = a[i] * g; x = x - 4.0f * floorf((x + 1.0f) * 0.25f); o[i] = fabsf(x - 1.0f) <= 2.0f ? (x <= 1.0f ? x : 2.0f - x) : 0.0f; } break;
        case OP_CRUSH: { float bits = clampf(b[0], 1.0f, 16.0f); float lv = exp2f(bits - 1.0f); for (int i = 0; i < BLK; i++) o[i] = floorf(a[i] * lv + 0.5f) / lv; } break;
        case OP_SRATE: for (int i = 0; i < BLK; i++) { st[0] += mtofFast(b[i], st) * INV_SR; if (st[0] >= 1.0f) { st[0] -= floorf(st[0]); st[1] = a[i]; } o[i] = st[1]; } break;
        case OP_QUANT: {
          int nd = n.nargs - 1;
          for (int i = 0; i < BLK; i++) {
            float p = a[i]; float base = floorf(p / 12.0f) * 12.0f; float best = p; float bd = 1e9f;
            for (int k = 0; k < nd; k++) {
              float deg = P.nodes[n.args[1 + k]].buf[i];
              for (int oc = -12; oc <= 12; oc += 12) { float cand = base + deg + oc; float dd = fabsf(cand - p); if (dd < bd) { bd = dd; best = cand; } }
            }
            o[i] = best;
          }
        } break;
        case OP_PICK: { int nc = n.nargs - 1; for (int i = 0; i < BLK; i++) { int k = ((int)floorf(a[i]) % nc + nc) % nc; o[i] = P.nodes[n.args[1 + k]].buf[i]; } } break;

        case OP_PLUS: for (int i = 0; i < BLK; i++) { float v = 0; for (int k = 0; k < n.nargs; k++) v += P.nodes[n.args[k]].buf[i]; o[i] = v; } break;
        case OP_MINUS: for (int i = 0; i < BLK; i++) o[i] = b ? a[i] - b[i] : -a[i]; break;
        case OP_TIMES: for (int i = 0; i < BLK; i++) { float v = 1; for (int k = 0; k < n.nargs; k++) v *= P.nodes[n.args[k]].buf[i]; o[i] = v; } break;
        case OP_MODO: for (int i = 0; i < BLK; i++) o[i] = a[i] * b[i]; break;
        case OP_DIV: for (int i = 0; i < BLK; i++) o[i] = fabsf(b[i]) < 1e-6f ? 0.0f : a[i] / b[i]; break;
        case OP_MIN: for (int i = 0; i < BLK; i++) { float v = a[i]; for (int k = 1; k < n.nargs; k++) { float w = P.nodes[n.args[k]].buf[i]; if (w < v) v = w; } o[i] = v; } break;
        case OP_MAX: for (int i = 0; i < BLK; i++) { float v = a[i]; for (int k = 1; k < n.nargs; k++) { float w = P.nodes[n.args[k]].buf[i]; if (w > v) v = w; } o[i] = v; } break;
        case OP_ABS: for (int i = 0; i < BLK; i++) o[i] = fabsf(a[i]); break;
        case OP_GT: for (int i = 0; i < BLK; i++) o[i] = a[i] > b[i] ? 1.0f : 0.0f; break;
        case OP_LT: for (int i = 0; i < BLK; i++) o[i] = a[i] < b[i] ? 1.0f : 0.0f; break;

        case OP_LEFT: for (int i = 0; i < BLK; i++) { o[i] = a[i]; outL[i] += a[i]; } break;
        case OP_RIGHT: for (int i = 0; i < BLK; i++) { o[i] = a[i]; outR[i] += a[i]; } break;
        case OP_OUT: for (int i = 0; i < BLK; i++) { o[i] = a[i]; outL[i] += a[i]; outR[i] += a[i]; } break;
        case OP_LIGHTS: case OP_LIGHTSB: {
          float m = 0; for (int i = 0; i < BLK; i++) { o[i] = a[i]; if (fabsf(a[i]) > m) m = fabsf(a[i]); }
          int side = n.op == OP_LIGHTSB; if (m > ledAcc[side]) ledAcc[side] = m;
        } break;
        case OP_JUMP:
          for (int i = 0; i < BLK; i++) {
            o[i] = a[i];
            if (trig(a[i], st[1])) io->jumpRequest = b ? (((int)b[0]) % 12 + 12) % 12 : -1;
          }
          break;
        default: for (int i = 0; i < BLK; i++) o[i] = 0; break;
      }
    }
    // top-level expressions without an output word go to both sides
    for (int t = 0; t < P.ntops; t++) {
      if (P.topIsOutput[t]) continue;
      const float *v = P.nodes[P.tops[t]].buf;
      for (int i = 0; i < BLK; i++) { outL[i] += v[i]; outR[i] += v[i]; }
    }
    for (int s2 = 0; s2 < 2; s2++) if (ledAcc[s2] >= 0) io->led[s2] = ledAcc[s2];
    // NaN guard: if anything blew up, clear all state and carry on.
    bool bad = false;
    for (int i = 0; i < BLK; i++) { if (!finitef(outL[i]) || !finitef(outR[i])) bad = true; }
    if (bad) {
      nanResets++;
      for (int ni = 0; ni < P.count; ni++) if (!P.nodes[ni].constant) { memset(P.nodes[ni].buf, 0, sizeof(P.nodes[ni].buf)); memset(P.nodes[ni].st, 0, sizeof(P.nodes[ni].st)); }
      for (int r = 0; r < P.rings; r++) P.ringBank[r].reset();
      for (int i = 0; i < BLK; i++) outL[i] = outR[i] = 0;
    }
    for (int i = 0; i < BLK; i++) { oL[i] = outL[i]; oR[i] = outR[i]; }
  }

 private:
  // Cached pitch->Hz: recompute only when the pitch changes (st[7] holds the
  // last pitch, st[6] the last Hz; callers pass the slot base).
  static inline float mtofFast(float p, float *st) {
    if (p != st[7] || st[6] == 0) { st[7] = p; st[6] = mtof(p); }
    return st[6];
  }
  static inline float rnd(Node &n) {
    n.rng ^= n.rng << 13; n.rng ^= n.rng >> 17; n.rng ^= n.rng << 5;
    return (n.rng >> 8) * (1.0f / 16777216.0f);
  }
};

}  // namespace fish
}  // namespace wa

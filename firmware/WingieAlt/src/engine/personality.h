// wingie-alt engine: the interface every firmware ("personality") implements.
//
// The hardware layer (firmware/WingieAlt) and the host harness (host/) both
// drive a Personality the same way:
//   control(ui)  ~ every 2 ms on core 1: read keys/faders, set parameters, LEDs
//   audio(...)   per 64-sample block on core 0
// Parameters cross cores as plain 32-bit floats/ints (atomic on the ESP32).
#pragma once
#include "common.h"

namespace wa {

enum LedColor : uint8_t { LED_OFF = 0, LED_WHITE, LED_YELLOW, LED_RED, LED_PURPLE };

struct MidiEvent {
  uint8_t type;   // 0x90 note on, 0x80 note off, 0xB0 cc, 0xD0 pressure, 0xE0 bend
  uint8_t ch;     // 1..16
  uint8_t a, b;
};

struct Ui {
  // Physical state
  float fader[3];          // Mix, Decay, Volume (0..1)
  int oct[2];              // -1, 0, +1 per side
  bool key[2][12];         // held
  bool keyDown[2][12];     // pressed since last control() call
  bool keyUp[2][12];
  bool mode[2];            // mode button held
  bool modeTap[2];         // released after a short press with no key used as shift
  bool modeLong[2];        // became a long hold (>= 600 ms) this call
  bool shiftUsed[2];       // a key was pressed while this mode button was held
  bool lineIn;             // source switch: false = mic, true = line
  uint32_t ms;             // millis()
  // MIDI received since last call
  MidiEvent midi[16];
  int midiCount;
  // Outputs
  LedColor led[2];
  bool ledOn[2];
};

class Personality {
 public:
  virtual ~Personality() {}
  virtual const char *name() const = 0;
  virtual void init() = 0;
  virtual void control(Ui &ui) = 0;
  virtual void audio(const float *inL, const float *inR, float *outL, float *outR, int n) = 0;
  // Optional: save/restore a small state blob (patterns, tunings...).
  virtual int saveState(uint8_t *buf, int cap) { (void)buf; (void)cap; return 0; }
  virtual void loadState(const uint8_t *buf, int len) { (void)buf; (void)len; }
  // Optional: text commands arriving over USB serial (Fish uses this).
  virtual void serialLine(const char *line, void (*reply)(const char *)) { (void)line; (void)reply; }
  // Optional: background work on core 1 (analysis, compiling).
  virtual void idle() {}
  // Called by the firmware when the audio task has overrun its deadline for
  // a while.  Fish uses it to fall back to the previous program.
  virtual void cpuOverload() {}
};

Personality *makePersonality();

// Small key/value file store (LittleFS on the device, a folder on the host).
struct Store {
  virtual ~Store() {}
  virtual int read(const char *key, char *buf, int cap) = 0;      // bytes read, -1 if missing
  virtual bool write(const char *key, const char *data, int len) = 0;
  virtual bool remove(const char *key) = 0;
};
extern Store *store;
extern void (*sleepMs)(int);
// DSP load of the audio task, measured by the firmware (0..1 of the block period).
extern volatile float cpuLoad, cpuPeak;

// Helper: stock-style key to semitone with octave switch. Left side base is
// MIDI 48 (C3), right side one octave higher, as on the stock firmware.
inline int sideNote(int side, int key, int oct) { return 48 + key + oct * 12 + (side ? 12 : 0); }

}  // namespace wa

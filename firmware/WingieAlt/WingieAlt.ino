// wingie-alt — alternative firmwares for the Meng Qi Wingie2.
//
// Hardware layer: codec (AC101), I2S audio task, the two AW9523 key
// expanders, faders, LEDs, MIDI, USB serial, settings.  The sound and the
// behaviour of the panel come from one "personality" chosen at build time
// with -DWA_FW=1..8 (see tools/build.sh).  Pins, codec setup and I2S config
// are taken unchanged from the stock Wingie2 firmware (GPLv3, Meng Qi).

#include <Arduino.h>
#include <Wire.h>
#include <Preferences.h>
#include <LittleFS.h>
#include <WiFi.h>
#include <MIDI.h>
#include <Adafruit_AW9523.h>
#include "driver/i2s.h"
#include "driver/i2c.h"
#include "soc/io_mux_reg.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "xtensa/core-macros.h"
#include "AC101.h"

#include "src/engine/uibuilder.h"
#include "src/personalities/select.h"

#ifndef WA_VERSION
#define WA_VERSION "1.0.0"
#endif

// ------------------------------------------------------------------ globals
namespace wa {
Store *store = nullptr;
void (*sleepMs)(int) = nullptr;
volatile float cpuLoad = 0, cpuPeak = 0;
}

static wa::Personality *P = nullptr;
static AC101 ac;
static Adafruit_AW9523 aw0, aw1;   // aw0: left keys + 4 right keys, aw1: the rest
static Preferences prefs;

struct MidiSettings : public midi::DefaultSettings {
  static const unsigned SysExMaxSize = 16;
  static const bool UseRunningStatus = false;
  static const bool Use1ByteParsing = true;
  static const long BaudRate = 31250;
};
MIDI_CREATE_CUSTOM_INSTANCE(HardwareSerial, Serial2, MIDI, MidiSettings);

// ------------------------------------------------------------------ pins (stock)
static const int lOctPin[2] = {6, 5};   // on aw1
static const int rOctPin[2] = {13, 12}; // on aw1
static const int modePin[2] = {4, 7};   // on aw1
static const int sourcePin = 14;        // on aw1
static const int intn[2] = {23, 5};
static const int rstn[2] = {22, 19};
static const int potPin[3] = {34, 39, 36};
static const int ledPin[2][2] = {{14, 13}, {21, 15}};
static const uint16_t SOURCES[2] = {0x1040, 0x0408};   // MIC, LINE
#define MIC_BOOST 0xAAC4
#define DAC_VOL 0xA2A2

// LED colour codes (stock: white 3, yellow 2, red 0, purple 1).  Red is always
// lit on the Wingie's LEDs, so "off" shows as red.
static uint8_t ledCode(wa::LedColor c, bool on) {
  if (!on) return 0;
  switch (c) { case wa::LED_WHITE: return 3; case wa::LED_YELLOW: return 2; case wa::LED_PURPLE: return 1; default: return 0; }
}

// ------------------------------------------------------------------ store (LittleFS)
struct FsStore : wa::Store {
  int read(const char *key, char *buf, int cap) override {
    File f = LittleFS.open(key, "r");
    if (!f) return -1;
    int n = f.read((uint8_t *)buf, cap);
    f.close();
    return n;
  }
  bool write(const char *key, const char *data, int len) override {
    File f = LittleFS.open(key, "w");
    if (!f) return false;
    int n = f.write((const uint8_t *)data, len);
    f.close();
    return n == len;
  }
  bool remove(const char *key) override { return LittleFS.remove(key); }
};
static FsStore fsStore;

// ------------------------------------------------------------------ codec helper
static void acWriteReg(uint8_t reg, uint16_t val) {
  uint8_t buf[2] = {uint8_t(val >> 8), uint8_t(val & 0xff)};
  i2c_cmd_handle_t cmd = i2c_cmd_link_create();
  i2c_master_start(cmd);
  i2c_master_write_byte(cmd, (AC101_ADDR << 1) | WRITE_BIT, ACK_CHECK_EN);
  i2c_master_write_byte(cmd, reg, ACK_CHECK_EN);
  i2c_master_write(cmd, buf, 2, ACK_CHECK_EN);
  i2c_master_stop(cmd);
  i2c_master_cmd_begin((i2c_port_t)I2C_MASTER_NUM, cmd, 1000 / portTICK_RATE_MS);
  i2c_cmd_link_delete(cmd);
}

// ------------------------------------------------------------------ audio task (core 0)
static const int BLOCK = 64;
static const float CYCLES_PER_BLOCK = 240e6f * BLOCK / 44100.0f;
static volatile int overrunBlocks = 0;
static volatile bool overloadFlag = false;
static volatile bool audioReady = false;

static void i2sInit() {
  i2s_pin_config_t pins = {};
  pins.bck_io_num = 27; pins.ws_io_num = 26; pins.data_out_num = 25; pins.data_in_num = 35;   // A1S board
  i2s_config_t cfg = {};
  cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_RX);
  cfg.sample_rate = 44100;
  cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT;
  cfg.channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT;
  cfg.communication_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_I2S | I2S_COMM_FORMAT_I2S_MSB);
  cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL3;
  cfg.dma_buf_count = 3;
  cfg.dma_buf_len = BLOCK;
  cfg.use_apll = true;
  i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr);
  i2s_set_pin(I2S_NUM_0, &pins);
  PIN_FUNC_SELECT(PERIPHS_IO_MUX_GPIO0_U, FUNC_GPIO0_CLK_OUT1);
  REG_WRITE(PIN_CTRL, 0xFFFFFFF0);
}

static void audioTask(void *) {
  static int32_t rx[BLOCK * 2], tx[BLOCK * 2];
  static float inL[BLOCK], inR[BLOCK], outL[BLOCK], outR[BLOCK];
  const float DIV = 4.6566129e-10f, MUL = 2147483647.0f;
  float loadSm = 0;
  for (;;) {
    size_t n = 0;
    i2s_read(I2S_NUM_0, rx, sizeof rx, &n, portMAX_DELAY);
    uint32_t c0 = XTHAL_GET_CCOUNT();
    for (int i = 0; i < BLOCK; i++) { inL[i] = rx[2 * i] * DIV; inR[i] = rx[2 * i + 1] * DIV; }
    if (audioReady) P->audio(inL, inR, outL, outR, BLOCK);
    else for (int i = 0; i < BLOCK; i++) outL[i] = outR[i] = 0;
    for (int i = 0; i < BLOCK; i++) {
      float l = outL[i] > 1.0f ? 1.0f : (outL[i] < -1.0f ? -1.0f : outL[i]);
      float r = outR[i] > 1.0f ? 1.0f : (outR[i] < -1.0f ? -1.0f : outR[i]);
      tx[2 * i] = (int32_t)(l * MUL); tx[2 * i + 1] = (int32_t)(r * MUL);
    }
    uint32_t used = XTHAL_GET_CCOUNT() - c0;
    float load = used / CYCLES_PER_BLOCK;
    loadSm += 0.01f * (load - loadSm);
    wa::cpuLoad = loadSm;
    if (load > wa::cpuPeak) wa::cpuPeak = load;
    // sustained overrun (> 90% for ~60 ms) -> ask the personality to back off
    if (load > 0.9f) { if (++overrunBlocks > 40) { overloadFlag = true; overrunBlocks = 0; } }
    else if (overrunBlocks > 0) overrunBlocks--;
    size_t w = 0;
    i2s_write(I2S_NUM_0, tx, sizeof tx, &w, portMAX_DELAY);
  }
}

// ------------------------------------------------------------------ MIDI -> queue
static wa::MidiEvent midiQ[32];
static volatile int midiHead = 0, midiTail = 0;
static portMUX_TYPE midiMux = portMUX_INITIALIZER_UNLOCKED;
static void midiPush(uint8_t type, uint8_t ch, uint8_t a, uint8_t b) {
  portENTER_CRITICAL(&midiMux);
  int h = midiHead, nh = (h + 1) & 31;
  if (nh != midiTail) { midiQ[h] = {type, ch, a, b}; midiHead = nh; }
  portEXIT_CRITICAL(&midiMux);
}
static void onNoteOn(byte ch, byte n, byte v) { midiPush(v ? 0x90 : 0x80, ch, n, v); }
static void onNoteOff(byte ch, byte n, byte v) { midiPush(0x80, ch, n, v); }
static void onCC(byte ch, byte c, byte v) { midiPush(0xB0, ch, c, v); }
static void onPressure(byte ch, byte v) { midiPush(0xD0, ch, v, 0); }
static void onBend(byte ch, int v) { midiPush(0xE0, ch, (v + 8192) & 127, ((v + 8192) >> 7) & 127); }

// ------------------------------------------------------------------ settings
static char prefKey[12];
static void saveState() {
  uint8_t buf[512];
  int n = P->saveState(buf, sizeof buf);
  if (n <= 0) return;
  prefs.begin("wingiealt", false);
  prefs.putBytes(prefKey, buf, n);
  prefs.end();
  Serial.printf("saved %d bytes of settings\n", n);
}
static void loadState() {
  uint8_t buf[512];
  prefs.begin("wingiealt", true);
  size_t n = prefs.getBytesLength(prefKey);
  if (n > 0 && n <= sizeof buf) { prefs.getBytes(prefKey, buf, n); P->loadState(buf, (int)n); }
  prefs.end();
}

// ------------------------------------------------------------------ control task (core 1)
static volatile bool keyIrq[2] = {false, false};
static void IRAM_ATTR irq0() { keyIrq[0] = true; }
static void IRAM_ATTR irq1() { keyIrq[1] = true; }

static wa::RawPanel raw;
static wa::UiBuilder uiBuilder;
static wa::Ui ui;
static bool keyState[2][12];
static bool modeState[2];
static int volumeLevel = 0;   // headphone volume ramp (stock: 0..63 over ~1.6 s)
static bool lineIn = false;
// MIDI CC overrides for faders (last writer wins, like stock)
static float ccFader[3] = {-1, -1, -1};
static int faderAtCC[3] = {0, 0, 0};
static bool midiKey[2][12];

static void readKeysAw0() {
  for (int i = 0; i < 16; i++) {
    bool v = !aw0.digitalRead(i);   // pressed = low
    if (i < 8) keyState[0][7 - i] = v;
    else if (i < 12) keyState[0][11 - i + 8] = v;
    else keyState[1][i - 12] = v;
  }
}
static void readKeysAw1() {
  for (int i = 0; i < 4; i++) keyState[1][3 - i + 4] = !aw1.digitalRead(i);
  for (int i = 8; i < 12; i++) keyState[1][11 - i + 8] = !aw1.digitalRead(i);
  modeState[0] = !aw1.digitalRead(modePin[0]);
  modeState[1] = !aw1.digitalRead(modePin[1]);
}

static void setLeds() {
  for (int s = 0; s < 2; s++) {
    uint8_t code = ledCode(ui.led[s], ui.ledOn[s]);
    for (int b = 0; b < 2; b++) digitalWrite(ledPin[s][b], !((code >> b) & 1));
  }
}

static void controlTask(void *) {
  Wire.begin(17, 18);
  for (int i = 0; i < 2; i++) { pinMode(rstn[i], OUTPUT); digitalWrite(rstn[i], HIGH); pinMode(intn[i], INPUT); }
  delay(5);
  if (!aw0.begin(0x58)) Serial.println("AW9523 0: not found");
  if (!aw1.begin(0x59)) Serial.println("AW9523 1: not found");
  aw0.reset(); aw1.reset();
  for (int i = 0; i < 16; i++) { aw0.pinMode(i, INPUT); aw0.enableInterrupt(i, true); aw1.pinMode(i, INPUT); aw1.enableInterrupt(i, true); }
  for (int i = 0; i < 16; i += 8) { aw0.digitalRead(i); aw1.digitalRead(i); }
  attachInterrupt(digitalPinToInterrupt(intn[0]), irq0, FALLING);
  attachInterrupt(digitalPinToInterrupt(intn[1]), irq1, FALLING);

  esp_err_t err = ESP_FAIL;
  for (int a = 0; a < 5 && err != ESP_OK; a++) { err = ac.begin(); if (err != ESP_OK) delay(100); }
  if (err != ESP_OK) Serial.println("AC101: init failed, continuing");
  acWriteReg(ADC_SRCBST_CTRL, MIC_BOOST);
  acWriteReg(OMIXER_BST1_CTRL, 0x56DB);
  ac.SetVolumeHeadphone(0);
  ac.SetVolumeSpeaker(0);
  acWriteReg(OMIXER_SR, 0x0102);
  acWriteReg(DAC_VOL_CTRL, DAC_VOL);
  lineIn = !aw1.digitalRead(sourcePin);
  acWriteReg(ADC_SRC, SOURCES[lineIn]);

  for (int s = 0; s < 2; s++) for (int b = 0; b < 2; b++) pinMode(ledPin[s][b], OUTPUT);
  readKeysAw0(); readKeysAw1();

  // both Mode buttons held at power-up: forget this firmware's saved settings
  if (modeState[0] && modeState[1]) {
    prefs.begin("wingiealt", false); prefs.remove(prefKey); prefs.end();
    Serial.println("settings cleared");
    while (!aw1.digitalRead(modePin[0]) || !aw1.digitalRead(modePin[1])) delay(10);
  }

  P->init();
  loadState();
  audioReady = true;

  memset(&raw, 0, sizeof raw);
  memset(&ui, 0, sizeof ui);
  uint32_t lastRefresh = 0, lastVol = 0;
  bool sourceMuted = false; uint32_t sourceAt = 0;
  for (;;) {
    uint32_t now = millis();
    // fade in like the stock firmware (avoids a thump at power-up)
    if (volumeLevel < 63 && now - lastVol > 25) { lastVol = now; ac.SetVolumeHeadphone(++volumeLevel); }
    if (keyIrq[0]) { keyIrq[0] = false; readKeysAw0(); }
    if (keyIrq[1]) { keyIrq[1] = false; readKeysAw1(); }
    if (now - lastRefresh > 500) { lastRefresh = now; readKeysAw0(); readKeysAw1(); }   // anti-stuck, as stock

    for (int i = 0; i < 3; i++) {
      int v = analogRead(potPin[i]);
      if (ccFader[i] >= 0 && abs(v - faderAtCC[i]) > 256) ccFader[i] = -1;   // fader moved: it takes over again
      raw.fader[i] = ccFader[i] >= 0 ? ccFader[i] : v / 4095.0f;
    }
    raw.oct[0] = -(int)!aw1.digitalRead(lOctPin[0]) + (int)!aw1.digitalRead(lOctPin[1]);
    raw.oct[1] = -(int)!aw1.digitalRead(rOctPin[0]) + (int)!aw1.digitalRead(rOctPin[1]);

    // source switch: mute, switch the ADC, unmute (stock timing)
    bool src = !aw1.digitalRead(sourcePin);
    if (src != lineIn && !sourceMuted) { lineIn = src; ac.SetVolumeHeadphone(0); sourceMuted = true; sourceAt = now; acWriteReg(ADC_SRC, SOURCES[lineIn]); }
    if (sourceMuted && now - sourceAt > 55) { sourceMuted = false; ac.SetVolumeHeadphone(volumeLevel); }
    raw.lineIn = lineIn;

    // MIDI: channel 1 notes = left keys, channel 2 = right keys; CC 11/1/7 = Mix/Decay/Volume
    int nm = 0; wa::MidiEvent evs[16];
    portENTER_CRITICAL(&midiMux);
    while (midiTail != midiHead && nm < 16) { evs[nm++] = midiQ[midiTail]; midiTail = (midiTail + 1) & 31; }
    portEXIT_CRITICAL(&midiMux);
    for (int i = 0; i < nm; i++) {
      wa::MidiEvent &e = evs[i];
      if ((e.type == 0x90 || e.type == 0x80) && (e.ch == 1 || e.ch == 2)) midiKey[e.ch - 1][e.a % 12] = e.type == 0x90;
      if (e.type == 0xB0) {
        int f = e.a == 11 ? 0 : e.a == 1 ? 1 : e.a == 7 ? 2 : -1;
        if (f >= 0) { ccFader[f] = e.b / 127.0f; faderAtCC[f] = analogRead(potPin[f]); }
      }
    }
    for (int s = 0; s < 2; s++) { for (int k = 0; k < 12; k++) raw.key[s][k] = keyState[s][k] || midiKey[s][k]; raw.mode[s] = modeState[s]; }
    raw.ms = now;

    bool save = uiBuilder.build(raw, ui);
    for (int i = 0; i < nm; i++) ui.midi[ui.midiCount++] = evs[i];
    if (overloadFlag) { overloadFlag = false; P->cpuOverload(); Serial.println("! audio overload: the personality backed off"); }
    P->control(ui);
    if (save) { saveState(); for (int s = 0; s < 2; s++) { ui.led[s] = wa::LED_WHITE; ui.ledOn[s] = true; } }
    setLeds();
    vTaskDelay(2 / portTICK_PERIOD_MS);
  }
}

// ------------------------------------------------------------------ serial
static void reply(const char *m) { Serial.println(m); }
static char lineBuf[512];
static int lineLen = 0;

static void handleLine(const char *line) {
  if (!strcmp(line, "info")) {
    Serial.printf("wingie-alt %s  firmware %d: %s\n", WA_VERSION, WA_FW, P->name());
    Serial.printf("cpu %d%% (peak %d%%)  free heap %u\n", (int)(wa::cpuLoad * 100), (int)(wa::cpuPeak * 100), (unsigned)ESP.getFreeHeap());
    return;
  }
  if (!strcmp(line, "cpu")) { Serial.printf("cpu %d%% (peak %d%%)\n", (int)(wa::cpuLoad * 100), (int)(wa::cpuPeak * 100)); wa::cpuPeak = 0; return; }
  P->serialLine(line, reply);
}

// ------------------------------------------------------------------ setup / loop
static void sleepImpl(int ms) { vTaskDelay(ms / portTICK_PERIOD_MS); }

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_MODE_NULL);
  btStop();
  snprintf(prefKey, sizeof prefKey, "fw%d", WA_FW);
  if (!LittleFS.begin(true)) Serial.println("LittleFS: mount failed");
  else LittleFS.mkdir("/fish");
  wa::store = &fsStore;
  wa::sleepMs = sleepImpl;
  P = wa::makePersonalityById(WA_FW);

  Serial2.begin(MidiSettings::BaudRate, SERIAL_8N1, 16, -1);   // RX only (TX2 would clash with I2C SDA)
  MIDI.begin(MIDI_CHANNEL_OMNI);
  MIDI.setHandleNoteOn(onNoteOn);
  MIDI.setHandleNoteOff(onNoteOff);
  MIDI.setHandleControlChange(onCC);
  MIDI.setHandleAfterTouchChannel(onPressure);
  MIDI.setHandlePitchBend(onBend);
  MIDI.turnThruOff();

  i2sInit();
  xTaskCreatePinnedToCore(audioTask, "audio", 6144, nullptr, 24, nullptr, 0);
  xTaskCreatePinnedToCore(controlTask, "control", 12288, nullptr, 1, nullptr, 1);
  Serial.printf("wingie-alt %s: %s\n", WA_VERSION, P->name());
}

void loop() {
  MIDI.read();
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r') continue;
    if (c == '\n') { lineBuf[lineLen] = 0; if (audioReady) handleLine(lineBuf); lineLen = 0; }
    else if (lineLen < (int)sizeof lineBuf - 1) lineBuf[lineLen++] = c;
  }
  if (audioReady) {
    P->idle();
    // Fish: tell the user when an overload sent it back to the previous program
    if (WA_FW == 8) {
      wa::FishP *f = (wa::FishP *)P;
      if (f->overloadNotice) { f->overloadNotice = false; Serial.println("! too heavy for the Wingie: back to the previous program (try fewer rings)"); }
    }
  }
  delay(1);
}

// Picks the personality compiled into this firmware.  WA_FW is set by the
// build script (tools/build.sh) or the host harness.
#pragma once
#include "wingiequantus.h"
#include "knot.h"
#include "fourbit.h"
#include "ground.h"
#include "relabi.h"
#include "metastaseis.h"
#include "talkingdrum.h"
#include "fishp.h"

#ifndef WA_FW
#define WA_FW 8
#endif

namespace wa {

struct FirmwareInfo { int id; const char *slug; const char *title; };
static const FirmwareInfo FIRMWARES[8] = {
  {1, "wingiequantus", "Wingiequantus"},
  {2, "knot", "Knot"},
  {3, "fourbit", "Four Bit Modulo"},
  {4, "ground", "Tuned to the Ground"},
  {5, "relabi", "Relabi"},
  {6, "metastaseis", "Metastaseis"},
  {7, "talkingdrum", "Talking Drum"},
  {8, "fish", "Fish for Wingie"},
};

inline Personality *makePersonalityById(int id) {
  switch (id) {
    case 1: return new Wingiequantus();
    case 2: return new Knot();
    case 3: return new FourBit();
    case 4: return new Ground();
    case 5: return new RelabiP();
    case 6: return new Metastaseis();
    case 7: return new TalkingDrum();
    default: return new FishP();
  }
}

}  // namespace wa

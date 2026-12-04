// Factory Fish programs (slots 0-11).  Also shipped as files in fish/.
#pragma once

namespace wa {

struct FishFactory { const char *name; const char *src; };

static const FishFactory FISH_FACTORY[12] = {
{"wingie",
"{ ; wingie: the stock String mode written in fish\n"
"  ; keys pick the note, Mix fader = (bar), Decay fader sets ring decay\n"
"  (left  (plus (times (ring (mic) (note) 0) (bar))   (times (mic) (minus 1 (bar)))))\n"
"  (right (plus (times (ringb (micb) (noteb) 0) (bar)) (times (micb) (minus 1 (bar)))))\n"
"}\n"},

{"pleasantly drunk, with wings",
"{ ; pleasantly drunk, with wings: random pulses and wind ring the\n"
"  ; Wingie, then two Coco delays\n"
"  ; with different clocks left and right make a pseudo reverb\n"
"  (left  (plus (ring (plus (times 6 (dust (wheel -40 20 -10)))\n"
"                           (times (leak (noise) 60) (wheelb -70 0.6 0.6))\n"
"                           (mic))\n"
"                     (note) 0)\n"
"               (coco (ring) 0.33 0.6)))\n"
"  (right (plus (ringb (plus (times 6 (dustb (wheelc -47 20 -12)))\n"
"                            (times (leakb (noise) 55) (wheeld -63 0.6 0.6))\n"
"                            (micb))\n"
"                      (noteb) 2)\n"
"               (cocob (ringb) 0.41 0.55)))\n"
"}\n"},

{"knot",
"{ ; knot: two runglers play the rings: a Double Knot inside the Wingie\n"
"  (left  (ring (plus (times 6 (pulse (wheel -30 6 -12))) (mic))\n"
"               (plus (note) (times 12 (rungler (pulse) (square -5)))) 0))\n"
"  (right (ringb (plus (times 6 (pulseb (wheelb -33 6 -16))) (micb))\n"
"                (plus (noteb) (times 7 (runglerb (pulseb) (squareb -9)))) 1))\n"
"}\n"},

{"relabi",
"{ ; relabi: summed LFOs pulse at their zero crossings; hold key B to get drunk\n"
"  (left  (ring (plus (times 6 (relabi -22 (key 11))) (mic)) (note) 1))\n"
"  (right (ringb (plus (times 6 (relabib -19 (keyb 11))) (micb)) (noteb) 1))\n"
"}\n"},

{"underpass",
"{ ; underpass: noise decides each 16th: 1 plays, 0 rests. left and right clocks\n"
"  ; differ slightly so the loops phase (a tiny Four Bit Modulo)\n"
"  (left  (ring (times 6 (pulse 0) (gt (sh (noise) (pulse)) 0))\n"
"               (togo (pulsec -26) (dust -50) 60 63 67 70 72) 0))\n"
"  (right (ringb (times 6 (pulseb 0.3) (gt (shb (noise) (pulseb)) 0))\n"
"                (togob (pulsed -27) (dustb -50) 36 43 48 39) 0))\n"
"}\n"},

{"talking drum",
"{ ; talking drum: membranes squeezed by loudness: play louder, the drum talks higher\n"
"  (left  (ring (mic)  (plus (note) -12 (times 30 (leak (abs (mic)) 20))) 2))\n"
"  (right (ringb (micb) (plus (noteb) -12 (times 30 (leakb (abs (micb)) 20))) 2))\n"
"}\n"},

{"cave choir",
"{ ; cave choir: the factory cave bank, drifting: haze walks its pitch on random dust\n"
"  (left  (ring (plus (mic) (times 3 (dust -10))) (haze (dustb -40) 40 52 2) 3))\n"
"  (right (ringb (plus (micb) (times 3 (dustc -11))) (hazeb (dustd -42) 40 52 2) 3))\n"
"}\n"},

{"bath",
"{ ; bath: relabi pulses -> the Wingie -> a resonant filter -> two Coco\n"
"  ; delays, panned by one slow LFO and its inverse (verso / inverso)\n"
"  (left  (times 2.5 (coco (res (ring (plus (times 6 (relabi -18 0.7)) (mic)) (note) 1)\n"
"                           (wheel -50 18 80) 0.8)\n"
"                      0.45 0.5)\n"
"                (wheelb -48 0.5 0.5)))\n"
"  (right (times 2.5 (cocob (res) 0.52 0.5) (minus 1 (wheelb))))\n"
"}\n"},

{"digitamblamah",
"{ ; digitamblamah: binary sequences trigger short tones; the two\n"
"  ; registers also FM an oscillator that runs through the Coco\n"
"  (left  (ring (times 6 (pulse -6) (rungler (pulse) (square -11)))\n"
"               (plus (note) (times 12 (rungler))) 0))\n"
"  (right (ringb (times 6 (pulseb -5.5) (runglerb (pulseb) (squareb -13)))\n"
"                (plus (noteb) (times 12 (runglerb))) 0))\n"
"  (out (times 0.3 (coco (sine (plus 72 (times 24 (rungler) (runglerb)))) 0.2 0.4)))\n"
"}\n"},

{"midi",
"{ ; midi: play the Wingie from MIDI: the note tunes the ring, held notes rain dust\n"
"  (out (ring (plus (in) (times 6 (mvel) (dust (plus 20 (times 50 (mgate))))))\n"
"             (mnote) 0))\n"
"}\n"},

{"lights",
"{ ; lights: a ring that hears itself: its own output fed back through a leak.\n"
"  ; Mix fader = feedback amount. the LEDs follow the sound\n"
"  (out (times 0.5 (lights (ring (plus (mic) (soft (times (bar) 15 (leak (ring) 70)))) (note) 2))))\n"
"}\n"},

{"blank",
"{ ; blank: start here\n  (left (ring (mic) (note))) (right (ringb (micb) (noteb))) }\n"},
};

}  // namespace wa

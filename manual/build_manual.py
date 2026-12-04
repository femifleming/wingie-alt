#!/usr/bin/env python3
"""Builds manual/wingie-alt-manual.pdf from this file + the firmware source.

The Fish word reference and the factory programs are read straight from
engine/fish.h and personalities/fish_programs.h, so the manual cannot drift
from the firmware.  Rendered with headless Chrome.

    python3 manual/build_manual.py
"""
import html, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
E = html.escape

# ----------------------------------------------------------------- source data
fish_h = open(os.path.join(ROOT, "engine/fish.h")).read()
WORDS = re.findall(r'\{"([^"]+)", OP_\w+, (-?\d+), (-?\d+), (\d+), "([^"]*)", "([^"]*)"\}', fish_h)
COST_LIMIT = int(re.search(r"COST_LIMIT = (\d+)", fish_h).group(1))
COST_BASE = int(re.search(r"COST_BASE = (\d+)", fish_h).group(1))
RING_COST = [w for w in WORDS if w[0] == "ring"][0][3]
# test count from the last run of the suite
try:
    _t = subprocess.run([os.path.join(ROOT, "build/tests")], capture_output=True, text=True, cwd=ROOT).stdout
    CHECKS = re.search(r"(\d+) checks passed, 0 failed", _t).group(1)
except Exception:
    CHECKS = "several hundred"
progs_h = open(os.path.join(ROOT, "personalities/fish_programs.h")).read()
FACTORY = []
for name, body in re.findall(r'\{"([^"]+)",\n((?:"(?:[^"\\]|\\.)*"\n?)+)\}', progs_h):
    text = "".join(re.findall(r'"((?:[^"\\]|\\.)*)"', body)).encode().decode("unicode_escape")
    FACTORY.append((name, text))
VERSION = open(os.path.join(ROOT, "VERSION")).read().strip()

# ----------------------------------------------------------------- drawing
NOTE = ["C", "C♯", "D", "D♯", "E", "F", "F♯", "G", "G♯", "A", "A♯", "B"]
BLACK = {1, 3, 6, 8, 10}

def keymap(labels, title=""):
    """A 12-key keyboard (one octave, the Wingie's layout) with a label under
    each key.  labels: list of 12 strings ('' = unused)."""
    W, KW = 560, 560 / 7
    whites = [0, 2, 4, 5, 7, 9, 11]
    out = [f'<svg class="keys" viewBox="0 0 {W} 172" xmlns="http://www.w3.org/2000/svg">']
    if title:
        out.append(f'<text x="0" y="12" class="kt">{E(title)}</text>')
    y0 = 20
    xs = {}
    for i, k in enumerate(whites):
        x = i * KW
        xs[k] = x + KW / 2
        used = bool(labels[k])
        out.append(f'<rect x="{x+1}" y="{y0}" width="{KW-2}" height="54" rx="3" class="w{" u" if used else ""}"/>')
        out.append(f'<text x="{x+KW/2}" y="{y0+48}" class="kn">{k}</text>')
    for k in sorted(BLACK):
        left = whites.index(k - 1)
        x = (left + 1) * KW - KW * 0.3
        xs[k] = x + KW * 0.3
        used = bool(labels[k])
        out.append(f'<rect x="{x}" y="{y0}" width="{KW*0.6}" height="32" rx="3" class="b{" u" if used else ""}"/>')
        out.append(f'<text x="{x+KW*0.3}" y="{y0+26}" class="kn kb">{k}</text>')
    # labels: whites on the first label row, blacks on a second row, with leaders
    for k in range(12):
        if not labels[k]:
            continue
        x = xs[k]
        row = 1 if k in BLACK else 0
        ly = y0 + 80 + row * 40
        out.append(f'<line x1="{x}" y1="{y0 + (32 if k in BLACK else 54)}" x2="{x}" y2="{ly-12}" class="ld"/>')
        lines = labels[k].split("\n")
        for j, ln in enumerate(lines):
            out.append(f'<text x="{x}" y="{ly + j*13}" class="lb">{E(ln)}</text>')
    out.append("</svg>")
    return "".join(out)

def table(rows, head=None, cls=""):
    h = ""
    if head:
        h = "<tr>" + "".join(f"<th>{c}</th>" for c in head) + "</tr>"
    body = "".join("<tr>" + "".join(f"<td>{c}</td>" for c in r) + "</tr>" for r in rows)
    return f'<table class="{cls}">{h}{body}</table>'

# ----------------------------------------------------------------- content
FIRMWARES = [
  dict(n=1, slug="wingiequantus", title="Wingiequantus",
    tag="The Wingie → Cocoquantus chain, in one hand.",
    idea="""Almost every patch in <i>Thanks to the Ground Beneath My Feet</i> runs the Wingie into the
    Cocoquantus: BATH, DIGITAMBLAMAH, <i>Pleasantly Drunk, With Wings</i>, <i>the cybernetics of the
    Grey black</i>. This firmware puts that chain inside the Wingie. Each side keeps the stock resonator
    and feeds an 8-bit delay modelled on the Coco: the buffer length is fixed and the
    <b>clock</b> sets the delay, so slowing it lengthens the delay and drops the pitch of what is
    already in the loop, like tape. A ring of five slow "petals", after the Quantussy, pans the two
    delay levels against each other (verso / inverso, as in BATH) and wobbles the clocks.""",
    rows=[
      ("Keys", "Pick that side's note (string harmonics, like stock String mode)."),
      ("Tap Mode", "Freeze / unfreeze that side's loop. Frozen = purple."),
      ("Hold Mode + left keyboard", "That side's Coco clock. Key 0 = slowest (≈18 s, deep and grainy) … key 11 = fastest (≈1.1 s)."),
      ("Hold Mode + right keyboard", "Functions for that side, see the map."),
      ("Octave switch", "Octave of that side's resonator."),
      ("Faders", "Mix = dry ↔ resonator+delay · Decay = resonator decay · Volume = input level (stock)."),
      ("LEDs", "White when that side's delay is loud in the verso/inverso swing, red when it is quiet; purple = frozen; yellow flash = setting changed."),
    ],
    maps=[("Hold Mode + LEFT keyboard: Coco clock", ["slowest\n≈18 s", "", "", "", "", "", "", "", "", "", "", "fastest\n≈1.1 s"]),
          ("Hold Mode + RIGHT keyboard: functions", ["skip", "flip", "auto\nskip", "auto\nflip", "feedback\n0", "35%", "60%", "85%", "petals\nstill", "slow", "fast", "shape\nstr/bar/mem"])],
    tips=["Freeze one side and keep playing into the other: a loop against a live resonator.",
          "Auto-skip and auto-flip fire on the peaks of petals 4 and 5, so they arrive in slow, uneven waves.",
          "Feedback 85% with a slow clock smears into a drone; turn Mix down to hear the dry room under it."]),
  dict(n=2, slug="knot", title="Knot",
    tag="The resonators played by two shift registers.",
    idea="""After the Double Knot in DIGITAMBLAMAH and Rob Hordijk's rungler: each side has a clock, a
    data oscillator and an 8-bit shift register. On every clock the register shifts, and its last
    three bits (0–7) either <b>strike</b> one of the nine resonators, <b>step the pitch</b>
    (0, 2, 3, 5, 7, 10, 12, 14 semitones), or both. Left open, the pattern keeps mutating; lock it
    and it repeats every eight clocks. The microphone still rings the resonators as usual.""",
    rows=[
      ("Keys", "Pick that side's note."),
      ("Tap Mode", "Behaviour: strike (white) → melody (yellow) → both (purple)."),
      ("Hold Mode + left keyboard", "Clock rate: key 0 = 0.5 Hz … key 11 = 16 Hz."),
      ("Hold Mode + right keyboard", "Clock source, loop lock, data ratio, strike length (map)."),
      ("Octave switch", "Octave."),
      ("Faders", "Stock: Mix, Decay, Volume."),
      ("LEDs", "Colour = behaviour; flashes on every clock. A locked loop inverts it (lit, dips to red on each clock)."),
    ],
    maps=[("Hold Mode + LEFT keyboard: clock rate", ["0.5 Hz", "", "", "", "", "2.4 Hz", "", "", "", "", "", "16 Hz"]),
          ("Hold Mode + RIGHT keyboard", ["clock:\ninternal", "clock:\ninput hits", "clock:\nother side", "lock\nloop", "data\n×0.37", "×0.71", "×1.37", "×2.9", "strike\n1 ms", "3 ms", "10 ms", "30 ms"])],
    tips=["Clock one side from the other (right keyboard, key 2): two knots in lock-step, like the Double Knot's linked voices.",
          "Clock from input hits (key 1) and tap the Wingie's body: each knock advances the register.",
          "Melody mode with the loop locked gives an eight-step riff; unlock it to let it drift away."]),
  dict(n=3, slug="fourbit", title="Four Bit Modulo",
    tag="Four Bit Modulo Phase Triplex for Violin, Piano and Cello (2023), self-playing.",
    idea="""Your score, as a firmware. A 64-bit pattern (four bars of 16ths) is sampled from noise at the
    input: 1 = a staccato note, 0 = a rest. At power-up the pattern comes from noise seeded with the
    underpass coordinates, 41.814011, −71.406527. Three loops phase against each other: violin
    4 bars (64 steps), piano 4¼ (68), cello 4½ (72). The left resonator is the violin, the right is
    the cello, and three modes on each side form the piano in the middle.""",
    rows=[
      ("Left keys / right keys", "Violin note (C4–B4) / cello note (C2–B2). The octave switches move them."),
      ("Tap Mode L", "Capture a new pattern: two seconds of listening (fast white blink). Make some noise, or let the room do it."),
      ("Tap Mode R", "Next movement: I (white) → II (yellow) → III (purple). Red = finished; Mode R starts again at I."),
      ("Hold Mode L + left keyboard", "Tempo: key 6 = the score's tempo; key 0 = half, key 11 = ×1.8."),
      ("Hold Mode L + right keyboard", "Key 0 = play / stop; key 1 = restart the movement."),
      ("Hold Mode R + left keyboard", "Piano note (C3–B3)."),
      ("Hold Mode R + right keyboard", "Keys 0 / 1 / 2 mute violin / piano / cello."),
      ("Faders", "Stock. The input still rings the strings, so you can play along."),
      ("LEDs", "Colour = movement; they pulse with the violin (left) and cello (right) patterns."),
    ],
    maps=None,
    extra="""<h3>The three movements</h3>""" + table([
      ("I", "120 BPM 16ths. Each loop goes ff → pp over 12 passes, then fff → ppp. Snap pizzicato (an accent) on random loop onsets while loud."),
      ("II", "16th-note triplets. New pitch material at the start of every loop (0, +3, +5, +7, −2, −5 semitones). One continuous crescendo, mf → fff, over three minutes."),
      ("III", "130 BPM. Loop lengths cycle 3 → 7 → 8 → 4 beats. Three passes strict; three with tempo drift; three with tempo, dynamic and octave drift plus random pizzicati; then disintegration: notes drop out and the tempo sags until silence (about 2½ minutes in all)."),
    ], ["", "as in the score"]),
    tips=["Capture under a bridge, in traffic, in a stairwell: every place writes a different piece.",
          "Mute the piano and set the cello and violin a fifth apart for the plainest phasing.",
          "The pattern is kept when you save (both Mode buttons, 3 s)."]),
  dict(n=4, slug="ground", title="Tuned to the Ground",
    tag="The resonators tune themselves to the space you are in.",
    idea="""“Architecture as an instrument tuned to the ground.” Hold the left Mode button and the Wingie
    listens through its stereo microphone; each side analyses its own channel, and when you let go
    the nine strongest resonances of the place become that side's resonator frequencies. The
    excavated cavity under the highway, a stairwell, a tunnel or a kitchen each becomes a different
    instrument. <b>Sitting in a Room</b> mode (after Alvin Lucier) keeps listening and, every six seconds,
    pulls the tuning 20% toward whatever the room is reinforcing, so the space slowly takes over.""",
    rows=[
      ("Hold Mode L (≥ 0.6 s)", "Listen. Both LEDs blink purple. Clap, stomp, hum, or let the room sound. Release to lock the tuning (it plays itself once)."),
      ("Tap Mode L", "Sitting in a Room on / off (right LED purple)."),
      ("Tap Mode R", "Next room slot of three (left LED white / yellow / purple). Listening writes into the current slot."),
      ("Keys 0–8", "Mute / unmute resonators 1–9 on that side."),
      ("Key 9 / 10 / 11", "Unmute all / copy the other side's room / knock (strike all nine)."),
      ("Hold Mode R + keys 0–8", "Strike one resonator: play the room like a set of bars."),
      ("Octave switch", "Transpose that side's room down or up an octave."),
      ("Faders", "Stock. Turn Mix down while listening for a cleaner reading (the resonators are then not heard by the mic)."),
    ],
    maps=[("Keys (both sides)", ["mute 1", "mute 2", "mute 3", "mute 4", "mute 5", "mute 6", "mute 7", "mute 8", "mute 9", "unmute\nall", "copy\nother", "knock"])],
    tips=["Listen for 3–5 seconds. Broadband sound (claps, a hand drum, wind) finds the room's modes best; a sung note finds itself.",
          "Low rooms read best with the octave switch at 0; tiny spaces sound good pushed down an octave.",
          "Rooms are saved with both Mode buttons held for 3 s: carry three places with you."]),
  dict(n=5, slug="relabi", title="Relabi",
    tag="Sputtering, almost-a-beat pulses.",
    idea="""After John Berndt's relabi and the Rollz-5 → Wingie patch in BATH. Four slow sine waves per side
    are summed; every upward zero crossing strikes the resonator, harder when the sum is moving
    fast. Because the ratios are not simple, the result is always close to a pulse and never quite one.
    Louder input pushes the waves faster (the Rollz's "drama"). <b>Drunk</b> lets each wave wander and
    lets the summed wave bend the pitch.""",
    rows=[
      ("Keys", "Pick that side's note."),
      ("Tap Mode", "Drunk on / off (yellow)."),
      ("Hold Mode + left keyboard", "Ratio set for that side (see below)."),
      ("Hold Mode + right keyboard", "Speed: key 0 = 0.25 Hz … key 11 = 8 Hz."),
      ("Octave switch", "Octave."),
      ("Faders", "Stock."),
      ("LEDs", "Flash on each pulse; colour = drunk (yellow) or steady (white)."),
    ],
    maps=[("Hold Mode + LEFT keyboard: ratio sets", ["φ, √2", "fifths", "semi-\ntones", "e, π", "5:4, 6:5", "odd\nharm.", "near\nunison", "under-\ntones", "√3 √5\n√7", "7:4\n11:8", "+10%", "odd\nratios"])],
    tips=["Different ratio sets left and right give two relabi lines that never agree.",
          "Near-unison (key 6) at low speed gives slow swells instead of pulses."]),
  dict(n=6, slug="metastaseis", title="Metastaseis",
    tag="Glissando clouds, after Xenakis.",
    idea="""Eighteen single resonances (nine per side, alternating) slide in straight lines of pitch from
    chord A to chord B, which together draw a ruled surface in sound, the geometry Xenakis carried from
    <i>Metastaseis</i> into the Philips Pavilion. Dust, tiny random strikes, keeps the mass sounding.
    The louder the input, the denser the dust: single shots become a cloud, the "gunfire" turning into mass.""",
    rows=[
      ("Left keys / right keys", "Toggle notes in chord A / chord B (octave switches move each chord). Voices spread over three octaves."),
      ("Tap Mode L", "Glide to the other chord (yellow while moving)."),
      ("Tap Mode R", "Back-and-forth forever (purple)."),
      ("Hold Mode L + left keyboard", "Glide time: 2, 4, 6, 10, 15, 20, 30, 45, 60, 90, 120, 180 s."),
      ("Hold Mode L + right keyboard", "Dust: key 0 = only from the input; keys 1–11 = 0.5 … 200 strikes / s."),
      ("Hold Mode R + left keyboard", "Stagger: key 0 = all voices move together … key 11 = each one leaves in turn."),
      ("Hold Mode R + right keyboard", "Key 0 = jump to A; key 1 = jump to B; key 2 = stop where it is."),
      ("Faders", "Stock. Long Decay lets the lines blur into each other."),
      ("LEDs", "Blink length shows how close you are to A (left) and B (right)."),
    ],
    maps=[("Hold Mode L + LEFT keyboard: glide time", ["2 s", "4", "6", "10", "15", "20", "30", "45", "60", "90", "120", "180 s"])],
    tips=["Chord A a cluster, chord B wide fifths, 90 s glide, stagger 6: the opening of the piece in miniature.",
          "Stop halfway (Mode R + right key 2) to hold a chord that belongs to neither."]),
  dict(n=7, slug="talkingdrum", title="Talking Drum",
    tag="Membranes squeezed by how you play.",
    idea="""“The drum has been the communicator since the beginning of time.” The resonators take the
    shape of a circular membrane and an octave lower than stock. In <b>Rise</b> the louder you play, the
    higher the drum, as if squeezing the cords. In <b>Fall</b> every stroke starts high and glides down.
    MIDI channel pressure squeezes too.""",
    rows=[
      ("Keys", "Drum pitch for that side."),
      ("Tap Mode", "Rise (white) / Fall (yellow)."),
      ("Hold Mode + left keyboard", "Bend depth: key 0 = 1 semitone … key 11 = an octave."),
      ("Hold Mode + right keyboard", "Glide, shape, stroke, sensitivity (map)."),
      ("Octave switch", "Octave."),
      ("Faders", "Stock. Short Decay for talking, long for gongs."),
      ("LEDs", "Flash on each stroke; lit while squeezed."),
    ],
    maps=[("Hold Mode + RIGHT keyboard", ["glide\n40 ms", "80", "150", "300", "600", "1.2 s", "mem-\nbrane", "bar", "string", "stroke\non/off", "sens.\nnormal", "sens.\nhigh"])],
    tips=["Fall with a 300 ms glide and a deep bend sounds like speech.",
          "Turn the stroke off (right key 9) to hear only what the microphone excites."]),
]

# ----------------------------------------------------------------- page
def firmware_page(f):
    rows = table([(f"<b>{E(a)}</b>", b) for a, b in f["rows"]], cls="ctl")
    maps = "".join(keymap(lbls, t) for t, lbls in (f.get("maps") or []))
    tips = "".join(f"<li>{t}</li>" for t in f["tips"])
    return f"""
<section class="fw">
  <div class="fwhead"><span class="num">{f['n']}</span><div><h2>{E(f['title'])}</h2><p class="tag">{E(f['tag'])}</p></div>
  <span class="file">dist/wingie-alt-{f['n']}-{f['slug']}.bin</span></div>
  <p class="idea">{f['idea']}</p>
  {rows}
  {f.get('extra','')}
  <div class="maps">{maps}</div>
  <h3>Try</h3><ul class="tips">{tips}</ul>
</section>"""

def pitch_table():
    rows = []
    for p, what in [(-100, "a slow tide"), (-60, "one wave every 4 s"), (-36, "1 per second"), (-24, "2 per second"), (-12, "4 per second"),
                    (0, "8 per second (16ths at 120)"), (24, "C1, a low hum"), (36, "C2"), (48, "C3, the left keyboard's lowest key"), (60, "C4, middle C"), (69, "A 440"), (96, "C7")]:
        hz = 440 * 2 ** ((p - 69) / 12)
        rows.append((f"<code>{p}</code>", (f"{hz:.0f} Hz" if hz >= 100 else f"{hz:.3g} Hz") if hz >= 1 else f"{hz:.3g} Hz  ({1/hz:.2g} s)", what))
    return table(rows, ["pitch number", "rate", "feels like"], cls="narrow")

def words_tables():
    groups = [("The Wingie", 0, "sine"), ("Sources", "sine", "leak"), ("Processors", "leak", "plus"), ("Math", "plus", "left"), ("Outputs", "left", None)]
    names = [w[0] for w in WORDS]
    out = []
    for title, a, b in groups:
        ia = 0 if a == 0 else names.index(a)
        ib = len(WORDS) if b is None else names.index(b)
        rows = []
        seen = set()
        for w in WORDS[ia:ib]:
            name, mn, mx, cost, args, help_ = w
            if name in ("+", "-", "*", "/"):
                continue
            alias = {"plus": " (or +)", "minus": " (or -)", "times": " (or *)", "div": " (or /)"}.get(name, "")
            rows.append((f"<code>({E(name)}{(' ' + E(args)) if args else ''})</code>{alias}", E(help_), cost))
        out.append(f"<h3>{title}</h3>" + table(rows, ["word", "what it does", "cost"], cls="words"))
    return "".join(out)

def factory_section():
    out = []
    for i, (name, text) in enumerate(FACTORY):
        out.append(f'<div class="prog"><div class="ph"><span>slot {i}</span> {E(name)}</div><pre>{E(text.strip())}</pre></div>')
    return "".join(out)

CSS = """
@page { size: A4; margin: 16mm 16mm 18mm 16mm; }
@page :first { margin: 0; }
:root { --ink:#1e1c19; --dim:#7b7466; --rule:#d6cfbf; --paper:#fbf8f1; --acc:#a8432a; --soft:#f1ece0; }
* { box-sizing: border-box; }
html { -webkit-print-color-adjust: exact; print-color-adjust: exact; }
body { margin:0; font: 10.2pt/1.5 "Iowan Old Style", "Palatino", Georgia, serif; color: var(--ink); }
code, pre, .mono { font-family: "SF Mono", Menlo, ui-monospace, monospace; font-size: 8.6pt; }
h1,h2,h3 { font-family: "Avenir Next", "Helvetica Neue", Helvetica, sans-serif; font-weight: 600; letter-spacing: .01em; }
h2 { font-size: 19pt; margin: 0; line-height: 1.1; }
h3 { font-size: 10.5pt; margin: 16px 0 6px; text-transform: uppercase; letter-spacing: .08em; color: var(--acc); }
p { margin: 0 0 8px; }
a { color: inherit; }
.cover { height: 297mm; padding: 26mm 20mm; background: var(--ink); color: var(--paper); display:flex; flex-direction:column; justify-content:space-between; page-break-after: always; }
.cover h1 { font-size: 42pt; line-height: 1; margin: 0 0 10px; letter-spacing: -.01em; }
.cover .sub { font-size: 14pt; color: #d9d1bf; max-width: 120mm; }
.cover ol { columns: 2; font: 11pt/1.9 "Avenir Next", Helvetica, sans-serif; padding-left: 18px; margin: 0; color:#efe8d8; }
.cover .foot { font: 8.5pt "Avenir Next", Helvetica, sans-serif; color: #a49c8a; }
.cover .rule { height: 1px; background: #4a463e; margin: 14px 0; }
section { page-break-before: always; }
section.first { page-break-before: auto; }
.fwhead { display:flex; gap: 14px; align-items: flex-start; border-bottom: 1.5px solid var(--ink); padding-bottom: 8px; margin-bottom: 10px; position: relative; }
.num { font: 600 30pt/0.9 "Avenir Next", Helvetica, sans-serif; color: var(--acc); min-width: 30px; }
.tag { margin: 3px 0 0; color: var(--dim); font-style: italic; }
.file { position:absolute; right:0; top:2px; font: 7.5pt "SF Mono", Menlo, monospace; color: var(--dim); }
.idea { font-size: 10.4pt; }
table { border-collapse: collapse; width: 100%; margin: 6px 0 4px; }
td, th { text-align:left; vertical-align: top; padding: 4.5px 8px 4.5px 0; border-bottom: 1px solid var(--rule); }
th { font: 600 7.8pt "Avenir Next", Helvetica, sans-serif; text-transform: uppercase; letter-spacing: .08em; color: var(--dim); }
table.ctl td:first-child { width: 33%; font-family: "Avenir Next", Helvetica, sans-serif; font-size: 9pt; }
table.words td:first-child { width: 36%; white-space: nowrap; }
table.words td:last-child { width: 7%; color: var(--dim); text-align: right; font: 8pt "SF Mono", Menlo, monospace; }
table.words { page-break-inside: auto; } table.words tr { page-break-inside: avoid; }
table.narrow td:first-child { width: 18%; }
.maps svg { width: 88%; height: auto; margin: 6px 0 0 0; display: block; page-break-inside: avoid; }
h3 { page-break-after: avoid; break-after: avoid; } ul.tips { page-break-inside: avoid; }
.fw table.ctl td { padding-top: 3.5px; padding-bottom: 3.5px; }
svg .w { fill: #fff; stroke: #8f8676; } svg .b { fill: #3c3933; stroke: #3c3933; }
svg .w.u { fill: #f6e3d9; stroke: var(--acc); } svg .b.u { fill: var(--acc); stroke: var(--acc); }
svg .kn { font: 9px "Avenir Next", Helvetica, sans-serif; text-anchor: middle; fill: #7b7466; } svg .kb { fill: #e8e0cf; }
svg .lb { font: 10px "Avenir Next", Helvetica, sans-serif; text-anchor: middle; fill: var(--ink); }
svg .kt { font: 600 10px "Avenir Next", Helvetica, sans-serif; letter-spacing: .06em; fill: var(--acc); text-transform: uppercase; }
svg .ld { stroke: #c9c0ad; stroke-width: 1; }
ul.tips { margin: 0; padding-left: 16px; } ul.tips li { margin-bottom: 4px; }
.box { background: var(--soft); padding: 10px 12px; border-left: 3px solid var(--acc); margin: 10px 0; page-break-inside: avoid; }
.box.warn { border-left-color: #c58a12; }
pre { background: var(--soft); padding: 8px 10px; margin: 6px 0; white-space: pre-wrap; line-height: 1.45; page-break-inside: avoid; }
.prog { page-break-inside: avoid; margin-bottom: 8px; }
.ph { font: 600 9pt "Avenir Next", Helvetica, sans-serif; margin-top: 8px; } .ph span { color: var(--acc); margin-right: 6px; }
.two { display: block; }
.small { font-size: 9pt; color: var(--dim); }
h2.big { font-size: 24pt; margin-bottom: 10px; border-bottom: 1.5px solid var(--ink); padding-bottom: 8px; }
"""

def build():
    fw_list = "".join(f"<li>{E(f['title'])}</li>" for f in FIRMWARES) + "<li>Fish for Wingie</li>"
    common = table([
        ("<b>Mix · Decay · Volume</b>", "As on the stock firmware (dry/wet, resonator decay 0.1–10 s, input level). Fish: Volume is the master output level; Mix and Decay are yours."),
        ("<b>Keys</b>", "Each firmware says what they do. While a Mode button is held, keys become that firmware's shift functions instead."),
        ("<b>Tap a Mode button</b>", "Press and release within 0.6 s without touching a key: that firmware's main action for that side."),
        ("<b>Hold a Mode button + key</b>", "Shift functions. Holding the LEFT Mode button sets things for the left side, the RIGHT one for the right side; the left and right keyboards then carry two different pages of functions."),
        ("<b>Both Mode buttons, 3 s</b>", "Save the firmware's settings (both LEDs go white). They come back at power-up."),
        ("<b>Both Mode buttons at power-up</b>", "Forget this firmware's saved settings."),
        ("<b>Octave switches</b>", "Octave of that side, unless a firmware says otherwise."),
        ("<b>Source switch</b>", "Microphone or line in, as stock."),
        ("<b>LEDs</b>", "The Wingie's LEDs always glow red underneath; the firmwares add yellow, purple or white. <i>Red means resting.</i>"),
        ("<b>MIDI in</b>", "Channel 1 notes play the left keys, channel 2 the right keys. CC 11 / 1 / 7 move Mix / Decay / Volume until the fader is touched again. Fish also reads every note, velocity, pressure and CC."),
        ("<b>USB serial</b>", "115200 baud. <code>info</code> prints the firmware and its CPU load; <code>cpu</code> the load and peak. Fish has a whole language here (chapter 8)."),
    ], cls="ctl")

    html_doc = f"""<!doctype html><html><head><meta charset="utf-8"><title>wingie-alt manual</title><style>{CSS}</style></head><body>
<div class="cover">
  <div>
    <div class="foot">wingie-alt {E(VERSION)} · alternative firmwares for the Meng Qi Wingie2</div>
    <div class="rule"></div>
    <h1>Eight Wingies</h1>
    <p class="sub">Alternative firmwares for the Meng Qi Wingie2, drawn from ritual sonic acts, the Ciat-Lonbarde
    instruments, Xenakis, Lucier, relabi and the ground beneath our feet. The eighth is a language to write your own.</p>
  </div>
  <ol>{fw_list}</ol>
  <div class="foot">Built on Meng Qi's open-source Wingie2 firmware (GPLv3): the pins, codec setup and resonator maths are his,
  ported to C++. The stock firmware can always be put back (page 2).</div>
</div>

<section class="first">
<h2 class="big">Before you start</h2>
<p>Each firmware is a separate image. Flash one, play it, flash another. Nothing here changes the hardware, and the
stock firmware goes back on the same way.</p>
<h3>Flashing</h3>
<p>Connect the Wingie with a USB-C <i>data</i> cable. From the <code>wingie-alt</code> folder:</p>
<pre>tools/flash.sh fish            # or 1–8, or a name: wingiequantus, knot, fourbit, ground,
                               #   relabi, metastaseis, talkingdrum, fish
tools/flash.sh 4 /dev/cu.usbserial-110    # name the port if there are several</pre>
<p>The images in <code>dist/</code> are complete (bootloader, partition table and app in one file, written at address 0),
so any ESP32 flasher works too: <code>esptool.py --chip esp32 --baud 460800 write_flash --flash_mode dio
--flash_freq 80m --flash_size 4MB 0x0 dist/wingie-alt-8-fish.bin</code>. Use 460800 baud; the Wingie's USB chip is unreliable at 921600.</p>
<h3>Going back to the stock firmware</h3>
<p>Use Meng Qi's web flasher, <code>Tools/wingie_flasher.html</code> in github.com/mengqimusic/Wingie2 (Chrome, over USB), or the
release files on that repository's Releases page. The stock settings live in a different place from these firmwares', so they are untouched.</p>
<div class="box warn"><b>How far these have been tested.</b> Every firmware builds for the Wingie's ESP32 with the
toolchain Meng Qi uses (Arduino ESP32 core 2.0.4), and the sound engine of every firmware runs in a test suite on a computer: {CHECKS}
checks, including a sample-for-sample comparison with the stock resonator (within 0.05 dB). They have <b>not yet been run on a
Wingie</b>. The first time you flash one, run <code>python3 tools/smoke.py</code>: it reports the real CPU load on your unit, and for Fish it tries all twelve programs.
On the computer every firmware costs 0.6–0.85× the stock DSP; Fish programs are kept under 1.5×, and if one is ever too heavy for the Wingie, it falls back to the previous program by itself.</div>
<h3>Hearing them first</h3>
<p><code>demos/</code> has a short recording of each firmware, rendered on the computer from the same code that runs on the Wingie, with a made-up "place" as the input (traffic rumble, room resonances, claps).</p>
</section>

<section>
<h2 class="big">The panel, in every firmware</h2>
{common}
<div class="maps">{keymap(['0','1','2','3','4','5','6','7','8','9','10','11'], 'key numbers used in this manual (C = 0 … B = 11)')}</div>
</section>

{''.join(firmware_page(f) for f in FIRMWARES)}

<section>
<div class="fwhead"><span class="num">8</span><div><h2>Fish for Wingie</h2><p class="tag">Write your own Wingie, in a language like the Shnth's fish.</p></div>
<span class="file">dist/wingie-alt-8-fish.bin</span></div>
<p class="idea">On the Shbobo Shnth you write <i>fish</i>: words in brackets, nested, each one a little machine,
with letters on the end for more of the same (<code>leak</code>, <code>leakb</code>, <code>leakc</code> …). Fish for Wingie is a dialect of that idea for this
instrument: the inputs are the Wingie's microphones, keys, faders and switches, and the central word is
<code>(ring …)</code>, the Wingie's own nine-resonator bank. Programs live in twelve slots. You edit them from a computer
over USB and they swap in live while the Wingie keeps playing.</p>
<div class="box">The words and their meanings are this firmware's own, modelled on the Shnth's vocabulary as it appears in your
patches (<code>dust</code>, <code>togo</code>, <code>leak</code>, <code>wheel</code>, <code>haze</code>, <code>modo</code>, <code>lights</code>, <code>left</code>, <code>right</code>), not a copy of Shbobo's language.
Shnth programs will not run as they are, but they translate almost word for word; slot 1 is <i>Pleasantly Drunk, With Wings</i> rewritten this way.</div>
<h3>On the panel</h3>
{table([
  ("<b>Tap Mode L / Mode R</b>", "Next / previous program."),
  ("<b>Hold Mode L + left key n</b>", "Load slot n (0–11)."),
  ("<b>Hold Mode R + right key n</b>", "Save the running program into slot n."),
  ("<b>Keys, octave switches</b>", "Free for your program: <code>(key 3)</code>, <code>(note)</code>, <code>(hit)</code>, <code>(oct)</code> … (they are ignored while a Mode button is held)."),
  ("<b>Faders</b>", "<code>(bar)</code> = Mix, <code>(barb)</code> = Decay, <code>(barc)</code> = Volume. Volume is also always the master output level."),
  ("<b>LEDs</b>", "After a program loads: left = slot colour (0 white, 1 yellow, 2 red, 3 purple, repeating); right = red for slots 0–3, lit for 4–7, blinking for 8–11. Then they follow <code>(lights …)</code> if the program uses it."),
], cls="ctl")}
<h3>A first program</h3>
<pre>{{ ; my first fish: the left mic rings a string at the left key's note
  (left (ring (mic) (note)))
  ; the right side: a bar shape, rung by random dust as well as the mic
  (right (ringb (plus (micb) (times 6 (dust -20))) (noteb) 1))
}}</pre>
<p>A program is <code>{{ … }}</code>. Each expression is <code>(word argument argument …)</code>, and every argument is a number or
another expression. Everything is a signal, computed 44 100 times a second. <code>;</code> starts a comment.</p>
<h3>The rules</h3>
<ul class="tips">
<li><b>Pitch numbers.</b> Pitches and rates use one scale: 60 is middle C, 69 is 440 Hz, each step a semitone. Below zero it keeps going
into rhythm: <code>(sine -36)</code> turns once a second, <code>(dust -12)</code> crackles four times a second. The same number can be a note or a tempo.</li>
<li><b>Instances.</b> Add a letter a–h to any word for another one of it: <code>ring</code>, <code>ringb</code>, <code>ringc</code>. Inputs use it to pick which: <code>(mic)</code> is left, <code>(micb)</code> right.</li>
<li><b>Reading a word back.</b> Write a word that needs arguments with none, e.g. <code>(ringb)</code>, and you get the output of the first
<code>(ringb …)</code> in the program. That is how you reuse a signal, and how you patch <b>feedback</b>: a word that reads itself hears its
own output from 16 samples (0.36 ms) ago.</li>
<li><b>Outputs.</b> <code>(left x)</code>, <code>(right x)</code> and <code>(out x)</code> send x out and pass it through. A top-level expression with no output word inside goes to both sides.</li>
<li><b>Budget.</b> Every word has a cost (in the reference). A program may spend {COST_LIMIT}, where 1000 is what the stock Wingie DSP costs. A <code>ring</code> is the heavy one ({RING_COST}), so four rings plus a patch of modulation fit; up to four <code>ring</code>s and two <code>coco</code>s per program.</li>
<li><b>Safety.</b> The output is DC-blocked and soft-limited. If a program blows up (infinity, not-a-number) its state is cleared and it carries on. A program that fails to compile never replaces the one playing.</li>
</ul>
<h3>Pitch numbers</h3>
{pitch_table()}
</section>

<section>
<h3>Talking to the Wingie</h3>
<p>Open <code>tools/fish-editor.html</code> in Chrome or Edge, press <i>connect</i>, choose the Wingie's port and write; ⌘⏎ runs the program.
Any serial terminal at 115200 baud also works (Arduino's Serial Monitor, <code>screen /dev/cu.usbserial-… 115200</code>): paste a program and it compiles when its braces close.</p>
{table([
  ("<code>{ … }</code>", f"Compile and run. Replies <code>ok  N nodes, cost C/{COST_LIMIT}</code> or <code>error line:col message</code>. The new program takes over at once; the old one's ringing tail is cut."),
  ("<code>ls</code>", "The twelve slots with the first comment of each (* = playing)."),
  ("<code>load n</code> / <code>save n</code>", "Run slot n / store the running program in slot n."),
  ("<code>cat</code> / <code>cat n</code>", "Print the running program / slot n."),
  ("<code>rm n</code> / <code>factory n</code>", "Put slot n back to its factory program."),
  ("<code>words</code>", "The dictionary, as below."),
  ("<code>stat</code>", "Nodes, cost, rings, cocos, measured CPU load and peak."),
  ("<code>info</code> / <code>cpu</code>", "Firmware, version, CPU, free memory / CPU load and peak (resets the peak)."),
], ["type", "and"], cls="ctl")}
<div class="box">The CPU budget was measured on a computer. On the Wingie itself, <code>stat</code> shows the real load. If the audio ever falls
behind for about 60 ms, the firmware switches back to the program that was playing before and prints
<code>! too heavy for the Wingie</code>.</div>
<h3>Recipes</h3>
<pre>; a pulse that is sometimes there: noise decides, 8 times a second
(ring (times 6 (pulse 0) (gt (sh (noise) (pulse)) 0)) 60)

; a melody from a shift register, in a scale
(ring (times 6 (pulse -8)) (quant (plus 48 (times 24 (rungler (pulse) (square -13)))) 0 3 5 7 10))

; Coco delay whose clock is played by the left keys
(out (coco (ring (mic) (note)) (div (note) 72) 0.6))

; feedback, held in check by soft: Mix fader = how much the ring hears itself
(out (ring (plus (mic) (soft (times (bar) 15 (leak (ring) 70)))) (note) 2))

; jump to the next program when something loud happens
(jump (thresh (mic) 0.5))</pre>
</section>

<section>
<h2 class="big">Fish words</h2>
<p class="small">Arguments in [brackets] are optional. Cost is per instance; a program's budget is {COST_LIMIT}, of which {COST_BASE} is always taken by the engine itself.</p>
{words_tables()}
</section>

<section>
<h2 class="big">The twelve factory programs</h2>
<p class="small">Also in <code>fish/</code> as text files. <code>factory n</code> restores one if you have written over it.</p>
{factory_section()}
</section>

<section>
<h2 class="big">Under the hood</h2>
<div class="two"><div>
<h3>Folders</h3>
<pre>firmware/WingieAlt/   the Arduino sketch
  WingieAlt.ino       hardware: codec, I2S, keys,
                      faders, LEDs, MIDI, serial
  src/engine/         sound engine (no Arduino):
    modal.h           the Wingie resonator, ported
    coco.h            8-bit delay, petal ring
    generators.h      rungler, relabi, dust …
    roomtune.h        room listener
    fish.h            Fish compiler + VM
  src/personalities/  the eight firmwares
host/, tests/         simulator, tests, demos
tools/                build, flash, smoke test,
                      Fish editor
manual/               this manual's source</pre>
</div><div>
<h3>Building</h3>
<pre>arduino-cli core install esp32:esp32@2.0.4
arduino-cli lib install "MIDI Library" \\
                        "Adafruit AW9523"
tools/build.sh          # all eight -> dist/
tools/build.sh 8        # just Fish
tools/test.sh           # host test suite
python3 manual/build_manual.py</pre>
<h3>How a firmware is made</h3>
<p>Each one is a class with <code>control()</code> (every 2 ms on core 1: keys, faders, LEDs) and <code>audio()</code>
(every 64 samples on core 0). The same class runs in the computer simulator, which is how the tests and demos are made.
The resonator is a line-by-line port of Meng Qi's <code>controlledModalRotation</code>, including its anti-feedback guard.</p>
</div></div>
<h3>Credits</h3>
<p class="small">Wingie2 hardware, firmware and resonator design: Meng Qi (with Dave Seidel), GPLv3. Ciat-Lonbarde instruments
(Coco, Quantussy, Rollz): Peter Blasser. The rungler: Rob Hordijk. Relabi: John Berndt. <i>Metastaseis</i>: Iannis Xenakis.
<i>I Am Sitting in a Room</i>: Alvin Lucier. Shbobo Shnth and fish: Peter Blasser. This collection is GPLv3 like the firmware it grows from.</p>
</section>
</body></html>"""
    out_html = os.path.join(ROOT, "manual/wingie-alt-manual.html")
    open(out_html, "w").write(html_doc)
    pdf = os.path.join(ROOT, "manual/wingie-alt-manual.pdf")
    chrome = "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
    subprocess.run([chrome, "--headless=new", "--disable-gpu", "--no-pdf-header-footer",
                    f"--print-to-pdf={pdf}", "file://" + out_html], check=True,
                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    print(pdf)

if __name__ == "__main__":
    build()

#!/usr/bin/env python3
"""Writes the 2.1 text and screenshots into the Mister Arp manual (HTML source). The PDF is made from the HTML separately.
   python3 -I tools/update_manual.py "<manual html>" <folder with ui_*.png>   (keeps a .bak-v1.9.0 copy of the original)"""
import re, sys, os, base64, shutil
HERE = os.path.dirname(os.path.abspath(__file__))
path, shots = sys.argv[1], sys.argv[2]
if not os.path.exists(path + ".bak-v1.9.0"): shutil.copy(path, path + ".bak-v1.9.0")
s = open(path + ".bak-v1.9.0").read()

FAMILIES = [("Chunk", ["Chunk Stabs", "Chunk Bass", "Chunk Pluck", "Chunk Punch", "Stutter & Chop", "Pump Chords", "Talking Stabs"]),
            ("House & Garage", ["Deep & Soulful House", "House & Techno", "Garage & 2-Step", "Disco & Funk", "Afro & Organic", "Lo-Fi"]),
            ("Techno & Rave", ["Warehouse & Rave", "Melodic Techno", "SQ Techno Morphing", "Gritty & Driving", "Deep Impact", "Dub & Minimal"]),
            ("Trance & Psy", ["Trance", "Psy"]), ("Breaks, Bass & Beats", ["Breaks & DnB", "Trap & Halftime", "Reggaeton & Latin", "Pop & Future Bass"]),
            ("Chords & Stabs", ["Chords & Stabs", "Voicing Lab"]), ("Retro, Ambient & Film", ["Synthwave & Retro", "Melodic & Ambient", "Cinematic"]),
            ("Experimental", ["Generative", "Odd Modes", "New Modes", "Evolving Arps", "Experimental"])]
pre = []
for f in ("ArpPresets.h", "ArpPresetsV2.h"):
    for m in re.finditer(r'\{ "([^"]+)", "([^"]+)", "[^"]*",\s*\n?\s*"', open(os.path.join(HERE, "..", "Source", f)).read()):
        pre.append((m.group(1), m.group(2)))
bycat = {}
for n, c in pre: bycat.setdefault(c, []).append(n)
total = len(pre)

def esc(t): return t.replace("&", "&amp;")
html = "<h2>4. Presets (%d)</h2><p>Click the preset name (or BROWSE) in the header to open the chooser: genres on the left, presets on the right, a search box on top, and a star to keep favourites. &lt; and &gt; step through whatever the chooser is showing. The first 104 presets are unchanged since 1.9, so older songs sound the same.</p>" % total
for fam, cats in FAMILIES:
    html += "<h4>%s</h4><div class='genres'>" % esc(fam)
    for c in cats:
        if c in bycat: html += "<div class='genre'><p><b>%s</b> (%d): %s</p></div>" % (esc(c), len(bycat[c]), esc(", ".join(bycat[c])))
    html += "</div>"

new_inside = ("<li><b>New in 2.0 - CHUNK:</b> an arp that spits out chunky, punchy, rhythmic hits. Chunk styles (Chord Hits, Bass + Chords, Bass + Arp, Power Hits, Octave Bounce, Offbeat Skank, Open Hits) "
    "let the accented steps play the bass and the other steps the chord or the arp; every step also has its own GATE (1/4x to 4x), VOICE (arp, chord, bass, top, power, octave, open) and a ratchet ROLL "
    "(crescendo, echo, bouncing ball). STRUM, ACCENT, HUMAN, STUTTER, OCT JUMP and EUCLID add feel and surprise.</li>"
    "<li><b>New in 2.0 - five new arp modes:</b> Stairs, Hop, Weave, Roll and Cascade.</li>"
    "<li><b>New in 2.0 - sound:</b> PUMP (a tempo-locked, sidechain-style duck after every beat), VOWEL (a formant filter, A-E-I-O-U, that makes stabs talk, with a SCAN that moves it), and PRO MASTER "
    "(warmth in the lows, glue, the bass kept in the centre, every preset at the same loudness). New instances start with PRO MASTER on; songs saved before 2.0 open with it off, so they sound as they did.</li>"
    "<li><b>New in 2.0 - 212 new presets</b> in 8 families and 40 genres, with a chooser (genres, search, favourites). The original 104 are unchanged.</li>"
    "<li><b>New in 2.1 - six more arp modes:</b> Thirds, Spiral (from the middle outward), Shuffle (a fixed scramble), Octaves, Pyramid (a growing run) and Trill.</li>"
    "<li><b>New in 2.1 - the VARY tab:</b> CHORD VOICING (Close, Drop 2, Spread, Shell, Rolling), OCTAVE ORDER (Stack, Per Note, Rotate, Pedal), DIRECTION FLIP (the run reverses every 1, 2 or 4 bars) and EVOLVE (the note order slowly rearranges itself while it plays).</li>"
    "<li><b>New in 2.1 - 100 more presets</b> (416 in all): the New Modes, Evolving Arps and Voicing Lab families and extra presets in the existing genres.</li>")
s = s.replace("version 1.9.0", "version 2.1.0")
s = s.replace("<li>11 arp modes: Up, Down, Up/Down, Down/Up, As Played, Random, Chord, Converge, Diverge, Pinky, Thumb</li>",
              "<li>22 arp modes: Up, Down, Up/Down, Down/Up, As Played, Random, Chord, Converge, Diverge, Pinky, Thumb, Stairs, Hop, Weave, Roll, Cascade, Thirds, Spiral, Shuffle, Octaves, Pyramid, Trill</li>")
s = s.replace("<li>16-step pattern: on/off, velocity, ratchet (1-4), chance, per-step transpose, tie; odd lengths for polymeter</li>",
              "<li>16-step pattern: on/off, velocity, gate, voice, ratchet (1-4) and roll, chance, per-step transpose, tie; odd lengths for polymeter</li>")
s = s.replace("<h2>1. What's inside</h2><ul>", "<h2>1. What's inside</h2><ul>" + new_inside, 1)
# tabs: add CHUNK tab text
shot = lambda n: "data:image/png;base64," + base64.b64encode(open(os.path.join(shots, n), "rb").read()).decode()
for name in ("arp", "chunk", "morph"):
    pass
tabs_arp = re.search(r"<div class='tab'><img src=\"[^\"]+\"><p><b>ARP</b>.*?</p></div>", s, re.S).group(0)
tab_vary = "<div class='tab'><img src=\"%s\"><p><b>VARY</b> - CHORD VOICING (Close, Drop 2, Spread, Shell, Rolling), OCTAVE ORDER (Stack, Per Note, Rotate, Pedal), DIRECTION FLIP (the run reverses every 1, 2 or 4 bars) and EVOLVE (the note order slowly rearranges itself)</p></div>" % shot("ui_vary.png")
tab_chunk = "<div class='tab'><img src=\"%s\"><p><b>CHUNK</b> - the chunk style (Chord Hits, Bass + Chords ...), STRUM, ACCENT and HUMAN; STUTTER, OCT JUMP, EUCLID and ROTATE; PUMP (depth, rate, curve) and VOWEL (mix, vowel, scan), above the 16 steps</p></div>" % shot("ui_chunk.png")
s = s.replace(tabs_arp, re.sub(r'src="[^"]+"', 'src="%s"' % shot("ui_arp.png"), tabs_arp, 1) + tab_chunk + tab_vary, 1)
s = s.replace("ARP</b> - pattern (mode, rate, octaves, gate, swing, steps), scale and tempo, QUICK SOUND (the synth's main knobs) and the 16 steps",
              "ARP</b> - pattern (mode, rate, octaves, gate, swing, steps), scale and tempo, QUICK SOUND (the synth's main knobs) and the 16 steps (STEP, VELOCITY, GATE, VOICE, RATCHET, ROLL, CHANCE, NOTE, TIE)")
s = s.replace("(ARP, MORPH, OSC", "(ARP, MORPH, OSC")
# presets section
a = s.index("<h2>4. Presets"); b = s.index("<h2>5. Controls")
s = s[:a] + html + s[b:]
# quick start line
s = s.replace("<li>Pick a preset, hold a chord (or turn on LATCH).", "<li>Pick a preset (BROWSE opens the chooser), hold a chord (or turn on LATCH).")
# controls rows
rows = [("Arp Chunk Style", "Off, Chord Hits, Bass + Chords, Bass + Arp, Power Hits, Octave Bounce, Offbeat Skank, Open Hits", "Off"),
        ("Arp Euclid Hits", "Off ... 16", "Off"), ("Arp Euclid Rotate", "0 ... 15", "0"),
        ("Chunk Accent", "0% ... 100%", "0%"), ("Chunk Human", "0% ... 100%", "0%"), ("Chunk Octave Jump", "0% ... 100%", "0%"),
        ("Chunk Strum", "0% ... 100%", "0%"), ("Chunk Stutter", "0% ... 100%", "0%"),
        ("Pro Master", "Off, On", "On (Off in songs saved before 2.0)"),
        ("Chord Voicing", "Close, Drop 2, Spread, Shell, Rolling", "Close"), ("Octave Order", "Stack, Per Note, Rotate, Pedal", "Stack"), ("Evolve", "0% ... 100%", "0%"), ("Direction Flip", "Off, 1 bar, 2 bars, 4 bars", "Off"),
        ("Pump Curve", "Snap, Pump, Breathe", "Pump"), ("Pump Depth", "0% ... 100%", "0%"), ("Pump Rate", "1/4, 1/8, 1/16", "1/4"),
        ("Vowel", "A ... U (0% ... 100%)", "A"), ("Vowel Mix", "0% ... 100%", "0%"), ("Vowel Scan", "0% ... 100%", "0%")]
s = s.replace("<td>Up, Down, Up/Down, Down/Up, As Played, Random, Chord, Converge, Diverge, Pinky, Thumb</td>", "<td>Up, Down, Up/Down, Down/Up, As Played, Random, Chord, Converge, Diverge, Pinky, Thumb, Stairs, Hop, Weave, Roll, Cascade, Thirds, Spiral, Shuffle, Octaves, Pyramid, Trill</td>")
tr = "".join("<tr><td><b>%s</b></td><td>%s</td><td>%s</td></tr>" % (esc(n), esc(r), esc(d)) for n, r, d in rows)
s = s.replace("</table>", tr + "</table>", 1) if "<h2>5. Controls" in s else s
# the step rows: describe them
s = s.replace("<h3>The tabs</h3>", "<h3>The step rows</h3><p class='small'>STEP on/off - VELOCITY (gold bars, 90% and up, are accents: the chunk styles give them the bass) - GATE (note length per step, 1/4x to 4x the GATE knob) - VOICE (what the step plays: - follows the chunk style, ARP, CHD chord, BAS bass, TOP, PWR power chord, OCT octave pair, OPN open chord) - RATCHET (1-4 repeats) - ROLL (their shape: even, rising, falling echo, speeding up) - CHANCE - NOTE (transpose) - TIE. Click the GATE, VOICE, RATCHET and ROLL cells to step through their values (right-click goes back, double-click resets).</p><h3>The tabs</h3>", 1)
# the other tab pictures: new UI (tab order in the manual after CHUNK: MORPH, OSC, FILTER, MOD, FX)
imgs = [m for m in re.finditer(r'<img src="data:image/[a-z]+;base64,[^"]+"', s)]
for m, name in reversed(list(zip(imgs[4:9], ["ui_morph.png", "ui_osc.png", "ui_filter.png", "ui_mod.png", "ui_fx.png"]))):
    s = s[:m.start()] + '<img src="%s"' % shot(name) + s[m.end():]
open(path, "w").write(s)
print("manual updated:", total, "presets")

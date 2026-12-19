# Writing Mister Arp 2.0 presets (for the preset authors)

Mister Arp = an arpeggiator + a full synth, one plug-in. The player holds a CHORD (usually 3-4 notes, like C minor 7), the arp plays
it as a 16-step pattern. Read these first: `Source/Arp.h` (the engine, top comments + Settings), `Source/SynthParams.h`
(every synth parameter id, range, default and choices), `Source/ArpPresets.h` (101 existing presets: house style of the text), `tools/mapreset.py`
(the P(...) helper and the step grammar), `tools/CATEGORIES.md`, and `tools/param_dump.txt` (the exact ids / choices / ranges).
Unlisted parameters return to their defaults, so every preset is complete. Choice values: spaces become underscores (`arp_mode=As_Played`,
`arp_chunk=Bass_+_Chords`, `drive_type=Tube`).

## What 2.0 adds (all neutral at default - set them only where a preset needs them)
- arp_mode now also: Stairs (1 2 1, 2 3 2, 3 4 3), Hop (every other note, then the ones between), Weave (low half / high half in turns, best with 2+ octaves),
  Roll (overlapping runs of three, climbing), Cascade (runs of three falling, each starting higher). Need >= 3 held notes or 2+ octaves.
- arp_chunk (CHUNK style - how each step is voiced when its own role is automatic):
    Off | Chord Hits (every step is the whole chord) | Bass + Chords (ACCENT steps X = the lowest note an octave down, other steps = the chord)
    | Bass + Arp (accent steps = bass, other steps = the arp note) | Power Hits (root + fifth + octave of the lowest note) |
    Octave Bounce (the arp note, every other step an octave down) | Offbeat Skank (odd steps = chord, even steps = bass) | Open Hits (chord with the 2nd-from-top note dropped an octave)
  A step counts as an accent when its velocity >= 90% (token X). A single step can override with RN (see mapreset.py).
- arp_strum 0..1 spreads a chord low-to-high over up to half a step (a guitar-like strum on chord hits; 0.15-0.4 is musical).
- arp_accent 0..1 widens the loud/soft difference (more bite on accents). arp_human 0..1 = a little laid-back timing + velocity wobble (0.2-0.5 for organic).
- arp_stutter 0..1 = the chance that a step turns into a 2-4 note decrescendo stutter. arp_jump 0..1 = chance a note jumps an octave. Both random.
- arp_euclid 1..16 hits spread evenly over the pattern length, arp_rotate 0..15 turns it (it thins out the step pattern: hits that fall on rest steps still rest).
- Step gate multiplier g0..g7 (g1 = very short tick, g5 = 2x long), step role R1..R7, ratchet shape s1..s3: see mapreset.py.
- pump_depth 0..1 + pump_rate (1/4 | 1/8 | 1/16) + pump_curve (Snap | Pump | Breathe): a tempo-locked dip after every beat, like sidechain compression. Great for chords/pads.
- vowel_mix 0..1 (formant filter), vowel_pos 0..1 (0 = A, .25 = E, .5 = I, .75 = O, 1 = U), vowel_scan 0..1 (the vowel travels over 2 bars).
- morph_* parameters (existing): the sound drifts over 1-16 bars (morph_bars=4_bars morph_curve=Sweep morph_cut=0.5 ...). Use in a few.
The "pro_master" and "volume" parameters are NOT set by presets (volume is set by the level tool).

## What makes a preset good (the old ones are dull: nearly all are an Up/Down line of 16ths, one saw + low-pass + delay + reverb)
- A clear musical idea and a distinct RHYTHM per preset - write the 16 steps by hand like a drummer (accents, rests, ghost notes, short vs long gates via gN,
  ratchets with shapes). Vary arp_rate (1/8, 1/8T, 1/16, 1/16T, 1/16D, 1/32), arp_gate (0.15 = a short tick .. 1.5 = legato), arp_swing, arp_steps (odd lengths 5, 7, 9, 12, 13, 15 for polymeter).
- A distinct SOUND for the genre: oscillator mix (osc1/osc2 wave, oct/semi/fine, unison, detune, sub_level, noise), filter (cutoff, reso, flt_env, flt_d, flt_s, flt_type LP_24|LP_12|Band|High, flt_vel),
  envelopes (chunk = amp_d 0.06-0.3, amp_s 0-0.2, amp_r 0.04-0.15; pads = long), drive_type (Soft Hard Fold Crush Tube Rectify Fuzz) + drive, low_keep 0.5-0.9 with distortion so the bass stays clean,
  punch 0.3-0.7 (hit transient), glue 0.2-0.5, pitch_env (e.g. 7 or 12 = a kick-like pitch thump on every hit) with pitch_decay 0.02-0.08, vel_sens + flt_vel so accents open the filter (dynamics!), tone, eq_low/eq_high,
  chorus, delay (delay_time 1/8D 1/8 1/16D 1/4D ...), reverb, width. Use mono voice_mode=Mono/Legato for bass lines (glide=0.03-0.08 for slides).
- Set arp_oct, arp_scale/arp_key where the genre calls for a scale (Minor, Dorian, Phrygian, Harmonic_Minor, Minor_Pentatonic, Blues, Mixolydian, Lydian ...).
- Names are inventive and specific (not "Cool Arp 3"); tips say what to play ("Hold a minor 7th chord") and what is special. Use varied vocabulary; do not repeat a name or a tip.
- Do not make 12 near-copies: each preset in a category must differ in rhythm, sound AND arp setting. Mix modes and chunk styles; use all the new features somewhere sensible.
- Levels are handled later by a tool - do not set volume. Do not use more than ~0.6 reverb or ~0.5 delay (they wash out chunk).
- Chunk presets (Chunk *, Stutter & Chop, Pump Chords) should be TIGHT: short gates (0.15-0.5), strong accents, a real groove, low_keep with drive, punch.

Validate: `python3 -I tools/lint_presets.py tools/presets_<yours>.py` from /Volumes/Rocket_XTRM/Projects/MisterArp until it prints 0 problems.
You cannot listen; reason from the parameters. Do NOT build, do not touch Source/, do not run git. Write only your own tools/presets_*.py file.


## 2.1 additions (new in this round - all neutral at their defaults)
- arp_mode now also: Thirds (each note, then the note two above it, wrapping: 1 3, 2 4, 3 1 ...), Spiral (from the middle note outward, up and down in turns),
  Shuffle (a FIXED scramble of the notes, the same odd order every bar - unlike Random), Octaves (every note followed by its octave), Pyramid (1, 1 2, 1 2 3 ... a growing run),
  Trill (two neighbouring notes alternating, climbing: 1 2 1 2, 2 3 2 3 ...). Best with 3-4 held notes; 2 octaves makes Spiral / Pyramid / Shuffle much longer and richer.
- arp_voicing (how a CHORD HIT is spread; only affects steps that play the whole chord: arp_mode=Chord or a chunk style / step voice that plays chords):
  Close (as held) | Drop_2 (2nd note from the top an octave down: warm, jazzy) | Spread (every other note up an octave: wide, pad-like) | Shell (root + third + top only: open, modern) |
  Rolling (a different inversion on every hit: the chord climbs and turns over).
- arp_octmode (only matters when arp_oct is 2-4): Stack (one octave after the other, the old way) | Per_Note (each note through all its octaves before the next) |
  Rotate (the octave shifts from note to note, so the line jumps around) | Pedal (the lowest note between every other note: a pedal-tone arp, great with arp_oct=2).
- arp_mutate 0..1 ("EVOLVE"): the note ORDER slowly rearranges itself while it plays (0.1-0.3 = a gentle drift, 0.6+ = it wanders far). Great for generative / ambient / psy. Not used with Random.
- arp_flip (Off | 1_bar | 2_bars | 4_bars): the run reverses direction every 1/2/4 bars (climbs for a while, then falls). Great in trance, ambient, cinematic.
Use them together with the 2.0 features (chunk styles, euclid, stutter, jump, pump, vowel, morph). Each preset should still have its own rhythm, sound and character.

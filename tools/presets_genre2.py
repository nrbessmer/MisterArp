import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P

def T(s):
    return s.split()

# ======================================================================= WAREHOUSE & RAVE (10)
WR = "Warehouse & Rave"

P("Hoover Vacuum Stabs", WR,
  "Hold a minor chord: the classic 90s hoover scoop, long-short rave stabs with the pitch dive on every hit.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.75 osc2_wave=Saw osc2_oct=-1 osc2_fine=-14 osc2_level=0.6 pitch_env=12 pitch_decay=0.09 "
  "cutoff=2800 reso=0.25 flt_env=0.3 flt_d=0.25 flt_s=0.3 amp_d=0.3 amp_s=0.5 amp_r=0.1 drive_type=Soft drive=0.4 low_keep=0.6 chorus=0.3 reverb=0.2 width=1.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.8",
  T("Xg4 . . xg2 Xg0 . xg2 . Xg4 . . xg2 Xg0 . xg1 xg1"))

P("Dark Warehouse Pulse", WR,
  "Bass on the accents, chord stabs in between, all ducking to an invisible kick. Hold a minor 7th.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.22 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 sub_level=0.3 flt_type=LP_24 cutoff=900 reso=0.35 "
  "flt_env=0.45 flt_d=0.12 flt_s=0 amp_d=0.14 amp_s=0 amp_r=0.06 drive_type=Hard drive=0.4 low_keep=0.7 punch=0.6 glue=0.3 reverb=0.18",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  "X.xx.x.xX.x.xx.x",
  "arp_chunk=Bass_+_Chords pump_depth=0.5 pump_rate=1/4 pump_curve=Pump")

P("303 Basement Slide", WR,
  "Single-note acid in the dark: tied slides, octave jumps, accents open the filter. Hold one or two notes.",
  "voice_mode=Legato glide=0.05 osc1_wave=Saw cutoff=350 reso=0.85 flt_env=0.75 flt_d=0.2 flt_s=0 flt_key=0.3 flt_vel=0.7 vel_sens=0.5 "
  "drive_type=Tube drive=0.5 low_keep=0.5 delay=0.15 delay_time=1/16D delay_fb=0.4",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_gate=0.65 arp_scale=Phrygian arp_key=A",
  T("X o x+12 o X _ o x-12 X o x+12 x X . xg2+12 o"))

P("Hard 303 Stomper", WR,
  "Fuzzed acid for hard floors: bass on every accent, the arp snarling between. Hold a minor triad.",
  "voice_mode=Mono glide=0.02 osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=500 reso=0.7 flt_env=0.7 flt_d=0.14 flt_s=0 flt_vel=0.6 vel_sens=0.5 "
  "drive_type=Fuzz drive=0.55 low_keep=0.6 punch=0.5 glue=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45",
  "X.xoX.xxXo.xXxox",
  "arp_chunk=Bass_+_Arp arp_accent=0.6")

P("Piano Rave Chops", WR,
  "Strummed FM piano chords on a broken-up 90s rave rhythm. Hold a major or minor 7th.",
  "osc1_wave=FM osc1_shape=0.35 fm_ratio=1:1 osc2_wave=Square osc2_oct=1 osc2_level=0.25 cutoff=4500 flt_env=0.25 flt_d=0.2 flt_s=0.1 "
  "amp_d=0.35 amp_s=0.1 amp_r=0.12 vel_sens=0.6 chorus=0.25 reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.12",
  "X..x..X.x.x.X..x",
  "arp_chunk=Chord_Hits arp_strum=0.22 arp_human=0.2")

P("Hardcore Donk Bounce", WR,
  "Octave-bouncing donk: a hard pitch thump on every hit of a folded square. Hold one note or a fifth.",
  "voice_mode=Mono osc1_wave=Square osc2_wave=Fold osc2_shape=0.5 osc2_level=0.4 sub_level=0.4 pitch_env=24 pitch_decay=0.03 cutoff=2200 reso=0.2 "
  "flt_env=0.3 flt_d=0.1 amp_d=0.12 amp_s=0 amp_r=0.05 drive_type=Hard drive=0.5 low_keep=0.7 punch=0.6",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.35",
  "XxxxXxxxXxxxXxKx",
  "arp_chunk=Octave_Bounce")

P("Tunnel Rumble Roller", WR,
  "A descending, low rolling line breathing under a huge tunnel reverb. Hold a minor 7th, play low.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.5 cutoff=380 reso=0.5 flt_env=0.3 flt_d=0.12 flt_s=0.1 "
  "lfo_shape=Saw lfo_sync=1/8 lfo_cutoff=0.35 amp_d=0.2 amp_s=0.3 drive_type=Tube drive=0.4 low_keep=0.8 reverb=0.35 reverb_size=0.9 delay=0.25 delay_time=1/8D",
  "arp_mode=Down arp_rate=1/16 arp_oct=2 arp_gate=0.8",
  "XxxoxxoxXxxoxxox",
  "pump_depth=0.35 pump_rate=1/8 pump_curve=Breathe")

P("Strobe Gate Power", WR,
  "Root-fifth-octave power hits chopped into ticks and ghost flickers, like a strobe through a gate.",
  "osc1_wave=Pulse osc1_shape=0.3 osc1_unison=3 osc1_detune=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 noise=0.12 cutoff=2400 reso=0.3 "
  "flt_env=0.4 flt_d=0.1 amp_d=0.12 amp_s=0 amp_r=0.05 drive_type=Rectify drive=0.35 low_keep=0.7 punch=0.5",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.25",
  T("Xg0 . xg1 xg1 . Xg0 . xg1 Xg0 . xg1 . xg2 xg1 xg1 ."),
  "arp_chunk=Power_Hits pump_depth=0.4 pump_rate=1/16 pump_curve=Snap")

P("Offbeat Basement Skank", WR,
  "Chord and bass alternate like a dub-techno skank in a concrete room. Hold a minor 7th.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 sub_level=0.35 cutoff=1300 reso=0.3 flt_env=0.35 flt_d=0.15 flt_s=0.1 "
  "amp_d=0.2 amp_s=0.1 amp_r=0.08 drive_type=Hard drive=0.35 low_keep=0.7 punch=0.4 reverb=0.25 delay=0.2 delay_time=1/8D",
  "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.5",
  "XxXxXx.xXxXx.xXK",
  "arp_chunk=Offbeat_Skank pump_depth=0.45 pump_rate=1/8 pump_curve=Pump")

P("Squelch Elevator", WR,
  "Resonant band-pass square riding three octaves up and down; the filter and resonance climb every 4 bars.",
  "voice_mode=Mono osc1_wave=Square osc1_shape=0.4 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 flt_type=Band cutoff=700 reso=0.7 flt_env=0.4 flt_d=0.12 flt_s=0.1 "
  "amp_d=0.18 amp_s=0.2 drive_type=Soft drive=0.4 delay=0.2 delay_time=1/16D reverb=0.15",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.5",
  "XooxXooxXoxoXoox",
  "morph_bars=4_bars morph_curve=Ramp morph_cut=0.5 morph_reso=0.2")

# ======================================================================= GENERATIVE (12)
GN = "Generative"

P("Euclid Garden", GN,
  "Five hits spread evenly over the bar in D minor pentatonic; turn Rotate and the figure walks the grid.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=3:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=5000 flt_env=0.2 flt_d=0.2 amp_d=0.35 amp_s=0 amp_r=0.3 "
  "delay=0.35 delay_time=1/8D delay_fb=0.5 reverb=0.35 width=1.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor_Pentatonic arp_key=D arp_euclid=5 arp_rotate=0",
  "XxxxxxxxXxxxxxox")

P("Seven Against Four", GN,
  "A 7-step figure over a 4/4 bar: it realigns only every seven bars, so the marimba never repeats.",
  "osc1_wave=Sine osc2_wave=Triangle osc2_oct=1 osc2_level=0.45 cutoff=6500 flt_env=0 amp_d=0.28 amp_s=0 amp_r=0.25 drive_type=Tube drive=0.2 reverb=0.3 delay=0.25 delay_time=1/8",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_steps=7 arp_scale=Dorian arp_key=E",
  T("Xg0 x o xg2 x o xg1"))

P("Nine Lives", GN,
  "Nine triplet steps with chancy ghost notes: it purrs, hesitates and lands differently each time.",
  "osc1_wave=FM osc1_shape=0.25 fm_ratio=1:1 osc2_wave=Sine osc2_level=0.4 cutoff=3800 flt_env=0.15 amp_d=0.5 amp_s=0.15 amp_r=0.4 chorus=0.35 reverb=0.4 delay=0.25 delay_time=1/8D",
  "arp_mode=Down/Up arp_rate=1/8T arp_oct=2 arp_gate=0.7 arp_steps=9 arp_scale=Minor arp_key=F",
  T("X xp70 o xp50 x xp80 o xp40 xp90"))

P("Eleven Moons", GN,
  "Eleven steps with random octave leaps; the converging line lifts off into a different orbit each pass.",
  "osc1_wave=Triangle osc2_wave=Saw osc2_oct=1 osc2_level=0.15 cutoff=3200 flt_env=0.3 flt_d=0.3 flt_s=0 amp_d=0.6 amp_s=0 amp_r=0.5 reverb=0.5 reverb_size=0.9 delay=0.3 delay_time=1/4D delay_fb=0.5",
  "arp_mode=Converge arp_rate=1/16D arp_oct=2 arp_gate=0.7 arp_steps=11 arp_jump=0.3 arp_scale=Lydian arp_key=A",
  T("X x o x x . x o x x o"))

P("Thirteen Doors", GN,
  "Thirteen steps with a loose human feel while the filter and shape wander over 16 bars. Walk away and listen.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.25 osc2_wave=Pulse osc2_shape=0.35 osc2_level=0.4 cutoff=1100 reso=0.35 flt_env=0.4 flt_d=0.25 flt_s=0 "
  "amp_d=0.3 amp_s=0 amp_r=0.25 chorus=0.3 delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.35",
  "arp_mode=Diverge arp_rate=1/16 arp_oct=3 arp_gate=0.55 arp_steps=13 arp_human=0.35 arp_scale=Phrygian arp_key=C",
  T("X x o x x o x X o x x o x"),
  "morph_bars=16_bars morph_curve=Sweep morph_cut=0.45 morph_shape=0.3 morph_fx=0.3")

P("Stutter Storm", GN,
  "Random notes that machine-gun into 2-4 note decrescendo bursts, a different glitch-storm every bar.",
  "osc1_wave=FM osc1_shape=0.5 fm_ratio=5:1 osc2_wave=Square osc2_oct=-1 osc2_level=0.25 cutoff=3500 reso=0.3 flt_env=0.5 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.08 "
  "drive_type=Crush drive=0.15 delay=0.25 delay_time=1/16D delay_fb=0.4 reverb=0.2",
  "arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_stutter=0.4 arp_scale=Harmonic_Minor arp_key=B",
  "XxxoXxoxXxxoXxox")

P("Octave Leapfrog", GN,
  "A mono lead whose notes randomly hop an octave: hold a triad and it plays an unpredictable melody.",
  "voice_mode=Legato glide=0.04 osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=1800 reso=0.3 flt_env=0.4 flt_d=0.2 flt_s=0.1 "
  "amp_d=0.3 amp_s=0.3 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_jump=0.45 arp_scale=Mixolydian arp_key=G",
  "XxxoxXxxoxxXxoxx")

P("Clockwork Heartbeat", GN,
  "Warm, slightly late and unevenly accented: the humanizer turns a rigid 8th into a living pulse.",
  "osc1_wave=Triangle osc2_wave=FM osc2_shape=0.2 osc2_level=0.35 fm_ratio=2:1 cutoff=3000 flt_env=0.25 flt_d=0.3 flt_s=0.1 amp_d=0.6 amp_s=0.1 amp_r=0.4 vel_sens=0.7 flt_vel=0.4 "
  "chorus=0.3 reverb=0.4 drift=0.3",
  "arp_mode=Up/Down arp_rate=1/8 arp_oct=2 arp_gate=0.8 arp_human=0.6 arp_accent=0.7",
  "XooxXoxoXooxXoxo")

P("Rotating Euclid Bass", GN,
  "Nine euclidean hits rotated by three: bass on the accents, an arp note in the gaps.",
  "voice_mode=Mono glide=0.03 osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 cutoff=550 reso=0.4 flt_env=0.5 flt_d=0.14 flt_s=0 flt_vel=0.5 "
  "amp_d=0.2 amp_s=0.15 drive_type=Tube drive=0.4 low_keep=0.7 punch=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_euclid=9 arp_rotate=3 arp_scale=Minor arp_key=D",
  "XxxxXxxxXxxxXxxo",
  "arp_chunk=Bass_+_Arp")

P("Maybe Maybe Maybe", GN,
  "Every step is a coin toss in glassy triplets; the sound itself slowly drifts in random jumps every 2 bars.",
  "osc1_wave=FM osc1_shape=0.4 fm_ratio=7:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=9000 flt_env=0 amp_d=0.45 amp_s=0 amp_r=0.5 reverb=0.5 reverb_size=0.9 "
  "delay=0.3 delay_time=1/8D delay_fb=0.5 width=1.4",
  "arp_mode=Random arp_rate=1/16T arp_oct=3 arp_gate=0.6 arp_scale=Major_Pentatonic arp_key=C",
  T("Xp90 xp50 xp70 op40 xp60 xp30 Xp80 xp50 op60 xp40 xp70 xp30 Xp90 xp50 op50 xp40"),
  "morph_bars=2_bars morph_curve=Random morph_cut=0.4 morph_shape=0.3")

P("Mutant Open Hits", GN,
  "Eleven euclidean hits as strummed open chords, with random stutters and octave jumps mutating the groove.",
  "osc1_wave=SuperSaw osc1_detune=0.35 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=2800 flt_env=0.3 flt_d=0.2 flt_s=0.1 amp_d=0.4 amp_s=0.1 amp_r=0.3 "
  "chorus=0.3 reverb=0.35 delay=0.25 delay_time=1/8D",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_euclid=11 arp_rotate=5 arp_stutter=0.25 arp_jump=0.2",
  "XxxoxxXoxxxoXxxo",
  "arp_chunk=Open_Hits arp_strum=0.3")

P("Five-Step Ghost", GN,
  "A haunted 5-step loop that stutters, leaps and drifts late; five against sixteen never settles.",
  "osc1_wave=Sine osc2_wave=Fold osc2_shape=0.3 osc2_level=0.2 cutoff=4500 flt_env=0.3 flt_d=0.3 amp_a=0.01 amp_d=0.7 amp_s=0 amp_r=0.7 reverb=0.55 reverb_size=0.95 "
  "delay=0.35 delay_time=1/4D delay_fb=0.55 chorus=0.25",
  "arp_mode=Random arp_rate=1/8 arp_oct=3 arp_gate=0.9 arp_steps=5 arp_stutter=0.2 arp_jump=0.2 arp_human=0.4 arp_scale=Minor arp_key=G#",
  T("X xp70 o xp80 x"))

# ======================================================================= ODD MODES (10)
OM = "Odd Modes"

P("Stairway to Dusk", OM,
  "Stairs mode over 3 octaves: 1-2-1, 2-3-2, 3-4-3 up into the night. Hold a minor 7th.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.22 osc2_wave=Pulse osc2_shape=0.3 osc2_oct=-1 osc2_level=0.35 flt_type=LP_12 cutoff=1300 reso=0.3 flt_env=0.45 flt_d=0.2 flt_s=0 "
  "amp_d=0.28 amp_s=0 amp_r=0.2 chorus=0.25 delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.35",
  "arp_mode=Stairs arp_rate=1/16 arp_oct=3 arp_gate=0.5 arp_scale=Minor arp_key=C",
  "XxxoxxXxxoxxXxxo")

P("Staircase Marimba", OM,
  "Stairs in swinging triplets on a woody marimba: gentle two-steps-forward, one-back motion.",
  "osc1_wave=Sine osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 cutoff=6000 flt_env=0 amp_d=0.32 amp_s=0 amp_r=0.25 punch=0.3 reverb=0.3 delay=0.2 delay_time=1/8D",
  "arp_mode=Stairs arp_rate=1/8T arp_oct=2 arp_gate=0.6 arp_steps=9 arp_swing=0.25 arp_scale=Major_Pentatonic arp_key=F",
  T("Xg0 x o X x o xg2 x o"))

P("Hopscotch Square", OM,
  "Hop mode: every other note, then the notes in between. A skipping mono square line in 16ths.",
  "voice_mode=Mono osc1_wave=Square osc1_shape=0.45 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 cutoff=1500 reso=0.4 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.16 amp_s=0.1 "
  "drive_type=Soft drive=0.3 delay=0.2 delay_time=1/16D",
  "arp_mode=Hop arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_scale=Dorian arp_key=D",
  "X.xxXx.xX.xxXx.x")

P("Hopping Hoover Ladder", OM,
  "Hop over 3 octaves with a rave supersaw: the arp jumps through the chord like a kid on paving stones.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.55 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 pitch_env=7 pitch_decay=0.05 cutoff=2600 reso=0.2 flt_env=0.3 flt_d=0.18 flt_s=0.1 "
  "amp_d=0.22 amp_s=0.1 drive_type=Soft drive=0.3 low_keep=0.6 reverb=0.25 width=1.3",
  "arp_mode=Hop arp_rate=1/16D arp_oct=3 arp_gate=0.5 arp_steps=8",
  T("X x o x Xg2 x o x"))

P("Loom of Light", OM,
  "Weave mode over 3 octaves: low and high halves take turns, braiding a harp-like cloth. Needs 3+ notes.",
  "osc1_wave=Triangle osc2_wave=FM osc2_shape=0.2 osc2_level=0.3 fm_ratio=4:1 cutoff=5500 flt_env=0.2 flt_d=0.3 amp_d=0.8 amp_s=0 amp_r=0.7 vel_sens=0.6 reverb=0.5 reverb_size=0.9 width=1.4 "
  "delay=0.3 delay_time=1/8D",
  "arp_mode=Weave arp_rate=1/16 arp_oct=3 arp_gate=0.9 arp_human=0.25 arp_scale=Lydian arp_key=E",
  "XxxoxxoxXxxoxxox")

P("Two-Handed Weave", OM,
  "Weave in 8ths on an electric piano: bass hand and treble hand answer each other, pumping softly.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=1:1 osc2_wave=Sine osc2_level=0.45 cutoff=3500 flt_env=0.2 flt_d=0.3 flt_s=0.1 amp_d=0.55 amp_s=0.15 amp_r=0.3 vel_sens=0.6 "
  "chorus=0.4 reverb=0.3 tone=0.1",
  "arp_mode=Weave arp_rate=1/8 arp_oct=2 arp_gate=0.7 arp_swing=0.2 arp_scale=Dorian arp_key=A",
  "XxoxXxoxXxoxXxxo",
  "pump_depth=0.3 pump_rate=1/4 pump_curve=Breathe")

P("Thunder Rolls", OM,
  "Roll mode over 3 octaves: overlapping runs of three climb like rolling thunder, dark and heavy.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 flt_type=LP_24 cutoff=750 reso=0.4 flt_env=0.5 flt_d=0.15 flt_s=0 "
  "amp_d=0.2 amp_s=0.1 drive_type=Tube drive=0.35 low_keep=0.7 punch=0.4 reverb=0.3 delay=0.2 delay_time=1/16D",
  "arp_mode=Roll arp_rate=1/16 arp_oct=3 arp_gate=0.5 arp_scale=Phrygian arp_key=E",
  "XxoxXxoxXxoxXxxo")

P("Roll Call Pluck", OM,
  "Roll in triplets on a bright FM pluck: runs of three overlap and keep stepping upwards.",
  "osc1_wave=FM osc1_shape=0.45 fm_ratio=2:1 osc2_wave=Square osc2_oct=1 osc2_level=0.2 cutoff=4200 reso=0.25 flt_env=0.4 flt_d=0.12 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.12 "
  "punch=0.4 delay=0.3 delay_time=1/8D reverb=0.25",
  "arp_mode=Roll arp_rate=1/16T arp_oct=2 arp_gate=0.45 arp_scale=Minor_Pentatonic arp_key=B",
  "XxxoxxXxxoxxXxxo")

P("Cascade Falls", OM,
  "Cascade over 3 octaves: runs of three fall, each starting a step higher, into a bell-bright pool.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=7:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=11000 flt_env=0 amp_d=0.9 amp_s=0 amp_r=0.9 reverb=0.55 reverb_size=0.95 width=1.4 "
  "delay=0.3 delay_time=1/4D delay_fb=0.45",
  "arp_mode=Cascade arp_rate=1/16 arp_oct=3 arp_gate=0.8 arp_human=0.2 arp_scale=Major arp_key=D",
  "XxxoxxxoXxxoxxxo")

P("Cascade Overdrive", OM,
  "Mono driven Cascade with the bass note on the accents: a falling, snarling bass-lead for techno.",
  "voice_mode=Mono glide=0.02 osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 cutoff=900 reso=0.45 flt_env=0.55 flt_d=0.13 flt_s=0 flt_vel=0.5 "
  "amp_d=0.18 amp_s=0.1 drive_type=Hard drive=0.5 low_keep=0.65 punch=0.5 glue=0.3",
  "arp_mode=Cascade arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Minor arp_key=F#",
  "X.xxXxx.XxxoXx.x",
  "arp_chunk=Bass_+_Arp")

# ======================================================================= MELODIC TECHNO (+6)
MT = "Melodic Techno"

P("Ghost Note Cathedral", MT,
  "Quiet ghost notes and long ties under a few loud hits; huge hall and a dotted echo. Hold a minor 9th.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Triangle osc2_oct=1 osc2_level=0.25 flt_type=LP_12 cutoff=800 reso=0.3 flt_env=0.4 flt_d=0.3 flt_s=0.05 "
  "amp_d=0.4 amp_s=0.05 amp_r=0.35 chorus=0.25 delay=0.4 delay_time=1/8D delay_fb=0.55 reverb=0.5 reverb_size=0.95 width=1.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.6 arp_scale=Minor arp_key=A",
  T("Xg4 _ o o x o . o Xg0 . o x o . x o"))

P("Cold Hearted Bass Lead", MT,
  "Melodic bass: accents drop an octave, the arp sings in the gaps, rests where the kick lands.",
  "voice_mode=Mono glide=0.03 osc1_wave=Saw osc1_unison=2 osc1_detune=0.12 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.3 cutoff=650 reso=0.4 flt_env=0.5 flt_d=0.16 flt_s=0 "
  "flt_vel=0.5 amp_d=0.22 amp_s=0.1 drive_type=Tube drive=0.3 low_keep=0.7 delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_scale=Minor arp_key=G",
  "X.xxx.xxX.xx.xxo",
  "arp_chunk=Bass_+_Arp")

P("Monolith Twelve", MT,
  "A 12-step pluck that rolls against the beat, breathing with a slow pump; wide and cold.",
  "osc1_wave=SuperSaw osc1_detune=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 flt_type=LP_12 cutoff=1000 reso=0.35 flt_env=0.5 flt_d=0.2 flt_s=0 amp_d=0.28 amp_s=0 amp_r=0.25 "
  "chorus=0.3 delay=0.35 delay_time=1/8D delay_fb=0.5 reverb=0.4 reverb_size=0.9 width=1.5",
  "arp_mode=Down/Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_steps=12 arp_scale=Dorian arp_key=F",
  T("X x o x x o Xg2 x o x o x"),
  "pump_depth=0.4 pump_rate=1/4 pump_curve=Breathe")

P("Sad Robot Choir", MT,
  "Strummed chords through a slowly travelling vowel filter: a melancholic machine choir. Hold a minor triad.",
  "osc1_wave=SuperSaw osc1_detune=0.4 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 cutoff=3500 reso=0.2 flt_env=0.15 flt_d=0.4 flt_s=0.3 amp_a=0.01 amp_d=0.5 amp_s=0.3 amp_r=0.4 "
  "chorus=0.3 reverb=0.4 reverb_size=0.9 width=1.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.7 arp_human=0.2",
  T("Xg4 . . x o . xg2 . Xg4 . . x . o x ."),
  "arp_chunk=Chord_Hits arp_strum=0.25 vowel_mix=0.55 vowel_pos=0.5 vowel_scan=0.35")

P("Octave Pair Tides", MT,
  "Slow triplet arp where accents become octave pairs: a rolling, oceanic melodic-techno figure.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 flt_type=LP_12 cutoff=900 reso=0.35 flt_env=0.45 flt_d=0.25 flt_s=0 amp_d=0.35 amp_s=0 amp_r=0.3 "
  "delay=0.4 delay_time=1/4D delay_fb=0.5 reverb=0.45 reverb_size=0.9 width=1.3",
  "arp_mode=Up/Down arp_rate=1/8T arp_oct=2 arp_gate=0.55 arp_steps=12 arp_scale=Minor arp_key=D#",
  T("XR6 x o x x o XR6 x o x x o"))

P("Pedal Point Fog", MT,
  "Thumb mode keeps a pedal tone under the moving notes while the sound clouds up over 8 bars. Hold a minor 7th.",
  "voice_mode=Mono osc1_wave=Saw osc1_unison=2 osc1_detune=0.18 osc2_wave=Pulse osc2_shape=0.4 osc2_oct=-1 osc2_level=0.4 cutoff=600 reso=0.4 flt_env=0.4 flt_d=0.2 flt_s=0.1 "
  "amp_d=0.3 amp_s=0.15 chorus=0.2 delay=0.35 delay_time=1/8D delay_fb=0.5 reverb=0.4",
  "arp_mode=Thumb arp_rate=1/16 arp_oct=2 arp_gate=0.6 arp_scale=Minor arp_key=A",
  "XxoxxXxoxxXxoxxx",
  "morph_bars=8_bars morph_curve=Sweep morph_cut=0.4 morph_fx=0.4 morph_drive=0.2")

# ======================================================================= TRANCE (+6)
TR = "Trance"

P("Gated Angel Stabs", TR,
  "Supersaw chords hacked into a 3-3-2 gate with a hard sidechain snap: the modern uplifting-trance chord bed.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.5 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=5000 flt_env=0.2 flt_d=0.2 flt_s=0.2 amp_d=0.2 amp_s=0.3 amp_r=0.06 "
  "reverb=0.3 width=1.6 delay=0.2 delay_time=1/8D",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5",
  "X..x..x.X..x..x.",
  "arp_chunk=Chord_Hits pump_depth=0.55 pump_rate=1/8 pump_curve=Snap")

P("Offbeat Anthem Bass", TR,
  "Bass on every accent and a rolling arp between it, like a trance bassline that sings. Hold a minor triad.",
  "voice_mode=Mono osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 sub_level=0.3 cutoff=1300 reso=0.25 flt_env=0.35 flt_d=0.16 flt_s=0.1 "
  "amp_d=0.2 amp_s=0.2 drive_type=Soft drive=0.2 low_keep=0.7 delay=0.25 delay_time=1/8D reverb=0.25",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor arp_key=F",
  ".xXx.xXx.xXx.xXx",
  "arp_chunk=Bass_+_Arp")

P("Tidal Pluck 332", TR,
  "A 3-3-2 pluck that gallops across the bar with a falling dotted echo; no straight 16ths here.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Square osc2_level=0.3 flt_type=LP_24 cutoff=1100 reso=0.3 flt_env=0.55 flt_d=0.14 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.2 "
  "chorus=0.2 delay=0.4 delay_time=1/8D delay_fb=0.5 reverb=0.3 width=1.3",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_scale=Minor arp_key=A",
  T("Xg0 . . x . . xg2 . Xg0 . . x . . x ."),
  "pump_depth=0.3 pump_rate=1/4 pump_curve=Pump")

P("Dotted Horizon", TR,
  "Dotted-16th arp that cuts three feel across four: a floating, tilting lift for the breakdown.",
  "osc1_wave=SuperSaw osc1_detune=0.45 osc2_wave=FM osc2_shape=0.25 osc2_oct=1 osc2_level=0.25 fm_ratio=2:1 cutoff=2800 flt_env=0.3 flt_d=0.35 flt_s=0.1 amp_d=0.5 amp_s=0 amp_r=0.5 "
  "chorus=0.3 delay=0.4 delay_time=1/4D delay_fb=0.5 reverb=0.5 reverb_size=0.95 width=1.5",
  "arp_mode=Up arp_rate=1/16D arp_oct=3 arp_gate=0.6 arp_scale=Minor arp_key=E",
  "XxxoxxXxxoxxXxxo",
  "morph_bars=8_bars morph_curve=Ramp morph_cut=0.5 morph_fx=0.3")

P("Vocal Gate Choir", TR,
  "Gated chord hits with a vowel scan sweeping A-E-I-O-U over two bars: a robotic trance choir. Hold a triad.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.4 osc2_wave=Pulse osc2_shape=0.4 osc2_level=0.3 cutoff=6000 flt_env=0.1 amp_d=0.3 amp_s=0.4 amp_r=0.1 chorus=0.25 reverb=0.35 width=1.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.55",
  "X.xxX.xxX.xxX.xx",
  "pump_depth=0.4 pump_rate=1/8 pump_curve=Pump vowel_mix=0.7 vowel_pos=0.25 vowel_scan=0.8")

P("Classic Octave Rollers", TR,
  "Octave-bouncing supersaw 16ths with the lows kept solid: the 1999 rolling trance bass, modernised.",
  "voice_mode=Mono osc1_wave=SuperSaw osc1_detune=0.25 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 sub_level=0.3 cutoff=1600 reso=0.2 flt_env=0.3 flt_d=0.15 flt_s=0.15 amp_d=0.2 amp_s=0.3 "
  "drive_type=Soft drive=0.25 low_keep=0.8 delay=0.2 delay_time=1/8D reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.55",
  "XxxxxxxxxxxxXxxK",
  "arp_chunk=Octave_Bounce arp_accent=0.5")

# ======================================================================= PSY (+6)
PS = "Psy"

P("Psy Roller Bass", PS,
  "The notes sit on the three offbeat 16ths of each beat, the kick has the rest: a rolling full-on bassline.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.35 cutoff=450 reso=0.55 flt_env=0.6 flt_d=0.1 flt_s=0 flt_vel=0.4 "
  "amp_d=0.12 amp_s=0.15 amp_r=0.04 drive_type=Hard drive=0.35 low_keep=0.75 punch=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.55 arp_scale=Phrygian arp_key=F#",
  ".xXx.xXx.xXx.xXx")

P("Bouncing Ball Zaps", PS,
  "Random zaps that fire as accelerating bouncing-ball ratchets: a twisted, alien psytrance sequence.",
  "voice_mode=Mono osc1_wave=FM osc1_shape=0.55 fm_ratio=3:1 osc2_wave=Saw osc2_oct=-1 osc2_level=0.25 cutoff=900 reso=0.5 flt_env=0.7 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.05 "
  "pitch_env=12 pitch_decay=0.03 delay=0.3 delay_time=1/16D delay_fb=0.45",
  "arp_mode=Random arp_rate=1/16 arp_oct=3 arp_gate=0.4 arp_scale=Phrygian arp_key=D",
  T("X x xr3s3 x X xr2s2 x x X x x xr4s3 X x xr3s1 x"))

P("Goa Drift Leads", PS,
  "Three-octave harmonic-minor sweeps; the filter and drive crawl up and down every 4 bars. Pure Goa.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.5 cutoff=1000 reso=0.5 flt_env=0.5 flt_d=0.15 flt_s=0.05 lfo_rate=0.3 lfo_shapemod=0.4 "
  "amp_d=0.2 amp_s=0.2 drive_type=Soft drive=0.25 delay=0.3 delay_time=1/16D delay_fb=0.4 reverb=0.2",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.5 arp_scale=Harmonic_Minor arp_key=E",
  "XxoxXxxoXxoxXxxo",
  "morph_bars=4_bars morph_curve=Sweep morph_cut=0.4 morph_reso=0.2 morph_drive=0.25")

P("Hypno Hop", PS,
  "Hop mode in Phrygian: the arp skips every other note then fills in the gaps, a hypnotic skipping psy line.",
  "voice_mode=Mono osc1_wave=Square osc1_shape=0.5 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 cutoff=850 reso=0.55 flt_env=0.55 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0.2 "
  "drive_type=Hard drive=0.3 low_keep=0.7 delay=0.25 delay_time=1/16D",
  "arp_mode=Hop arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Phrygian arp_key=G",
  "XxxoXxxxXxoxXxxo")

P("Alien Vowel Chatter", PS,
  "Fast FM triplets pushed through a scanning vowel filter: psytrance that appears to speak in tongues.",
  "voice_mode=Mono osc1_wave=FM osc1_shape=0.5 fm_ratio=2:1 osc2_wave=Saw osc2_level=0.35 cutoff=2500 reso=0.4 flt_env=0.35 flt_d=0.1 flt_s=0.1 amp_d=0.14 amp_s=0.2 "
  "drive_type=Soft drive=0.2 delay=0.25 delay_time=1/16D delay_fb=0.4",
  "arp_mode=Up arp_rate=1/16T arp_oct=2 arp_gate=0.55 arp_scale=Phrygian arp_key=A",
  "XxoxxoXxoxxoXxox",
  "vowel_mix=0.65 vowel_pos=0.0 vowel_scan=1.0")

P("Forest Rave Leaps", PS,
  "Pitch-thumped square zaps with random octave leaps and the occasional stutter burst.",
  "voice_mode=Mono osc1_wave=Square osc1_shape=0.4 osc2_wave=Saw osc2_oct=1 osc2_level=0.2 pitch_env=24 pitch_decay=0.025 cutoff=1500 reso=0.45 flt_env=0.55 flt_d=0.1 flt_s=0 "
  "amp_d=0.12 amp_s=0.1 drive_type=Tube drive=0.35 low_keep=0.6 delay=0.2 delay_time=1/16D",
  "arp_mode=Down arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_jump=0.35 arp_stutter=0.15 arp_scale=Phrygian arp_key=B",
  "X.xxXx.xXx.xXxxo")

# ======================================================================= BREAKS & DNB (+6)
BD = "Breaks & DnB"

P("Amen Skip Hits", BD,
  "Chord hits that follow a broken-beat skeleton with a late snare ghost; swing it for a two-step feel.",
  "osc1_wave=Square osc1_unison=3 osc1_detune=0.22 osc2_wave=Saw osc2_level=0.4 cutoff=2000 reso=0.25 flt_env=0.45 flt_d=0.1 flt_s=0 amp_d=0.14 amp_s=0 amp_r=0.08 "
  "drive_type=Soft drive=0.25 punch=0.4 reverb=0.18",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.2",
  T("Xg0 . . x . . Xg0 . . o . Xg0 . . xg1 ."),
  "arp_chunk=Chord_Hits arp_accent=0.6")

P("Reese Rolldown", BD,
  "A detuned reese pair rolling down in 8ths with bass on each accent: thick, wobbling drum and bass weight.",
  "voice_mode=Mono osc1_wave=Saw osc1_fine=-9 osc2_wave=Saw osc2_fine=9 osc2_level=0.9 sub_level=0.4 flt_type=LP_24 cutoff=420 reso=0.3 flt_env=0.25 flt_d=0.2 flt_s=0.3 "
  "lfo_shape=Triangle lfo_sync=1/4 lfo_cutoff=0.3 amp_d=0.3 amp_s=0.5 drive_type=Tube drive=0.4 low_keep=0.8 glue=0.3",
  "arp_mode=Down arp_rate=1/8 arp_oct=2 arp_gate=0.85 arp_steps=8 arp_scale=Minor arp_key=F",
  T("Xg5 _ . x Xg4 . xg2 ."),
  "arp_chunk=Bass_+_Arp")

P("Jungle Choppa", BD,
  "Crushed, sampler-like pluck with bouncing-ball ratchets and half-length hits; a chopped jungle break.",
  "osc1_wave=Pulse osc1_shape=0.35 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 noise=0.1 cutoff=2800 reso=0.3 flt_env=0.45 flt_d=0.1 flt_s=0 amp_d=0.14 amp_s=0 amp_r=0.06 "
  "drive_type=Crush drive=0.3 punch=0.4 delay=0.2 delay_time=1/16D reverb=0.15",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_swing=0.15",
  T("X . xr3s3 . x Xg2 . xr2s2 X . x . xr4s3 xg1 . x"))

P("Neuro Sixteenth Spit", BD,
  "A folded, fuzzed mono growl chopping the arp into hard octave pairs; neurofunk with chewing midrange.",
  "voice_mode=Mono osc1_wave=Fold osc1_shape=0.5 osc2_wave=Saw osc2_fine=7 osc2_level=0.6 sub_level=0.35 flt_type=LP_24 cutoff=700 reso=0.5 flt_env=0.5 flt_d=0.13 flt_s=0.1 "
  "lfo_shape=S&H lfo_sync=1/16 lfo_cutoff=0.25 amp_d=0.16 amp_s=0.25 drive_type=Fuzz drive=0.55 low_keep=0.7 punch=0.5",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Phrygian arp_key=E",
  T("XR6 x x . XR6 . x x XR6 x . x x XR6 . x"))

P("Liquid Staircase", BD,
  "Stairs mode on a soft FM Rhodes at 170 bpm: 1-2-1, 2-3-2 steps that glide like liquid piano lines.",
  "osc1_wave=FM osc1_shape=0.25 fm_ratio=1:1 osc2_wave=Sine osc2_level=0.4 cutoff=4500 flt_env=0.15 amp_d=0.5 amp_s=0.2 amp_r=0.4 vel_sens=0.6 chorus=0.35 delay=0.25 delay_time=1/8D reverb=0.4 width=1.2",
  "arp_mode=Stairs arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_human=0.25 arp_scale=Dorian arp_key=A",
  "XooxxoxoXooxxoxx")

P("Two-Step Skank Keys", BD,
  "Offbeat chords over a dropped bass, swung like a rolling dubstep or garage break. Hold a minor 7th.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 flt_type=LP_12 cutoff=1700 reso=0.2 flt_env=0.35 flt_d=0.14 flt_s=0 amp_d=0.2 amp_s=0.05 amp_r=0.08 "
  "drive_type=Soft drive=0.2 low_keep=0.7 reverb=0.2 delay=0.2 delay_time=1/8D",
  "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.45 arp_swing=0.3",
  "XxX.xXxxXxX.xXx.",
  "arp_chunk=Offbeat_Skank arp_accent=0.4")

# ======================================================================= CINEMATIC (+4)
CN = "Cinematic"

P("Dread Ostinato Five", CN,
  "A five-step low string-like pulse in Phrygian: it grinds in five against the bar, perfect for a chase cue.",
  "osc1_wave=Saw osc1_unison=4 osc1_detune=0.25 osc2_wave=Saw osc2_oct=-1 osc2_level=0.6 flt_type=LP_12 cutoff=900 reso=0.15 flt_env=0.35 flt_d=0.2 flt_s=0.1 amp_a=0.01 amp_d=0.25 amp_s=0.2 amp_r=0.15 "
  "reverb=0.4 reverb_size=0.9 width=1.3 eq_low=2",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.5 arp_steps=5 arp_scale=Phrygian arp_key=D",
  T("Xg0 x x xg2 x"),
  "arp_chunk=Bass_+_Arp arp_accent=0.6")

P("Reactor Core", CN,
  "Slow root-fifth-octave hits with a deep pitch thump: like a nuclear heartbeat. Hold a single low note.",
  "voice_mode=Mono osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.5 pitch_env=12 pitch_decay=0.12 cutoff=700 reso=0.2 flt_env=0.4 flt_d=0.3 flt_s=0 "
  "amp_d=0.5 amp_s=0.1 amp_r=0.4 drive_type=Tube drive=0.35 low_keep=0.8 punch=0.6 reverb=0.5 reverb_size=0.95",
  "arp_mode=Up arp_rate=1/4 arp_oct=1 arp_gate=0.8 arp_steps=8",
  T("Xg0 . xg2 . Xg0 . . xg1"),
  "arp_chunk=Power_Hits")

P("Glacier Shimmer", CN,
  "Weave mode in slow triplets over 3 octaves: glassy FM bells that drift in and out of focus over 16 bars.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=5:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=9000 flt_env=0 amp_a=0.01 amp_d=1 amp_s=0 amp_r=1.2 reverb=0.6 reverb_size=1 width=1.6 "
  "delay=0.3 delay_time=1/4D delay_fb=0.5 chorus=0.3",
  "arp_mode=Weave arp_rate=1/8T arp_oct=3 arp_gate=0.9 arp_steps=12 arp_human=0.3 arp_scale=Lydian arp_key=F#",
  T("X x o x o x X x o x o x"),
  "morph_bars=16_bars morph_curve=Sweep morph_cut=-0.4 morph_fx=0.4")

P("Siren Rise Engine", CN,
  "Four octaves of 16ths on a bright saw; the filter opens over 8 bars and drive bites: a trailer riser.",
  "osc1_wave=SuperSaw osc1_detune=0.35 osc2_wave=Saw osc2_level=0.35 cutoff=400 reso=0.35 flt_env=0.3 flt_d=0.2 flt_s=0.2 amp_d=0.25 amp_s=0.3 amp_r=0.15 drive_type=Soft drive=0.2 reverb=0.35 width=1.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=4 arp_gate=0.6 arp_jump=0.1",
  "XxxxXxxxXxxxXxxx",
  "morph_bars=8_bars morph_curve=Ramp morph_cut=0.9 morph_reso=0.25 morph_drive=0.4")

# ======================================================================= SYNTHWAVE & RETRO (+4)
SW = "Synthwave & Retro"

P("Neon Nightdrive", SW,
  "Bass-on-accent with a gleaming arp over it, ducking softly on each quarter: highway at 2 a.m.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Pulse osc2_shape=0.35 osc2_oct=-1 osc2_level=0.4 sub_level=0.25 cutoff=1600 reso=0.2 flt_env=0.4 flt_d=0.2 flt_s=0.1 amp_d=0.22 amp_s=0.2 "
  "chorus=0.5 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.4 width=1.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_scale=Minor arp_key=A",
  "XxxxxxxxXxxxxxxx",
  "arp_chunk=Bass_+_Arp pump_depth=0.3 pump_rate=1/4 pump_curve=Breathe")

P("Arcade Gallop 332", SW,
  "Bouncing octave pulse in a 3-3-2 gallop: a square-wave arcade chase.",
  "voice_mode=Mono osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 cutoff=3500 reso=0.2 flt_env=0.2 flt_d=0.1 amp_d=0.12 amp_s=0.3 amp_r=0.03 drive_type=Crush drive=0.15 delay=0.15 delay_time=1/16D",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5",
  "XxxXxxXxXxxXxxXx",
  "arp_chunk=Octave_Bounce")

P("Retro Strum Keys", SW,
  "Lush strummed chord stabs on dotted 8ths, a little unsteady like a tape: Juno-ish keys. Hold a major 7th.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Pulse osc2_shape=0.5 osc2_level=0.4 flt_type=LP_12 cutoff=2400 flt_env=0.2 flt_d=0.3 flt_s=0.1 amp_d=0.45 amp_s=0.15 amp_r=0.25 "
  "chorus=0.6 chorus_rate=0.4 drift=0.3 reverb=0.4 delay=0.25 delay_time=1/8D",
  "arp_mode=Chord arp_rate=1/8D arp_oct=1 arp_gate=0.6 arp_human=0.3",
  T("X . . x . x . . X . . x . . x ."),
  "arp_chunk=Chord_Hits arp_strum=0.35")

P("Hotline Hop", SW,
  "Hop mode over 2 octaves with a bright chorused saw and a bell on top: skipping, neon-lit retro lead.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.22 osc2_wave=FM osc2_shape=0.25 osc2_oct=1 osc2_level=0.25 fm_ratio=3:1 cutoff=2200 reso=0.25 flt_env=0.4 flt_d=0.18 flt_s=0.1 amp_d=0.25 amp_s=0.1 "
  "chorus=0.5 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.35 width=1.3",
  "arp_mode=Hop arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor arp_key=D",
  "XxoxXxoxXxxoXxox")

# ======================================================================= MELODIC & AMBIENT (+4)
MA = "Melodic & Ambient"

P("Slow Rain on Glass", MA,
  "Sparse pentatonic drops, each one a chance: soft FM drops falling in 8ths while the colour shifts over 4 bars.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=4:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=9000 flt_env=0 amp_d=0.6 amp_s=0 amp_r=0.8 reverb=0.55 reverb_size=0.95 "
  "delay=0.35 delay_time=1/4D delay_fb=0.5 width=1.5",
  "arp_mode=Random arp_rate=1/8 arp_oct=3 arp_gate=0.8 arp_scale=Major_Pentatonic arp_key=G arp_human=0.3",
  T("Xp80 . xp50 . xp60 op40 . xp50 Xp70 . xp40 . xp60 . op50 xp30"),
  "morph_bars=4_bars morph_curve=Sweep morph_cut=-0.3 morph_shape=0.2 morph_fx=0.3")

P("Aurora Ladder", MA,
  "Stairs mode over 3 octaves with a slow bloom: a rising ladder of soft saws that melts into reverb.",
  "osc1_wave=SuperSaw osc1_detune=0.35 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=2800 flt_env=0.15 amp_a=0.03 amp_d=0.8 amp_s=0.3 amp_r=1.2 chorus=0.4 "
  "reverb=0.55 reverb_size=0.95 width=1.5 delay=0.3 delay_time=1/8D",
  "arp_mode=Stairs arp_rate=1/8 arp_oct=3 arp_gate=1.1 arp_scale=Lydian arp_key=C",
  "XxoxxoXxoxxoXxox")

P("Breathing Choir", MA,
  "Whole chords strummed slowly through a travelling vowel filter and a gentle breathing duck. Hold a 9th chord.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.4 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=4000 flt_env=0.1 amp_a=0.06 amp_d=0.8 amp_s=0.5 amp_r=1.2 chorus=0.4 "
  "reverb=0.55 reverb_size=0.95 width=1.6",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.1 arp_steps=8",
  T("X . x . X . . x"),
  "arp_chunk=Chord_Hits arp_strum=0.4 pump_depth=0.35 pump_rate=1/4 pump_curve=Breathe vowel_mix=0.6 vowel_pos=0.75 vowel_scan=0.4")

P("Tidal Harp Roll", MA,
  "Roll mode in triplets on a triangle harp: overlapping little waves up the chord, laid-back and human.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=5000 flt_env=0.2 flt_d=0.4 flt_s=0 amp_d=0.9 amp_s=0 amp_r=0.8 vel_sens=0.6 reverb=0.5 reverb_size=0.9 "
  "delay=0.25 delay_time=1/4D delay_fb=0.45 width=1.3",
  "arp_mode=Roll arp_rate=1/16T arp_oct=3 arp_gate=1.0 arp_human=0.5 arp_scale=Major_Pentatonic arp_key=A",
  "XxoxxoxoxXxoxxox")

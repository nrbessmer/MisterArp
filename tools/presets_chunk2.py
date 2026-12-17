import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P

def S(s):
    return s.split()

# ======================================================================== CHUNK PUNCH (12)
C = "Chunk Punch"

P("Hardstyle Gallop Slam", C, "Hold a minor triad: root-fifth-octave hits in a kick-gallop, pitch-thumped on every hit.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.35 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.5 cutoff=1800 reso=0.25 flt_env=0.4 flt_d=0.12 flt_s=0.1 amp_d=0.14 amp_s=0.1 amp_r=0.06 drive_type=Hard drive=0.6 low_keep=0.75 punch=0.6 glue=0.4 pitch_env=12 pitch_decay=0.04 vel_sens=0.6 flt_vel=0.5 eq_low=2 reverb=0.12",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S("X . xg1 xg1 X . xg1 xg1 X . xg1 xg1 Xg3 xg1 xg1 xg1"),
  "arp_chunk=Power_Hits arp_accent=0.6")

P("Rawstyle Screech Bounce", C, "Hold one low note plus a fifth: the screech jumps an octave down on every second step.",
  "osc1_wave=Fold osc1_shape=0.7 osc2_wave=Saw osc2_fine=12 osc2_level=0.6 cutoff=2600 reso=0.45 flt_env=0.5 flt_d=0.1 flt_s=0.15 amp_d=0.12 amp_s=0.15 amp_r=0.05 drive_type=Fold drive=0.55 low_keep=0.6 punch=0.5 pitch_env=7 pitch_decay=0.03 flt_vel=0.5 vel_sens=0.5 chorus=0.15",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4",
  S("X x x . x x X . X x x . x X x ."),
  "arp_chunk=Octave_Bounce arp_accent=0.5")

P("Industrial Anvil", C, "Slow 8th power hits with a noisy crushed edge, like a steel hammer. Hold a low root and fifth.",
  "osc1_wave=Square osc2_wave=Saw osc2_semi=-12 osc2_level=0.7 noise=0.25 sub_level=0.4 cutoff=1200 reso=0.3 flt_env=0.55 flt_d=0.09 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.1 drive_type=Crush drive=0.65 low_keep=0.8 punch=0.28 glue=0.18 pitch_env=-5 pitch_decay=0.05 reverb=0.2 reverb_size=0.4 tone=-0.2",
  "arp_mode=Down arp_rate=1/8 arp_oct=1 arp_gate=0.25",
  S("X . . x . . Xg2 . X . . x . x X x"),
  "arp_chunk=Power_Hits arp_accent=0.7")

P("Concrete Chug", C, "Palm-muted metal chug on Phrygian: root hits with a sharp bass/chord push on the accents.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.15 osc2_wave=Square osc2_oct=-1 osc2_level=0.45 cutoff=1500 reso=0.2 flt_env=0.35 flt_d=0.07 flt_s=0 amp_d=0.1 amp_s=0 amp_r=0.04 drive_type=Tube drive=0.7 low_keep=0.7 punch=0.55 glue=0.5 flt_vel=0.45 vel_sens=0.55 eq_high=-2",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.22 arp_scale=Phrygian arp_key=E",
  S("Xg1 xg1 xg1 . Xg1 xg1 . xg1 Xg1 xg1 xg1 . Xg3 . xg1 xg1"),
  "arp_chunk=Bass_+_Chords arp_accent=0.6")

P("Gabber Octave Stomp", C, "Fuzzed octave stomp, 16ths with a kick-like dive; hold a single root for pure gabber.",
  "osc1_wave=Square osc1_unison=2 osc1_detune=0.1 osc2_wave=Saw osc2_oct=-1 osc2_level=0.6 sub_level=0.6 cutoff=2200 reso=0.15 flt_env=0.25 flt_d=0.1 flt_s=0.3 amp_d=0.11 amp_s=0.3 amp_r=0.05 drive_type=Fuzz drive=0.75 low_keep=0.65 punch=0.65 glue=0.35 pitch_env=24 pitch_decay=0.03 vel_sens=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.45",
  S("X x X x X x X x X x X x Xg3 . xg1 xg1"),
  "arp_chunk=Octave_Bounce arp_accent=0.4")

P("Rave Hoover Dive", C, "Open hits with a falling hoover pitch on every stab: old-school breakbeat rave in triplets.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.55 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 cutoff=2400 reso=0.35 flt_env=0.3 flt_d=0.25 flt_s=0.2 amp_d=0.22 amp_s=0.2 amp_r=0.12 drive_type=Soft drive=0.4 low_keep=0.5 punch=0.4 pitch_env=-7 pitch_decay=0.12 chorus=0.35 width=1.5 reverb=0.2",
  "arp_mode=Chord arp_rate=1/8T arp_oct=1 arp_gate=0.5 arp_swing=0.2",
  S("X . . x . . Xg2 . x . . x . x Xg2 ."),
  "arp_chunk=Open_Hits arp_strum=0.15")

P("Basement Piston", C, "Twelve-step triplet bounce: octave pumps like a hydraulic ram. Hold a minor 7th.",
  "osc1_wave=Pulse osc1_shape=0.35 osc2_wave=Saw osc2_oct=-1 osc2_level=0.55 cutoff=900 reso=0.4 flt_env=0.6 flt_d=0.1 flt_s=0 amp_d=0.13 amp_s=0.05 amp_r=0.05 drive_type=Rectify drive=0.5 low_keep=0.8 punch=0.5 pitch_env=7 pitch_decay=0.05 flt_vel=0.6 vel_sens=0.5 eq_low=3",
  "arp_mode=Down arp_rate=1/16T arp_oct=1 arp_gate=0.35 arp_steps=12",
  S("X x x x . x X x x . x x"),
  "arp_chunk=Octave_Bounce arp_accent=0.5")

P("Kick Lead Slammer", C, "A tuned punch lead: bass on the accents, the arp note between. Hardstyle verse lead.",
  "osc1_wave=Square osc2_wave=Saw osc2_fine=8 osc2_level=0.7 sub_level=0.45 cutoff=1700 reso=0.3 flt_env=0.55 flt_d=0.13 flt_s=0.1 amp_d=0.15 amp_s=0.25 amp_r=0.07 drive_type=Hard drive=0.5 low_keep=0.7 punch=0.55 glue=0.4 pitch_env=12 pitch_decay=0.06 flt_vel=0.5 vel_sens=0.6 delay=0.12 delay_time=1/8D",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_scale=Minor",
  S("X x x o X x . x X x x o Xg5 . x x"),
  "arp_chunk=Bass_+_Arp arp_accent=0.5")

P("Dystopian Pulse Grid", C, "Seven euclid hits turned two steps: cold rectified power chords. Great under a vocal sample.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_level=0.35 noise=0.1 cutoff=1000 reso=0.35 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.16 amp_s=0 amp_r=0.1 drive_type=Rectify drive=0.6 low_keep=0.85 punch=0.5 glue=0.3 pitch_env=5 pitch_decay=0.04 delay=0.25 delay_time=1/8D delay_fb=0.35 reverb=0.3 tone=-0.15",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_euclid=7 arp_rotate=2",
  S("X x x x X x x x X x x x X x x x"),
  "arp_chunk=Power_Hits arp_accent=0.5")

P("Steel Mill Offbeat", C, "Chord on the beat, bass on the offbeat: hard industrial skank for a rolling bass-drum.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.18 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 cutoff=1300 reso=0.3 flt_env=0.4 flt_d=0.09 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.05 drive_type=Hard drive=0.55 low_keep=0.75 punch=0.6 glue=0.4 flt_vel=0.4 eq_high=-1",
  "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.28 arp_swing=0.1",
  S("X x X x X x Xg2 x X x X x X x Xg3 x"),
  "arp_chunk=Offbeat_Skank arp_accent=0.4")

P("Warzone Crash Ratchets", C, "Power hits with bouncing-ball ratchets as fills. Hold a root and fifth, play it loud.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.3 osc2_wave=Fold osc2_shape=0.5 osc2_level=0.35 noise=0.15 cutoff=1900 reso=0.25 flt_env=0.45 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.07 drive_type=Fuzz drive=0.5 low_keep=0.7 punch=0.30 glue=0.23 pitch_env=10 pitch_decay=0.04 vel_sens=0.6 flt_vel=0.5 reverb=0.18",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S("X . x . X . xg1 . X . x . Xg3 xr3s3 xr4s3 Xr2s1"),
  "arp_chunk=Power_Hits arp_accent=0.65")

P("Tekno Wolfpack", C, "Dark tekno squares, hits on a tight 5-3-5-3 push, root bass alternating with chords.",
  "osc1_wave=Square osc2_wave=Pulse osc2_shape=0.25 osc2_semi=7 osc2_level=0.5 sub_level=0.35 cutoff=800 reso=0.45 flt_env=0.6 flt_d=0.1 flt_s=0 amp_d=0.13 amp_s=0 amp_r=0.06 drive_type=Tube drive=0.55 low_keep=0.8 punch=0.30 glue=0.17 pitch_env=7 pitch_decay=0.04 flt_vel=0.55 vel_sens=0.5 reverb=0.1",
  "arp_mode=Down/Up arp_rate=1/16 arp_oct=1 arp_gate=0.25 arp_steps=8",
  S("X . x . Xg2 . x x"),
  "arp_chunk=Bass_+_Chords arp_accent=0.55")

# ======================================================================== STUTTER & CHOP (14)
C = "Stutter & Chop"

P("Glitch Garden", C, "Random pluck with a high stutter chance: every step can shatter into a 2-4 note fade.",
  "osc1_wave=FM osc1_shape=0.35 fm_ratio=3:1 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=5000 reso=0.2 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.06 drive_type=Crush drive=0.15 punch=0.3 delay=0.2 delay_time=1/16D delay_fb=0.35 reverb=0.2 width=1.3",
  "arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.25 arp_scale=Minor_Pentatonic",
  S("X x o x . x X x o . x x Xg1 x o x"),
  "arp_stutter=0.45 arp_accent=0.4")

P("Bouncing Ball Bass", C, "Each hit drops into an accelerating bounce. Mono bass: hold single notes.",
  "voice_mode=Mono glide=0.03 osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.4 cutoff=700 reso=0.35 flt_env=0.55 flt_d=0.1 flt_s=0 amp_d=0.14 amp_s=0.1 amp_r=0.05 drive_type=Soft drive=0.4 low_keep=0.8 punch=0.5 flt_vel=0.5 vel_sens=0.5",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S("Xr3s3 . . x . xr2s3 . . Xr4s3 . x . . xr3s3 . ."),
  "arp_chunk=Off arp_accent=0.5")

P("Crescendo Machine", C, "Ratchets that swell into the next beat: the classic build-up snare-roll feel on a saw arp.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 cutoff=1600 reso=0.25 flt_env=0.5 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.06 drive_type=Soft drive=0.25 punch=0.4 flt_vel=0.5 reverb=0.2 delay=0.18 delay_time=1/8",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.3",
  S("X . x . X . x xr2s1 X . x . Xg2 xr2s1 xr3s1 xr4s1"),
  "arp_accent=0.5")

P("Echo Scatter", C, "Echo ratchets (loud first, fading after) scattered across a pentatonic arp.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.45 cutoff=4000 flt_env=0.3 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.1 chorus=0.2 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.3 width=1.4",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_scale=Major_Pentatonic",
  S("xr2s2 . x . xr3s2 . o x . xr2s2 . x . xr4s2 o ."),
  "arp_human=0.2")

P("Stutter Gate Trance", C, "Gated supersaw that keeps stuttering itself: 30% chance for a fade-out on any step.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.4 cutoff=2200 reso=0.15 flt_env=0.3 flt_d=0.15 flt_s=0.2 amp_d=0.18 amp_s=0.3 amp_r=0.06 drive_type=Tube drive=0.2 chorus=0.2 reverb=0.25 delay=0.2 delay_time=1/8D",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_scale=Minor",
  S("X x x x X x x x X x x x X x x x"),
  "arp_stutter=0.3 arp_accent=0.45 pump_depth=0.3 pump_rate=1/4")

P("Tape Splice", C, "Lo-fi chops: probability steps, short gates, a little crush. Hold a major 7th.",
  "osc1_wave=Square osc1_shape=0.4 osc2_wave=Triangle osc2_level=0.5 noise=0.08 cutoff=2600 reso=0.2 flt_env=0.25 flt_d=0.12 flt_s=0 amp_d=0.18 amp_s=0 amp_r=0.1 drive_type=Crush drive=0.2 tone=-0.3 chorus=0.35 reverb=0.25 drift=0.4",
  "arp_mode=Random arp_rate=1/8 arp_oct=2 arp_gate=0.2 arp_swing=0.3 arp_scale=Dorian",
  ["X", "xp80", ".", "xp60", "x", "op70", ".", "Xp90", "x", "xp50", ".", "x", "X", ".", "xp60", "xr2"],
  "arp_human=0.3 arp_stutter=0.15")

P("Skipping Disc", C, "Seven-step loop that keeps catching: like a scratched CD with fast two-note repeats.",
  "osc1_wave=Saw osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.5 cutoff=2200 reso=0.3 flt_env=0.45 flt_d=0.08 flt_s=0 amp_d=0.1 amp_s=0 amp_r=0.04 drive_type=Hard drive=0.2 punch=0.4 delay=0.15 delay_time=1/16D",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.2 arp_steps=7",
  S("X xr2 . x Xr2s2 . x"),
  "arp_accent=0.4")

P("Drill Roll Pluck", C, "Triplet hi-hat style ratchets on a plucked tube arp, a trap-drill topline.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.35 sub_level=0.2 cutoff=3500 reso=0.15 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.16 amp_s=0 amp_r=0.1 drive_type=Tube drive=0.2 reverb=0.25 delay=0.2 delay_time=1/8D",
  "arp_mode=Up arp_rate=1/8T arp_oct=2 arp_gate=0.3 arp_scale=Harmonic_Minor",
  S("X . x xr2s1 X . . xr3s3 X xr2 x . Xr2s2 xr4s1 . x"),
  "arp_accent=0.4")

P("Machine Gun Hats", C, "Short, noisy square ticks with 3-4x ratchets: percussive texture to sit between drums.",
  "osc1_wave=Square osc2_wave=Saw osc2_level=0.3 noise=0.4 flt_type=High cutoff=3000 reso=0.2 flt_env=0.3 flt_d=0.05 flt_s=0 amp_d=0.06 amp_s=0 amp_r=0.03 punch=0.4 width=1.2 reverb=0.12",
  "arp_mode=Random arp_rate=1/16 arp_oct=3 arp_gate=0.15",
  S("x xr3s2 o xr2 x o xr4s2 o x xr2 o xr3s1 X o xr4s3 o"),
  "arp_stutter=0.2 arp_accent=0.5")

P("Vocal Chop Fragments", C, "Formant-tinged chops, gated into jittery syllables. Chords, not single notes.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_level=0.3 cutoff=3000 reso=0.2 flt_env=0.3 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.07 chorus=0.2 reverb=0.25 delay=0.25 delay_time=1/8D width=1.4",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.2 arp_swing=0.25",
  S("X . xg1 . . Xg2 . xr2s2 . x . . Xr2 . xg1 ."),
  "arp_strum=0.15 vowel_mix=0.6 vowel_pos=0.3 vowel_scan=0.4")

P("Octave Hiccup", C, "A pluck that randomly hiccups up an octave and fades: jumpy but always in key.",
  "osc1_wave=FM osc1_shape=0.5 fm_ratio=2:1 osc2_wave=Sine osc2_level=0.3 cutoff=3500 flt_env=0.35 flt_d=0.1 flt_s=0 amp_d=0.14 amp_s=0 amp_r=0.08 drive_type=Soft drive=0.15 delay=0.25 delay_time=1/16D delay_fb=0.3 reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.25 arp_scale=Dorian arp_key=D",
  S("X x o x X o x . X x o x Xg1 . x xr2"),
  "arp_jump=0.3 arp_stutter=0.2 arp_human=0.15")

P("Half-Time Stammer", C, "Slow 8ths with big echo ratchets only on the offbeat pickups: a stuttering half-time feel.",
  "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=1100 reso=0.35 flt_env=0.5 flt_d=0.14 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.1 drive_type=Tube drive=0.3 low_keep=0.7 punch=0.45 reverb=0.2 delay=0.2 delay_time=1/4",
  "arp_mode=Down arp_rate=1/8 arp_oct=2 arp_gate=0.35",
  S("X . . xr3s2 . . Xg2 . x . . xr4s2 . xr2s2 . ."),
  "arp_chunk=Bass_+_Arp arp_accent=0.5")

P("Rewind Cascade Chops", C, "Cascade mode runs falling triplets; random gate chops make it sound like a rewind. Needs 3+ notes.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.3 cutoff=2800 reso=0.25 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.06 drive_type=Crush drive=0.15 chorus=0.2 reverb=0.2 delay=0.2 delay_time=1/16D width=1.3",
  "arp_mode=Cascade arp_rate=1/16T arp_oct=2 arp_gate=0.22 arp_steps=12",
  S("X x x o xp70 x X xp60 x o x xp80"),
  "arp_stutter=0.25 arp_accent=0.4")

P("Wobble Chopper", C, "A low sync-wobble cut up by ratchets and chance steps. Mono: hold one note for pure dubstep chop.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 cutoff=500 reso=0.5 flt_env=0.2 flt_d=0.12 flt_s=0.3 lfo_shape=Triangle lfo_sync=1/8T lfo_cutoff=0.5 amp_d=0.18 amp_s=0.4 amp_r=0.05 drive_type=Fuzz drive=0.35 low_keep=0.8 punch=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4",
  ["X", "xr2s3", ".", "x", "Xg5", "_", "xp70", ".", "Xr3s2", ".", "x", "xr2s1", "Xg4", "_", "xp60", "xr4s3"],
  "arp_stutter=0.1 arp_accent=0.5")

# ======================================================================== PUMP CHORDS (12)
C = "Pump Chords"

P("Sidechain Sunrise", C, "Big supersaw chord that breathes with every beat. Hold any minor or major triad.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.45 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 cutoff=3200 reso=0.1 flt_env=0.1 flt_d=0.4 flt_s=0.6 amp_a=0.01 amp_d=0.5 amp_s=0.8 amp_r=0.3 chorus=0.3 reverb=0.35 reverb_size=0.8 width=1.6 glue=0.3",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.0",
  S("X x x x X x x x X x x x X x x x"),
  "pump_depth=0.85 pump_rate=1/4 pump_curve=Pump")

P("Trance Gate Pad", C, "Fast 1/16 pump on a pad chord: the trance gate stutter without any ratchets.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.4 osc2_wave=Square osc2_level=0.25 cutoff=2400 reso=0.15 flt_env=0 amp_a=0.02 amp_d=0.4 amp_s=0.9 amp_r=0.25 chorus=0.35 reverb=0.4 reverb_size=0.85 width=1.6",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=1.2 arp_scale=Minor",
  S("X x x x x x x x X x x x x x x x"),
  "pump_depth=0.7 pump_rate=1/16 pump_curve=Snap")

P("Big Room Rise", C, "Eighth-note pumping stabs, loud drop-style chords with a hard snap on every beat.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.5 osc2_wave=Saw osc2_semi=12 osc2_level=0.3 sub_level=0.3 cutoff=4200 reso=0.1 flt_env=0.2 flt_d=0.2 flt_s=0.5 amp_a=0.005 amp_d=0.3 amp_s=0.6 amp_r=0.12 drive_type=Soft drive=0.2 punch=0.4 glue=0.4 width=1.5 reverb=0.2",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.55 arp_swing=0.1",
  S("X . x . X . x . X . x . Xg2 . x ."),
  "pump_depth=0.6 pump_rate=1/4 pump_curve=Snap arp_strum=0.12")

P("Future Bass Swell", C, "Wide saw chords with a breathing pump, half-time swell. Hold a sus2 or maj7 chord.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.6 osc2_wave=Saw osc2_fine=-10 osc2_level=0.5 cutoff=1800 reso=0.2 flt_env=0.4 flt_d=0.5 flt_s=0.4 flt_vel=0.3 amp_a=0.02 amp_d=0.6 amp_s=0.7 amp_r=0.3 chorus=0.4 reverb=0.4 reverb_size=0.8 width=1.8 delay=0.2 delay_time=1/8D",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.3",
  S("X . . . x . . . Xg4 . . . x . . ."),
  "pump_depth=0.8 pump_rate=1/8 pump_curve=Breathe arp_strum=0.25")

P("Deep House Breather", C, "Warm Rhodes-style chords over a slow pump with a swung 8th stab. Hold a 7th chord.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.35 osc2_fine=7 cutoff=2500 flt_env=0.2 flt_d=0.3 flt_s=0.3 amp_d=0.6 amp_s=0.3 amp_r=0.25 chorus=0.5 chorus_rate=0.4 reverb=0.3 delay=0.2 delay_time=1/8D tone=0.1 drift=0.3",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.7 arp_swing=0.35 arp_scale=Dorian",
  S("X . . x . . x . X . . . x . . x"),
  "pump_depth=0.5 pump_rate=1/4 pump_curve=Pump arp_human=0.25 arp_strum=0.2")

P("Lo-Fi Duck Keys", C, "Dusty detuned keys that duck on the beat, a tape-wobbled lo-fi hip-hop loop.",
  "osc1_wave=Triangle osc1_unison=2 osc1_detune=0.2 osc2_wave=Square osc2_shape=0.4 osc2_level=0.2 noise=0.06 flt_type=LP_12 cutoff=1800 reso=0.1 flt_env=0.15 flt_d=0.3 flt_s=0.4 amp_d=0.5 amp_s=0.3 amp_r=0.25 drive_type=Crush drive=0.1 tone=-0.35 eq_high=-3 chorus=0.5 chorus_rate=0.25 drift=0.7 reverb=0.3",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.75 arp_swing=0.4 arp_scale=Dorian",
  S("X . . x . . . x X . . . x . x ."),
  "pump_depth=0.45 pump_rate=1/4 pump_curve=Breathe arp_human=0.45 arp_strum=0.3")

P("Progressive Wall", C, "Rolling arped saw wall under a heavy pump: a progressive-house build. Up mode, 3 octaves.",
  "osc1_wave=Saw osc1_unison=5 osc1_detune=0.3 osc2_wave=Saw osc2_oct=1 osc2_level=0.25 cutoff=1800 reso=0.2 flt_env=0.35 flt_d=0.2 flt_s=0.2 amp_d=0.25 amp_s=0.4 amp_r=0.1 chorus=0.2 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.3 width=1.5",
  "arp_mode=Up arp_rate=1/16 arp_oct=3 arp_gate=0.6 arp_scale=Minor",
  S("x x x x X x x x x x x x X x x x"),
  "pump_depth=0.65 pump_rate=1/4 pump_curve=Pump arp_accent=0.4")

P("Tidal Pluck Pump", C, "Plucked arp that ducks hard on 8ths: a bouncy, pulsing 4-bar loop. Mixolydian flavour.",
  "osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Saw osc2_level=0.4 cutoff=1500 reso=0.3 flt_env=0.55 flt_d=0.15 flt_s=0.1 amp_d=0.3 amp_s=0.1 amp_r=0.12 chorus=0.2 delay=0.25 delay_time=1/8D reverb=0.25 width=1.3",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Mixolydian",
  S("X x o x X x o x X x o x X x o x"),
  "pump_depth=0.55 pump_rate=1/8 pump_curve=Snap arp_accent=0.35")

P("Slow Tide Organ", C, "Long organ-ish chord at one chord per bar-half, the pump alone makes the groove. Soft and wide.",
  "osc1_wave=Square osc1_shape=0.5 osc2_wave=Sine osc2_oct=1 osc2_level=0.4 osc2_fine=5 sub_level=0.2 flt_type=LP_12 cutoff=2200 flt_env=0 amp_a=0.03 amp_d=0.5 amp_s=0.9 amp_r=0.4 chorus=0.5 chorus_rate=0.3 reverb=0.4 reverb_size=0.9 width=1.7 drift=0.3",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.5 arp_steps=8",
  S("X _ x _ X _ x _"),
  "pump_depth=0.9 pump_rate=1/8 pump_curve=Breathe")

P("Pumping Fifths Bounce", C, "Bass and chord alternating under a deep pump: a big-room bass-chord seesaw.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.35 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.4 cutoff=2000 reso=0.15 flt_env=0.3 flt_d=0.2 flt_s=0.4 amp_a=0.005 amp_d=0.3 amp_s=0.6 amp_r=0.1 drive_type=Tube drive=0.25 low_keep=0.7 punch=0.35 glue=0.35 width=1.4",
  "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.6 arp_steps=8",
  S("X x X x X x Xg2 x"),
  "arp_chunk=Bass_+_Chords arp_accent=0.4 pump_depth=0.7 pump_rate=1/4 pump_curve=Pump")

P("Glass Ladder Pump", C, "Bell-like FM arp on a Lydian scale: a shimmering ladder that pulses with the beat.",
  "osc1_wave=FM osc1_shape=0.35 fm_ratio=4:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.4 cutoff=7000 flt_env=0.1 amp_d=0.55 amp_s=0.1 amp_r=0.35 chorus=0.3 delay=0.35 delay_time=1/8D delay_fb=0.45 reverb=0.4 reverb_size=0.85 width=1.6",
  "arp_mode=Stairs arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_scale=Lydian arp_key=F",
  S("X x x o x x o x X x x o x x o x"),
  "pump_depth=0.4 pump_rate=1/4 pump_curve=Breathe arp_accent=0.3")

P("Rolling Bass Pad Duck", C, "Mono rolling bass with a short pump per 16th: the bass dips like a sidechained rumble.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.55 sub_level=0.4 cutoff=450 reso=0.3 flt_env=0.3 flt_d=0.2 flt_s=0.4 amp_d=0.25 amp_s=0.8 amp_r=0.06 drive_type=Tube drive=0.3 low_keep=0.85 glue=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.85",
  S("X . x x . x x . X . x x . x x ."),
  "pump_depth=0.5 pump_rate=1/8 pump_curve=Snap")

# ======================================================================== TALKING STABS (10)
C = "Talking Stabs"

P("Robot Says Yeah", C, "A saw stab frozen on the E vowel with a short snap: robotic vocal stabs. Hold a minor chord.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_level=0.35 cutoff=3500 reso=0.2 flt_env=0.3 flt_d=0.1 flt_s=0 amp_d=0.16 amp_s=0 amp_r=0.07 drive_type=Soft drive=0.2 punch=0.4 reverb=0.2 delay=0.2 delay_time=1/8D",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.25",
  S("X . . x . . Xg2 . . x . x . . x ."),
  "vowel_mix=0.9 vowel_pos=0.25 arp_chunk=Chord_Hits")

P("Wah Wah Scan Stabs", C, "House stabs while the vowel slowly travels A to U over two bars. Let it run.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=4000 reso=0.2 flt_env=0.25 flt_d=0.15 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.08 chorus=0.2 reverb=0.25 width=1.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.35 arp_swing=0.2",
  S("X . x . . x . x Xg2 . x . . x . x"),
  "vowel_mix=0.85 vowel_pos=0.0 vowel_scan=0.8 arp_chunk=Chord_Hits arp_strum=0.15")

P("Open Mouth Bass", C, "Bass with an O-vowel growl: octave bounce hits that sound like a mouth opening. Mono-ish low notes.",
  "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.6 sub_level=0.35 cutoff=1800 reso=0.3 flt_env=0.45 flt_d=0.12 flt_s=0.2 amp_d=0.18 amp_s=0.3 amp_r=0.05 drive_type=Hard drive=0.35 low_keep=0.8 punch=0.45 flt_vel=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4",
  S("X . x x . x Xg2 . X . x x . x x ."),
  "vowel_mix=0.7 vowel_pos=0.75 arp_chunk=Octave_Bounce arp_accent=0.4")

P("Choir Pluck Talk", C, "A plucked arp whose vowel drifts slowly from I toward A: a plucked, sung phrase.",
  "osc1_wave=Pulse osc1_shape=0.4 osc2_wave=SuperSaw osc2_level=0.35 osc2_detune=0.25 cutoff=3000 reso=0.15 flt_env=0.3 flt_d=0.15 flt_s=0 amp_d=0.28 amp_s=0 amp_r=0.15 chorus=0.3 reverb=0.35 delay=0.25 delay_time=1/8D width=1.4",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_scale=Minor_Pentatonic",
  S("X x o x x o x . X x o x x o x ."),
  "vowel_mix=0.75 vowel_pos=0.5 vowel_scan=0.35")

P("Talking Techno Stab", C, "Dark techno chord stabs: tight, with the vowel sweeping across four bars of deep.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.4 cutoff=2000 reso=0.3 flt_env=0.35 flt_d=0.1 flt_s=0 amp_d=0.13 amp_s=0 amp_r=0.06 drive_type=Rectify drive=0.3 low_keep=0.6 punch=0.4 reverb=0.2 delay=0.25 delay_time=1/8D delay_fb=0.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.28",
  S("X . . x . . x . X . . x . x . ."),
  "vowel_mix=0.9 vowel_pos=0.25 vowel_scan=0.6 arp_chunk=Chord_Hits morph_bars=4_bars morph_curve=Sweep morph_cut=0.4")

P("Singing Saw Arp", C, "Eight-note arp with an A-to-E flutter: a sing-song electro arp. Hold a major chord.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 cutoff=3200 reso=0.25 flt_env=0.3 flt_d=0.12 flt_s=0.1 amp_d=0.22 amp_s=0.15 amp_r=0.1 chorus=0.25 reverb=0.25 delay=0.25 delay_time=1/8D",
  "arp_mode=Roll arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Major",
  S("X x x x X x x x x x X x x x X x"),
  "vowel_mix=0.7 vowel_pos=0.1 vowel_scan=0.25 arp_accent=0.35")

P("Alien Mouth Hits", C, "Power hits with an I vowel, thin and nasal: robotic shouts. Hold a root and fifth.",
  "osc1_wave=Fold osc1_shape=0.5 osc2_wave=Saw osc2_level=0.5 cutoff=2800 reso=0.3 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.14 amp_s=0 amp_r=0.06 drive_type=Fold drive=0.3 low_keep=0.7 punch=0.5 pitch_env=5 pitch_decay=0.04 reverb=0.2",
  "arp_mode=Down arp_rate=1/8 arp_oct=1 arp_gate=0.3",
  S("X . x . Xg2 . xr2s2 . X . x . Xg3 xr3s3 . x"),
  "vowel_mix=0.95 vowel_pos=0.5 arp_chunk=Power_Hits arp_accent=0.5")

P("Mumble Rhodes", C, "Soft electric-piano arp mumbling between O and U: a lazy, soulful talkbox feel.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.35 osc2_fine=6 cutoff=3000 flt_env=0.2 flt_d=0.3 flt_s=0.2 amp_d=0.5 amp_s=0.1 amp_r=0.25 chorus=0.5 chorus_rate=0.4 reverb=0.35 drift=0.4 tone=0.05",
  "arp_mode=Hop arp_rate=1/8 arp_oct=1 arp_gate=0.6 arp_swing=0.3 arp_scale=Dorian",
  S("X x . x x . X x . x x . X x . x"),
  "vowel_mix=0.6 vowel_pos=0.9 vowel_scan=0.15 arp_human=0.35")

P("Vowel Weave Lead", C, "Weave mode alternates low and high notes while the vowel scans: a talking synth-lead sequence.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.3 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=3800 reso=0.2 flt_env=0.3 flt_d=0.12 flt_s=0.2 amp_d=0.2 amp_s=0.2 amp_r=0.1 chorus=0.2 reverb=0.3 delay=0.3 delay_time=1/8D delay_fb=0.4 width=1.3",
  "arp_mode=Weave arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_scale=Phrygian",
  S("X x x o X x x o X x x o Xg5 _ x x"),
  "vowel_mix=0.8 vowel_pos=0.25 vowel_scan=1.0 arp_accent=0.35")

P("Funk Mouth Skank", C, "Offbeat skank where chords say O and the bass drops in: a talkbox funk groove.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Pulse osc2_shape=0.35 osc2_oct=-1 osc2_level=0.45 cutoff=2600 reso=0.3 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.06 drive_type=Soft drive=0.25 low_keep=0.7 punch=0.35 chorus=0.15",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.25 arp_swing=0.25",
  S("X . x . X . x x . x . x Xg2 . x ."),
  "vowel_mix=0.85 vowel_pos=0.7 vowel_scan=0.2 arp_chunk=Offbeat_Skank arp_human=0.2")

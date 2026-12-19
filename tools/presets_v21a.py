import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P


def T(s, n=None):
    t = s.split()
    assert n is None or len(t) == n, (len(t), n, s)
    return t


# =====================================================================================================
# NEW MODES  (18): Thirds, Spiral, Shuffle, Octaves, Pyramid, Trill - three each, in different worlds
# =====================================================================================================
C = "New Modes"

# ---- THIRDS -------------------------------------------------------------------------------------
P("Skipstone Trance Pluck", C, "Hold an A minor 7th: thirds leap-frog up the chord, each note spelled through two octaves.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.14 osc1_level=0.7 osc2_wave=Square osc2_oct=1 osc2_level=0.25 sub_level=0.1 flt_type=LP_24 cutoff=1500 reso=0.28 "
  "flt_env=0.62 flt_d=0.13 flt_s=0 flt_vel=0.45 vel_sens=0.6 amp_d=0.2 amp_s=0 amp_r=0.07 punch=0.45 chorus=0.15 delay=0.3 delay_time=1/8D delay_fb=0.38 "
  "reverb=0.22 reverb_size=0.65 width=1.3",
  "arp_mode=Thirds arp_rate=1/16 arp_oct=2 arp_octmode=Per_Note arp_gate=0.42 arp_scale=Minor arp_key=A",
  T("X x o x x o x X x o x x X o x x"),
  "arp_accent=0.35 pump_depth=0.3 pump_rate=1/4 pump_curve=Snap")

P("Rhodes Leapfrog", C, "Hold a major 9th chord: every tone, then the one two above - a lilting, interlocking keys figure.",
  "osc1_wave=FM osc1_shape=0.2 fm_ratio=1:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.2 sub_level=0.1 flt_type=LP_12 cutoff=3000 reso=0.08 flt_env=0.22 flt_d=0.3 flt_s=0.1 "
  "flt_vel=0.5 vel_sens=0.75 amp_d=0.8 amp_s=0.1 amp_r=0.3 lfo_shape=Sine lfo_rate=4.2 lfo_amp=0.1 drive_type=Tube drive=0.14 chorus=0.5 chorus_rate=0.35 "
  "drift=0.25 delay=0.2 delay_time=1/8D delay_fb=0.3 reverb=0.33 reverb_size=0.7 width=1.2",
  "arp_mode=Thirds arp_rate=1/16 arp_oct=1 arp_gate=0.6 arp_swing=0.42",
  T("X . o x . o x . X o . x . o x o"),
  "arp_human=0.35 arp_accent=0.3")

P("Neon Mirage Lead", C, "Hold a minor 7th, two octaves: a wide chorused 80s lead that hops thirds and jumps register.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.22 osc1_level=0.65 osc2_wave=Pulse osc2_shape=0.4 osc2_fine=7 osc2_level=0.4 flt_type=LP_24 cutoff=2400 reso=0.18 "
  "flt_env=0.35 flt_d=0.35 flt_s=0.3 flt_vel=0.3 amp_a=0.004 amp_d=0.4 amp_s=0.55 amp_r=0.2 lfo_shape=Triangle lfo_rate=5.2 lfo_pitch=0.03 lfo_delay=0.6 "
  "chorus=0.6 chorus_rate=0.5 drive_type=Soft drive=0.18 delay=0.35 delay_time=1/4D delay_fb=0.42 reverb=0.4 reverb_size=0.8 width=1.5 drift=0.2",
  "arp_mode=Thirds arp_rate=1/8 arp_oct=2 arp_octmode=Rotate arp_gate=0.85 arp_scale=Dorian arp_key=F",
  T("X . x . _ . x o X . x . x . _ ."),
  "arp_human=0.2")

# ---- SPIRAL -------------------------------------------------------------------------------------
P("Glass Cathedral Spiral", C, "Hold a sus2 or sus4 chord, two octaves: bells circle out from the middle note and back.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=3:1 osc1_level=0.55 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 osc2_fine=4 flt_type=LP_12 cutoff=7500 flt_env=0.1 flt_d=0.6 "
  "amp_d=1.6 amp_s=0 amp_r=1.2 vel_sens=0.5 punch=0.2 chorus=0.35 chorus_rate=0.2 drift=0.3 delay=0.42 delay_time=1/4D delay_fb=0.5 reverb=0.58 reverb_size=0.95 width=1.6",
  "arp_mode=Spiral arp_rate=1/8T arp_oct=2 arp_octmode=Per_Note arp_gate=1.1 arp_steps=12 arp_scale=Lydian arp_key=E",
  T("X o x o x o X o x o x o"),
  "arp_human=0.3 morph_bars=8_bars morph_curve=Sweep morph_cut=0.3 morph_fx=0.3")

P("Acid Vortex", C, "Hold a root, fifth and octave: a squelching mono acid line spiralling around a pedal tone.",
  "voice_mode=Legato glide=0.05 osc1_wave=Saw osc1_level=0.8 osc2_wave=Square osc2_oct=-1 osc2_level=0.25 sub_level=0.2 flt_type=LP_24 cutoff=420 reso=0.72 "
  "flt_env=0.7 flt_d=0.2 flt_s=0.05 flt_vel=0.6 flt_drive=0.3 vel_sens=0.6 amp_d=0.3 amp_s=0.5 amp_r=0.05 drive_type=Hard drive=0.35 low_keep=0.7 punch=0.35 "
  "delay=0.22 delay_time=1/16D delay_fb=0.4 reverb=0.12",
  "arp_mode=Spiral arp_rate=1/16 arp_oct=2 arp_octmode=Pedal arp_gate=0.55 arp_scale=Phrygian arp_key=C",
  T("X x o x . x X x o x x . X o x x"),
  "arp_accent=0.55")

P("Sandstorm Oud", C, "Hold a harmonic-minor triad plus 7th: a fast plucked oud-like swirl that circles its centre tone.",
  "osc1_wave=Pulse osc1_shape=0.22 osc1_level=0.65 osc2_wave=Triangle osc2_oct=1 osc2_level=0.35 osc2_fine=-6 flt_type=Band cutoff=1900 reso=0.3 flt_env=0.4 flt_d=0.12 "
  "flt_s=0 vel_sens=0.7 amp_d=0.32 amp_s=0 amp_r=0.2 pitch_env=2 pitch_decay=0.03 punch=0.4 drive_type=Tube drive=0.2 delay=0.28 delay_time=1/8 delay_fb=0.4 "
  "reverb=0.3 reverb_size=0.75 width=1.3 tone=0.1",
  "arp_mode=Spiral arp_rate=1/16T arp_oct=1 arp_gate=0.5 arp_scale=Harmonic_Minor arp_key=D",
  T("Xg0 xg2 x o xg2 x Xg0 x xr2s2 o x xg2 Xg0 x o x"),
  "arp_human=0.3 arp_accent=0.4")

# ---- SHUFFLE ------------------------------------------------------------------------------------
P("Scrambled Marimba Maze", C, "Hold a 4-note cluster: the same tangled order returns every bar, so you can learn the maze.",
  "osc1_wave=Sine osc1_level=0.8 osc2_wave=Triangle osc2_oct=1 osc2_level=0.28 noise=0.02 flt_type=LP_12 cutoff=5200 flt_env=0.3 flt_d=0.1 flt_s=0 flt_vel=0.3 "
  "amp_d=0.3 amp_s=0 amp_r=0.2 punch=0.45 pitch_env=3 pitch_decay=0.02 drive_type=Tube drive=0.1 delay=0.26 delay_time=1/16D delay_fb=0.4 reverb=0.3 reverb_size=0.6 width=1.2",
  "arp_mode=Shuffle arp_rate=1/16 arp_oct=2 arp_octmode=Rotate arp_gate=0.4 arp_swing=0.28 arp_scale=Major_Pentatonic arp_key=G",
  T("X o x x . o xr2s2 . X o . x o x . xr3s3"),
  "arp_human=0.2")

P("Dub Chord Scramble", C, "Hold a minor 9th: a sparse, lopsided shuffle of stabs that falls into long echo tails.",
  "osc1_wave=Saw osc1_level=0.6 osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.45 osc2_fine=-5 flt_type=Band cutoff=1250 reso=0.35 flt_env=0.45 flt_d=0.22 flt_s=0 "
  "vel_sens=0.7 amp_d=0.22 amp_s=0 amp_r=0.12 drive_type=Soft drive=0.15 chorus=0.2 delay=0.5 delay_time=1/4D delay_fb=0.55 reverb=0.35 reverb_size=0.8 eq_low=-4 width=1.3",
  "arp_mode=Shuffle arp_rate=1/8 arp_oct=1 arp_gate=0.3 arp_swing=0.12",
  T("X . . x . o . X . . x . . . o ."),
  "arp_human=0.4")

P("Broken Keys Roulette", C, "Hold a minor triad plus 9th: bright keys fall in a scrambled but repeating order, breakbeat-style.",
  "osc1_wave=Pulse osc1_shape=0.35 osc1_level=0.7 osc2_wave=Saw osc2_level=0.3 osc2_oct=1 flt_type=LP_24 cutoff=2600 reso=0.22 flt_env=0.55 flt_d=0.1 flt_s=0 flt_vel=0.5 "
  "vel_sens=0.7 amp_d=0.15 amp_s=0 amp_r=0.06 drive_type=Crush drive=0.18 low_keep=0.8 punch=0.5 glue=0.3 chorus=0.12 delay=0.18 delay_time=1/16D delay_fb=0.3 reverb=0.18 width=1.1",
  "arp_mode=Shuffle arp_rate=1/16 arp_oct=1 arp_gate=0.33 arp_swing=0.34 arp_scale=Minor arp_key=E",
  T("X . o x . x . X o . x Xg1 . o x ."),
  "arp_accent=0.5 arp_human=0.15")

# ---- OCTAVES ------------------------------------------------------------------------------------
P("Octave Disco Machine", C, "Hold a root and fifth: every note jumps its octave, the bouncing Moroder-style bass.",
  "voice_mode=Poly osc1_wave=Saw osc1_level=0.65 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.25 flt_type=LP_24 cutoff=900 reso=0.2 flt_env=0.45 flt_d=0.12 flt_s=0 "
  "flt_vel=0.5 vel_sens=0.6 amp_d=0.18 amp_s=0.1 amp_r=0.05 drive_type=Tube drive=0.22 low_keep=0.8 punch=0.5 glue=0.3 chorus=0.1 reverb=0.1",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.08",
  T("X x o x X x o x X x o x X x o x"),
  "arp_accent=0.45")

P("Hardstyle Octave Rumble", C, "Hold one low note: fuzzed octave pairs kick through a pitch thump, rumbling under a 4x4.",
  "voice_mode=Mono osc1_wave=Saw osc1_unison=2 osc1_detune=0.1 osc1_level=0.7 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.45 flt_type=LP_24 cutoff=560 reso=0.3 "
  "flt_env=0.5 flt_d=0.16 flt_s=0.1 flt_vel=0.5 amp_d=0.24 amp_s=0.2 amp_r=0.05 pitch_env=12 pitch_decay=0.05 drive_type=Fuzz drive=0.55 low_keep=0.85 punch=0.6 glue=0.4 reverb=0.08",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=1 arp_gate=0.62",
  T("Xg5 . xg2 x Xg5 . xg2 x Xg5 . xg2 x Xg5 . xr2 x"),
  "arp_accent=0.6")

P("Halftime 808 Octaves", C, "Hold a minor triad: a sine 808 that pairs each note with its octave, slow and heavy with hat-style rolls.",
  "voice_mode=Mono glide=0.03 osc1_wave=Sine osc1_level=0.85 osc2_wave=Triangle osc2_level=0.2 osc2_oct=1 sub_level=0.4 flt_type=LP_12 cutoff=1400 reso=0.1 flt_env=0.2 flt_d=0.3 "
  "amp_d=0.9 amp_s=0.35 amp_r=0.2 pitch_env=7 pitch_decay=0.04 drive_type=Tube drive=0.3 low_keep=0.8 punch=0.5 glue=0.3 reverb=0.1 width=0.9",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=2 arp_octmode=Pedal arp_gate=0.9 arp_scale=Minor arp_key=F#",
  T("Xg7 _ _ _ . . xr4s1 . o . . . xg6 _ _ ."),
  "arp_human=0.15")

# ---- PYRAMID ------------------------------------------------------------------------------------
P("Aurora Pyramid Pad", C, "Hold a major 7th: each phrase grows one note longer, a pad that builds before dissolving.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.28 osc1_level=0.55 osc2_wave=Triangle osc2_level=0.4 osc2_oct=-1 flt_type=LP_24 cutoff=1700 reso=0.12 flt_env=0.3 "
  "flt_a=0.15 flt_d=0.9 flt_s=0.3 amp_a=0.08 amp_d=1.0 amp_s=0.5 amp_r=0.9 chorus=0.5 chorus_rate=0.18 drift=0.3 delay=0.3 delay_time=1/4D delay_fb=0.42 reverb=0.55 reverb_size=0.95 width=1.7",
  "arp_mode=Pyramid arp_rate=1/8 arp_oct=1 arp_gate=1.2 arp_scale=Major arp_key=D",
  T("X . . x . . x . . x o . . x . ."),
  "arp_human=0.3 morph_bars=16_bars morph_curve=Sweep morph_cut=0.35")

P("Future Staircase", C, "Hold a major triad plus 9th, two octaves: glittering supersaw runs that grow, ducking on the beat.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.4 osc1_level=0.7 osc2_wave=Saw osc2_oct=1 osc2_level=0.25 osc2_fine=9 flt_type=LP_24 cutoff=3600 reso=0.15 flt_env=0.3 "
  "flt_d=0.15 flt_s=0.1 flt_vel=0.4 amp_d=0.22 amp_s=0.2 amp_r=0.1 chorus=0.3 drive_type=Soft drive=0.15 delay=0.25 delay_time=1/8D delay_fb=0.4 reverb=0.35 reverb_size=0.75 width=1.8",
  "arp_mode=Pyramid arp_rate=1/16 arp_oct=2 arp_octmode=Per_Note arp_gate=0.5 arp_scale=Major arp_key=A",
  T("X x x o x x o x X x o x x o x x"),
  "arp_accent=0.4 pump_depth=0.55 pump_rate=1/4 pump_curve=Pump")

P("Titan Rising Pyramid", C, "Hold a low minor chord: brass-like stacks grow phrase by phrase while the filter opens over 8 bars.",
  "osc1_wave=Saw osc1_unison=4 osc1_detune=0.2 osc1_level=0.65 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.2 flt_type=LP_24 cutoff=500 reso=0.15 flt_env=0.4 flt_a=0.04 "
  "flt_d=0.4 flt_s=0.3 vel_sens=0.6 amp_a=0.01 amp_d=0.35 amp_s=0.5 amp_r=0.25 drive_type=Soft drive=0.25 low_keep=0.8 punch=0.4 glue=0.3 reverb=0.4 reverb_size=0.85 width=1.4",
  "arp_mode=Pyramid arp_rate=1/16 arp_oct=2 arp_gate=0.78 arp_scale=Minor arp_key=C",
  T("X x o x x o x x X x o x x x o x"),
  "arp_accent=0.35 morph_bars=8_bars morph_curve=Ramp morph_cut=0.55 morph_drive=0.3")

# ---- TRILL --------------------------------------------------------------------------------------
P("Baroque Harpsichord Trill", C, "Hold a harmonic-minor triad: quick neighbour-note trills climb through the chord, plucked and dry.",
  "osc1_wave=Pulse osc1_shape=0.15 osc1_level=0.6 osc2_wave=Saw osc2_oct=1 osc2_level=0.35 noise=0.03 flt_type=High cutoff=500 reso=0.1 flt_env=0.25 flt_d=0.08 flt_s=0 flt_vel=0.4 "
  "vel_sens=0.6 amp_d=0.2 amp_s=0 amp_r=0.08 punch=0.5 drive_type=Tube drive=0.1 eq_low=-3 reverb=0.28 reverb_size=0.6 width=1.1",
  "arp_mode=Trill arp_rate=1/32 arp_oct=1 arp_gate=0.55 arp_scale=Harmonic_Minor arp_key=G",
  T("X x x x o x x x X x x x o x x x"),
  "arp_accent=0.3")

P("Trance Flutter", C, "Hold a minor 7th, two octaves: fluttering supersaw trills that hop octaves for a rushing uplift.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.32 osc1_level=0.7 osc2_wave=Square osc2_level=0.2 osc2_oct=1 flt_type=LP_24 cutoff=2400 reso=0.2 flt_env=0.4 flt_d=0.18 "
  "flt_s=0.2 flt_vel=0.4 amp_d=0.16 amp_s=0.3 amp_r=0.1 chorus=0.2 delay=0.3 delay_time=1/16D delay_fb=0.4 reverb=0.3 reverb_size=0.7 width=1.6",
  "arp_mode=Trill arp_rate=1/16 arp_oct=2 arp_octmode=Rotate arp_gate=0.6 arp_scale=Minor arp_key=B",
  T("X x x x o x x x X x x x o x x xr2s1"),
  "arp_accent=0.4 pump_depth=0.35 pump_rate=1/8 pump_curve=Snap")

P("Lofi Wobble Trill", C, "Hold a major 7th: a drunk, tape-warped keys wobble that trills in triplets over a loose swing.",
  "osc1_wave=Triangle osc1_level=0.7 osc2_wave=FM osc2_shape=0.2 fm_ratio=2:1 osc2_level=0.25 noise=0.05 flt_type=LP_12 cutoff=1700 reso=0.1 flt_env=0.15 flt_d=0.3 flt_s=0.1 "
  "amp_d=0.5 amp_s=0.1 amp_r=0.3 lfo_shape=Sine lfo_rate=0.8 lfo_pitch=0.12 drift=0.6 chorus=0.5 chorus_rate=0.3 drive_type=Crush drive=0.12 tone=-0.4 eq_high=-6 "
  "delay=0.25 delay_time=1/8D delay_fb=0.35 reverb=0.35 width=1.1",
  "arp_mode=Trill arp_rate=1/8T arp_oct=1 arp_gate=0.7 arp_swing=0.5 arp_steps=12 arp_scale=Major arp_key=A#",
  T("X o x o x . X o x . x o"),
  "arp_human=0.55")

# =====================================================================================================
# EVOLVING ARPS  (12)
# =====================================================================================================
C = "Evolving Arps"

P("Drifting Glassline", C, "Hold a sus chord and leave it: nine steps that slowly rearrange, never quite the same twice.",
  "osc1_wave=FM osc1_shape=0.25 fm_ratio=2:1 osc1_level=0.55 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 flt_type=LP_12 cutoff=6000 flt_env=0.1 flt_d=0.5 amp_d=1.1 amp_s=0 amp_r=0.9 "
  "vel_sens=0.5 chorus=0.3 drift=0.35 delay=0.4 delay_time=1/8D delay_fb=0.5 reverb=0.55 reverb_size=0.95 width=1.6",
  "arp_mode=Up arp_rate=1/8 arp_oct=2 arp_gate=0.9 arp_steps=9 arp_scale=Lydian arp_key=C arp_mutate=0.25",
  T("X o x . x o . x o", 9),
  "arp_human=0.3")

P("Tidal Reversal", C, "Hold a minor chord: the run climbs two bars, then falls two bars, over a swelling string-brass bed.",
  "osc1_wave=SuperSaw osc1_unison=4 osc1_detune=0.25 osc1_level=0.6 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 flt_type=LP_24 cutoff=900 reso=0.12 flt_env=0.35 flt_a=0.12 "
  "flt_d=0.8 flt_s=0.4 amp_a=0.03 amp_d=0.6 amp_s=0.55 amp_r=0.5 chorus=0.4 reverb=0.5 reverb_size=0.9 width=1.5 drift=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.85 arp_scale=Minor arp_key=D arp_flip=2_bars",
  T("X x o x x o x x X x o x x o x x"),
  "arp_accent=0.3 morph_bars=8_bars morph_curve=Sweep morph_cut=0.4 morph_fx=0.3")

P("Seven Moons Mutate", C, "Hold a Phrygian minor chord: a 7-step rolling psy line whose note order keeps drifting.",
  "voice_mode=Mono glide=0.02 osc1_wave=Saw osc1_level=0.75 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 sub_level=0.3 flt_type=LP_24 cutoff=640 reso=0.5 flt_env=0.55 flt_d=0.11 flt_s=0 "
  "flt_vel=0.5 amp_d=0.18 amp_s=0.2 amp_r=0.04 drive_type=Hard drive=0.35 low_keep=0.75 punch=0.35 delay=0.22 delay_time=1/16D delay_fb=0.35 reverb=0.15",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_octmode=Rotate arp_gate=0.5 arp_steps=7 arp_scale=Phrygian arp_key=F#",
  T("X x o x x X o", 7),
  "arp_mutate=0.5 arp_jump=0.15 arp_accent=0.5")

P("Hypnosis Eleven", C, "Hold a minor triad: eleven hits euclid-spread across a mutating acid square, techno that never settles.",
  "voice_mode=Legato glide=0.04 osc1_wave=Square osc1_level=0.7 osc2_wave=Saw osc2_fine=-8 osc2_level=0.4 sub_level=0.2 flt_type=LP_24 cutoff=520 reso=0.6 flt_env=0.6 flt_d=0.15 "
  "flt_s=0 flt_vel=0.55 flt_drive=0.3 amp_d=0.2 amp_s=0.3 amp_r=0.05 drive_type=Fold drive=0.3 low_keep=0.75 punch=0.4 glue=0.35 delay=0.2 delay_time=1/8D delay_fb=0.4 reverb=0.12",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Phrygian arp_key=A arp_euclid=11 arp_rotate=2 arp_mutate=0.3",
  "XxxoxxXxxoxxXoxx",
  "arp_stutter=0.1 arp_accent=0.6")

P("Ocean Floor Breathing", C, "Hold a wide 9th chord: a pad-arp that reverses direction every four bars and breathes slowly.",
  "osc1_wave=SuperSaw osc1_unison=6 osc1_detune=0.3 osc1_level=0.5 osc2_wave=Sine osc2_oct=-1 osc2_level=0.45 flt_type=LP_12 cutoff=1100 reso=0.1 flt_env=0.2 flt_a=0.4 flt_d=1.5 flt_s=0.4 "
  "amp_a=0.5 amp_d=1.5 amp_s=0.6 amp_r=1.8 lfo_shape=Sine lfo_rate=0.12 lfo_cutoff=0.25 chorus=0.5 chorus_rate=0.15 drift=0.4 reverb=0.58 reverb_size=1.0 width=1.8",
  "arp_mode=Up arp_rate=1/8D arp_oct=2 arp_gate=1.5 arp_flip=4_bars arp_scale=Dorian arp_key=G",
  T("X . . x . . . x . o . . x . . ."),
  "arp_human=0.4 morph_bars=16_bars morph_curve=Sweep morph_cut=0.4 morph_fx=0.4")

P("Mutant Music Box", C, "Hold any four notes: a thirteen-step music box whose tune twists further the longer you play.",
  "osc1_wave=FM osc1_shape=0.4 fm_ratio=5:1 osc1_level=0.5 osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 flt_type=LP_12 cutoff=8500 flt_env=0 amp_d=0.45 amp_s=0 amp_r=0.5 vel_sens=0.5 "
  "pitch_env=2 pitch_decay=0.015 noise=0.01 drift=0.2 delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.45 reverb_size=0.85 width=1.4",
  "arp_mode=Up/Down arp_rate=1/16T arp_oct=1 arp_gate=0.5 arp_steps=13 arp_scale=Major_Pentatonic arp_key=E arp_mutate=0.7",
  T("X o x o x x o x . x o x o", 13),
  "arp_human=0.2")

P("Orbit Hopper", C, "Hold a triad or 7th: Weave hops between low and high halves, 15 steps, an octave leap every so often.",
  "osc1_wave=Pulse osc1_shape=0.3 osc1_level=0.65 osc2_wave=Saw osc2_oct=1 osc2_level=0.3 flt_type=LP_24 cutoff=1800 reso=0.3 flt_env=0.5 flt_d=0.13 flt_s=0 flt_vel=0.4 "
  "amp_d=0.2 amp_s=0 amp_r=0.08 drive_type=Tube drive=0.15 punch=0.4 chorus=0.2 delay=0.3 delay_time=1/16D delay_fb=0.4 reverb=0.25 width=1.3",
  "arp_mode=Weave arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_steps=15 arp_swing=0.2 arp_scale=Minor_Pentatonic arp_key=C arp_jump=0.35 arp_flip=1_bar",
  T("X o x . x o x X . x o x . x o", 15),
  "arp_accent=0.4")

P("Stutter Tide Pluck", C, "Hold a Dorian 7th: Cascade runs fall in triplets, occasionally stuttering and re-ordering themselves.",
  "osc1_wave=Triangle osc1_level=0.7 osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.35 osc2_oct=1 flt_type=LP_24 cutoff=2800 reso=0.18 flt_env=0.45 flt_d=0.12 flt_s=0 flt_vel=0.5 "
  "vel_sens=0.7 amp_d=0.28 amp_s=0 amp_r=0.2 punch=0.4 drive_type=Soft drive=0.1 chorus=0.25 delay=0.35 delay_time=1/8D delay_fb=0.45 reverb=0.35 width=1.3",
  "arp_mode=Cascade arp_rate=1/8T arp_oct=1 arp_gate=0.55 arp_swing=0.15 arp_steps=12 arp_scale=Dorian arp_key=A arp_stutter=0.3 arp_mutate=0.2",
  T("X x o x o x X o x x o x"),
  "arp_human=0.25")

P("Ghost Signal Relay", C, "Hold a minor chord: five euclid pings rotate through dotted 16ths, with the order drifting in the echoes.",
  "osc1_wave=Sine osc1_level=0.75 osc2_wave=FM osc2_shape=0.2 fm_ratio=3:1 osc2_level=0.25 flt_type=Band cutoff=3200 reso=0.25 flt_env=0.2 flt_d=0.3 amp_d=0.6 amp_s=0 amp_r=0.7 "
  "vel_sens=0.5 chorus=0.2 drift=0.4 delay=0.5 delay_time=1/8D delay_fb=0.55 reverb=0.5 reverb_size=0.95 width=1.7",
  "arp_mode=Down arp_rate=1/16D arp_oct=2 arp_gate=0.6 arp_scale=Minor_Pentatonic arp_key=B arp_euclid=5 arp_rotate=2 arp_mutate=0.4",
  "XxoxxXxoxxxXoxxx",
  "arp_human=0.35")

P("Siege Engine Climb", C, "Hold a low power chord: an eleven-step tension ostinato, reversing each bar as the drive swells.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.15 osc1_level=0.7 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.35 flt_type=LP_24 cutoff=450 reso=0.2 flt_env=0.4 flt_d=0.16 "
  "flt_s=0.05 flt_vel=0.5 amp_d=0.22 amp_s=0.2 amp_r=0.08 drive_type=Hard drive=0.3 low_keep=0.8 punch=0.5 glue=0.4 reverb=0.3 reverb_size=0.75 width=1.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_octmode=Pedal arp_gate=0.4 arp_steps=11 arp_scale=Harmonic_Minor arp_key=C arp_flip=1_bar arp_mutate=0.15",
  T("Xg1 x x o x Xg0 x o x x Xg2", 11),
  "arp_accent=0.6 morph_bars=8_bars morph_curve=Ramp morph_cut=0.5 morph_drive=0.5")

P("Five Step Mantra", C, "Hold a root, fifth and ninth: a five-step cycle against 4/4, evolving into new phrases at a trance pace.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.18 osc1_level=0.7 osc2_wave=Square osc2_oct=1 osc2_level=0.2 flt_type=LP_24 cutoff=1500 reso=0.3 flt_env=0.55 flt_d=0.14 flt_s=0 flt_vel=0.5 "
  "amp_d=0.18 amp_s=0.1 amp_r=0.08 punch=0.4 delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.3 reverb_size=0.75 width=1.5 drift=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_octmode=Per_Note arp_gate=0.5 arp_steps=5 arp_scale=Phrygian arp_key=E arp_mutate=0.45 arp_flip=4_bars",
  T("X x o x x", 5),
  "arp_accent=0.4")

P("Dream Weave Drift", C, "Hold a lush major 9th: thirteen steps of shimmering pluck that hop an octave and turn every 2 bars.",
  "osc1_wave=SuperSaw osc1_unison=4 osc1_detune=0.22 osc1_level=0.6 osc2_wave=Triangle osc2_oct=1 osc2_level=0.35 flt_type=LP_12 cutoff=3600 reso=0.15 flt_env=0.35 flt_d=0.3 flt_s=0.05 "
  "flt_vel=0.3 amp_d=0.45 amp_s=0.1 amp_r=0.5 chorus=0.45 chorus_rate=0.22 drift=0.3 delay=0.4 delay_time=1/4D delay_fb=0.45 reverb=0.5 reverb_size=0.9 width=1.7",
  "arp_mode=Roll arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_steps=13 arp_scale=Major arp_key=F arp_mutate=0.35 arp_jump=0.15 arp_flip=2_bars",
  T("X o x x o x . x o X x . x", 13),
  "arp_human=0.3 morph_bars=16_bars morph_curve=Sweep morph_cut=0.3 morph_reso=0.2")

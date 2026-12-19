import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P

def T(s):
    return s.split()

# ============================================================================ TRANCE (4)
TR = "Trance"

P("Pyramid Ascension", TR,
  "Hold an A minor triad: runs that grow longer each bar, turning round every two bars for the breakdown lift.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.55 osc2_wave=Saw osc2_oct=1 osc2_fine=7 osc2_level=0.35 sub_level=0.15 cutoff=1800 reso=0.22 "
  "flt_env=0.5 flt_d=0.22 flt_s=0.1 flt_vel=0.4 vel_sens=0.5 amp_d=0.28 amp_s=0.15 amp_r=0.18 chorus=0.3 delay=0.32 delay_time=1/8D delay_fb=0.42 "
  "reverb=0.4 reverb_size=0.75 width=1.4 punch=0.2",
  "arp_mode=Pyramid arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_flip=2_bars arp_scale=Minor arp_key=A",
  T("X o x x X o x x X o x x X o xr2s1 xr3s1"),
  "morph_bars=8_bars morph_curve=Ramp morph_cut=0.45 morph_fx=0.3 pump_depth=0.3 pump_rate=1/4 pump_curve=Breathe")

P("Trill Skyline", TR,
  "Hold a D minor chord: a tresillo supersaw lead that trills between neighbours, flipping and drifting slowly.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.4 osc2_wave=Square osc2_oct=1 osc2_level=0.2 cutoff=3400 reso=0.15 flt_env=0.35 flt_d=0.18 flt_s=0.25 "
  "flt_vel=0.3 vel_sens=0.45 amp_d=0.2 amp_s=0.35 amp_r=0.2 chorus=0.25 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.35 width=1.3 tone=0.15",
  "arp_mode=Trill arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_scale=Harmonic_Minor arp_key=D arp_mutate=0.12 arp_flip=4_bars",
  T("Xg4 o x Xg4 o x Xg4 o x Xg4 o x Xg4 o Xg4 o"))

P("Thirds Gate Choir", TR,
  "Hold a minor triad: skipping thirds in a 3-3-3-3-3-1 gate, a vowel O choir riding a hard sidechain pump.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.5 osc2_wave=Saw osc2_fine=-9 osc2_level=0.5 flt_type=LP_12 cutoff=2600 reso=0.18 flt_env=0.2 flt_d=0.12 "
  "flt_s=0.6 amp_a=0.004 amp_d=0.1 amp_s=0.85 amp_r=0.07 vel_sens=0.35 chorus=0.35 reverb=0.3 width=1.5",
  "arp_mode=Thirds arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor arp_key=F",
  T("X x . X x . X x . X x . X x . xr2s2"),
  "vowel_mix=0.3 vowel_pos=0.75 vowel_scan=0.4 pump_depth=0.55 pump_rate=1/4 pump_curve=Pump")

P("Pedal Roll Trance Bass", TR,
  "Hold a root plus its fifth: offbeat rolling bass with the low note returning between hits. The kick is yours.",
  "voice_mode=Mono glide=0.015 osc1_wave=Saw osc1_unison=2 osc1_detune=0.12 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.45 flt_type=LP_24 "
  "cutoff=520 reso=0.3 flt_env=0.45 flt_d=0.11 flt_s=0.1 flt_key=0.3 flt_vel=0.5 vel_sens=0.45 amp_d=0.14 amp_s=0.4 amp_r=0.05 drive_type=Tube drive=0.3 "
  "low_keep=0.85 punch=0.3 glue=0.25",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_octmode=Pedal arp_gate=0.42",
  T(". o x x . o x X . o x x . o x X"),
  "pump_depth=0.6 pump_rate=1/4 pump_curve=Snap")

# ============================================================================ PSY (4)
PS = "Psy"

P("Shuffle Gallop Bass", PS,
  "Hold an F and a C: a scrambled gallop bass that zaps downward on every hit. Phrygian, with random octave hops.",
  "voice_mode=Mono glide=0.01 osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.3 flt_type=LP_24 cutoff=420 reso=0.5 flt_env=0.75 "
  "flt_d=0.08 flt_s=0 flt_vel=0.5 vel_sens=0.4 amp_d=0.1 amp_s=0.3 amp_r=0.04 pitch_env=-12 pitch_decay=0.03 drive_type=Hard drive=0.4 low_keep=0.75 punch=0.35",
  "arp_mode=Shuffle arp_rate=1/16 arp_oct=2 arp_octmode=Rotate arp_gate=0.4 arp_scale=Phrygian arp_key=F arp_jump=0.1",
  T(". x x Xg2 . x o x . x x Xg2 . x xr2s2 x"),
  "pump_depth=0.45 pump_rate=1/4 pump_curve=Snap")

P("Spiral Acid Swarm", PS,
  "Hold an E minor 7th: a band-pass squelch spiralling out from the middle note, mutating and sample-and-holding.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.2 osc2_wave=Fold osc2_shape=0.45 osc2_oct=1 osc2_level=0.3 flt_type=Band cutoff=1400 reso=0.6 flt_env=0.45 "
  "flt_d=0.1 flt_s=0.2 flt_vel=0.5 vel_sens=0.5 lfo_shape=S&H lfo_sync=1/16 lfo_cutoff=0.25 amp_d=0.14 amp_s=0.25 amp_r=0.06 drive_type=Fold drive=0.3 "
  "delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.25",
  "arp_mode=Spiral arp_rate=1/16 arp_oct=3 arp_gate=0.5 arp_scale=Harmonic_Minor arp_key=E arp_mutate=0.35",
  T("x o x x o x X o x x o xp70 X o x xr2s1"),
  "morph_bars=4_bars morph_curve=Sweep morph_cut=0.4 morph_reso=0.2")

P("Goa Trill Twinkle", PS,
  "Hold a D minor triad: high FM bell trills climbing three octaves and turning every bar, with long echoes.",
  "osc1_wave=FM osc1_shape=0.4 fm_ratio=3:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=5200 reso=0.15 flt_env=0.3 flt_d=0.12 flt_s=0 vel_sens=0.55 "
  "amp_d=0.2 amp_s=0 amp_r=0.2 chorus=0.2 delay=0.4 delay_time=1/8D delay_fb=0.5 reverb=0.4 width=1.3 tone=0.2",
  "arp_mode=Trill arp_rate=1/16 arp_oct=3 arp_gate=0.35 arp_scale=Phrygian arp_key=D arp_flip=1_bar",
  T("X o x x o x x o X o x o xp80 x xr3s1 o"))

P("Forest Chant Octaves", PS,
  "Hold a G and a D: octave-doubled notes under a travelling vowel, thinned to eleven hits, slowly rearranging.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Pulse osc2_shape=0.35 osc2_level=0.4 sub_level=0.2 flt_type=LP_12 cutoff=1700 reso=0.35 flt_env=0.3 "
  "flt_d=0.16 flt_s=0.25 flt_vel=0.4 vel_sens=0.5 amp_d=0.2 amp_s=0.4 amp_r=0.1 drive_type=Tube drive=0.25 reverb=0.4 reverb_size=0.8 delay=0.25 "
  "delay_time=1/4D delay_fb=0.4 chorus=0.25",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=2 arp_gate=0.6 arp_euclid=11 arp_rotate=3 arp_mutate=0.3 arp_scale=Phrygian arp_key=G",
  T("Xg4 x o x Xg4 x x o X x o x Xg4 x o xr2s2"),
  "vowel_mix=0.65 vowel_pos=0.75 vowel_scan=0.6 arp_jump=0.12")

# ============================================================================ MELODIC TECHNO (4)
MT = "Melodic Techno"

P("Afterglow Spiral", MT,
  "Hold a D minor 7th: an inside-out spiral that reverses every four bars while the filter slowly lifts.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 sub_level=0.1 flt_type=LP_24 cutoff=1500 reso=0.25 flt_env=0.4 "
  "flt_d=0.2 flt_s=0.1 flt_vel=0.4 vel_sens=0.5 amp_d=0.25 amp_s=0.1 amp_r=0.2 chorus=0.2 delay=0.4 delay_time=1/8D delay_fb=0.45 reverb=0.5 reverb_size=0.85 "
  "width=1.3 drift=0.2",
  "arp_mode=Spiral arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor arp_key=D arp_flip=4_bars arp_human=0.2",
  T("Xg4 o x x o x x o x x o x o x X o"),
  "pump_depth=0.35 pump_rate=1/4 pump_curve=Breathe morph_bars=16_bars morph_curve=Ramp morph_cut=0.5")

P("Drop2 Offbeat Elegy", MT,
  "Hold a minor 9th: strummed drop-2 chord stabs in a long-short tresillo, ending on a wistful echo tail.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=1:1 osc2_wave=Saw osc2_unison=3 osc2_detune=0.2 osc2_level=0.45 flt_type=LP_12 cutoff=2800 reso=0.15 flt_env=0.35 "
  "flt_d=0.22 flt_s=0.05 vel_sens=0.5 flt_vel=0.3 amp_d=0.3 amp_s=0.05 amp_r=0.2 chorus=0.3 delay=0.38 delay_time=1/4D delay_fb=0.45 reverb=0.45 width=1.4",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.6 arp_voicing=Drop_2",
  T("Xg4 . . xg2 . Xg4 . . x . . xg2 . Xg2 . x"),
  "arp_chunk=Chord_Hits arp_strum=0.2 arp_human=0.25 pump_depth=0.3 pump_rate=1/4 pump_curve=Pump")

P("Pedal Tone Procession", MT,
  "Hold C and G: a low pedal note pulses between a slow melody while the filter breathes over eight bars.",
  "voice_mode=Legato glide=0.04 osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 sub_level=0.3 flt_type=LP_24 "
  "cutoff=700 reso=0.4 flt_env=0.5 flt_d=0.18 flt_s=0.15 flt_vel=0.5 vel_sens=0.5 amp_d=0.2 amp_s=0.4 amp_r=0.1 drive_type=Soft drive=0.25 low_keep=0.8 "
  "delay=0.25 delay_time=1/8D delay_fb=0.4 reverb=0.3 punch=0.25",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_octmode=Pedal arp_gate=0.6 arp_scale=Minor arp_key=C arp_mutate=0.1",
  T("Xg2 . x x . x Xg2 . x . x x . x X ."),
  "morph_bars=8_bars morph_curve=Sweep morph_cut=0.5 morph_reso=0.25 pump_depth=0.4 pump_rate=1/4 pump_curve=Pump")

P("Per-Note Lantern", MT,
  "Hold a G Dorian triad: each note rings through three octaves in turn, like lanterns along a long dark road.",
  "osc1_wave=Triangle osc2_wave=FM osc2_shape=0.25 fm_ratio=2:1 osc2_oct=1 osc2_level=0.35 sub_level=0.1 cutoff=3800 reso=0.1 flt_env=0.3 flt_d=0.25 "
  "flt_s=0 vel_sens=0.6 amp_a=0.002 amp_d=0.55 amp_s=0 amp_r=0.35 chorus=0.35 delay=0.45 delay_time=1/4D delay_fb=0.5 reverb=0.55 reverb_size=0.9 width=1.5",
  "arp_mode=Up arp_rate=1/8 arp_oct=3 arp_octmode=Per_Note arp_gate=0.9 arp_scale=Dorian arp_key=G arp_flip=2_bars",
  T("Xg4 . . x . . xg2 . Xg4 . . x . xg2 . o"),
  "arp_human=0.3 morph_bars=16_bars morph_curve=Sweep morph_cut=0.35 morph_fx=0.3")

# ============================================================================ BREAKS & DNB (3)
BD = "Breaks & DnB"

P("Reese Pedal Walker", BD,
  "Hold a low root and fifth: a fat detuned reese that steps away from its pedal note in a rolling two-step.",
  "voice_mode=Legato glide=0.05 osc1_wave=Saw osc1_unison=2 osc1_detune=0.3 osc2_wave=Saw osc2_fine=-18 osc2_level=0.8 sub_level=0.5 flt_type=LP_24 cutoff=650 "
  "reso=0.4 flt_env=0.2 flt_d=0.2 flt_s=0.4 lfo_shape=Saw lfo_sync=1/8T lfo_cutoff=0.4 amp_d=0.25 amp_s=0.7 amp_r=0.08 drive_type=Fuzz drive=0.35 "
  "low_keep=0.85 punch=0.3 glue=0.3 chorus=0.15",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_octmode=Pedal arp_gate=0.85 arp_stutter=0.1",
  T("Xg4 . . . . . xg2 . . . Xg4 . . xg2 . o"))

P("Amen Stab Chopper", BD,
  "Hold a minor 7th: chord stabs follow an amen-style break with ghost hits and random stutters. Pure jungle.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.5 osc2_oct=-1 noise=0.05 flt_type=LP_12 cutoff=1900 reso=0.3 "
  "flt_env=0.5 flt_d=0.1 flt_s=0 flt_vel=0.5 vel_sens=0.6 amp_d=0.14 amp_s=0 amp_r=0.06 drive_type=Tube drive=0.4 low_keep=0.7 punch=0.5 glue=0.35 "
  "delay=0.2 delay_time=1/8T delay_fb=0.35 reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.08",
  T("X . . xg1 X . . o . o X . X . xr3s3 ."),
  "arp_chunk=Chord_Hits arp_strum=0.12 arp_stutter=0.18 arp_accent=0.55 arp_human=0.15")

P("Liquid Rhodes Pyramid", BD,
  "Hold a minor 9th: soft electric-piano runs build note by note over a swung, broken liquid groove.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=1:1 osc2_wave=Sine osc2_level=0.5 cutoff=3600 reso=0.1 flt_env=0.25 flt_d=0.3 flt_s=0.1 vel_sens=0.65 flt_vel=0.3 "
  "amp_d=0.5 amp_s=0.05 amp_r=0.3 chorus=0.45 chorus_rate=0.4 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.4 width=1.4 drift=0.15",
  "arp_mode=Pyramid arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_swing=0.2 arp_scale=Dorian arp_key=A arp_human=0.3 arp_mutate=0.15",
  T("x . o x . x . x x . o . x . x o"))

# ============================================================================ TRAP & HALFTIME (3)
TH = "Trap & Halftime"

P("Bell Roll Trap", TH,
  "Hold a minor pentatonic triad: a scrambled FM bell line with hi-hat style ratchet rolls. Made for 140 bpm.",
  "osc1_wave=FM osc1_shape=0.5 fm_ratio=5:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=6000 reso=0.1 flt_env=0.2 flt_d=0.15 flt_s=0 vel_sens=0.6 "
  "amp_d=0.28 amp_s=0 amp_r=0.2 chorus=0.2 delay=0.3 delay_time=1/8T delay_fb=0.4 reverb=0.35 width=1.3 tone=0.15",
  "arp_mode=Shuffle arp_rate=1/8 arp_oct=2 arp_gate=0.5 arp_scale=Minor_Pentatonic arp_key=F# arp_mutate=0.15",
  T("Xg2 . . x . . xr3s1 . Xg2 . . x . xr4s3 . xr2s2"))

P("Sliding 808 Hearse", TH,
  "Hold one low note, or two for a slide: a long sine 808 with a kick click and tied glides under the snare.",
  "voice_mode=Legato glide=0.07 osc1_wave=Sine osc1_oct=-1 osc2_wave=Triangle osc2_oct=-1 osc2_level=0.25 sub_level=0.5 sub_wave=Sine pitch_env=14 "
  "pitch_decay=0.04 flt_type=LP_12 cutoff=700 reso=0.1 flt_env=0.2 flt_d=0.2 flt_s=0.5 amp_a=0.002 amp_d=0.6 amp_s=0.5 amp_r=0.12 drive_type=Tube drive=0.4 "
  "low_keep=0.85 punch=0.4 glue=0.3 eq_low=2",
  "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.9 arp_scale=Minor arp_key=F#",
  T("Xg5 . . . . . xg3-5 . Xg5 . . x-7 . . xg2+7 ."))

P("Dark Choir Halftime", TH,
  "Hold a minor triad: wide, spread chord pads with an O vowel, landing on the third beat in half-time.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.45 osc2_wave=Triangle osc2_oct=-1 osc2_level=0.4 flt_type=LP_12 cutoff=1500 reso=0.2 flt_env=0.15 flt_d=0.4 "
  "flt_s=0.5 amp_a=0.02 amp_d=0.5 amp_s=0.5 amp_r=0.3 chorus=0.4 reverb=0.5 reverb_size=0.85 width=1.6 delay=0.2 delay_time=1/4D delay_fb=0.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=1.0 arp_voicing=Spread",
  T("Xg5 . . . . . . . Xg4 . . . . . xg2 ."),
  "vowel_mix=0.55 vowel_pos=0.75 vowel_scan=0.25 pump_depth=0.35 pump_rate=1/4 pump_curve=Breathe arp_strum=0.3")

# ============================================================================ DUB & MINIMAL (3)
DM = "Dub & Minimal"

P("Echo Chamber Skank", DM,
  "Hold a minor 7th: offbeat drop-2 chord skanks thrown into a huge feedback echo, dub-techno style.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 osc2_wave=Square osc2_level=0.3 flt_type=LP_12 cutoff=1100 reso=0.3 flt_env=0.45 flt_d=0.3 flt_s=0.05 "
  "flt_vel=0.3 vel_sens=0.4 amp_d=0.28 amp_s=0.05 amp_r=0.15 chorus=0.3 chorus_rate=0.3 delay=0.5 delay_time=1/4D delay_fb=0.55 reverb=0.5 reverb_size=0.9 "
  "drive_type=Soft drive=0.15 low_keep=0.8 width=1.4",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.45 arp_voicing=Drop_2 arp_swing=0.12",
  T(". Xg2 . . . xg1 . . . Xg2 . . . . xg1 ."),
  "arp_chunk=Chord_Hits arp_strum=0.15")

P("Click Marimba in Seven", DM,
  "Hold two or three notes: octave-doubled marimba clicks looping in seven steps, drifting against the beat.",
  "osc1_wave=Sine osc2_wave=FM osc2_shape=0.3 fm_ratio=4:1 osc2_level=0.4 osc2_oct=1 noise=0.04 cutoff=4200 reso=0.12 flt_env=0.2 flt_d=0.08 flt_s=0 "
  "vel_sens=0.6 amp_d=0.13 amp_s=0 amp_r=0.1 pitch_env=3 pitch_decay=0.01 delay=0.35 delay_time=1/16D delay_fb=0.45 reverb=0.25 tone=0.1",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_steps=7 arp_scale=Minor_Pentatonic arp_key=A arp_mutate=0.2",
  T("X o x . xr2s2 o x"))

P("Basement Breath Sub", DM,
  "Hold a root and fifth: a slow, breathing sine sub that keeps returning to its pedal note, echoing underneath.",
  "voice_mode=Mono glide=0.03 osc1_wave=Sine osc1_oct=-1 osc2_wave=Triangle osc2_oct=-1 osc2_level=0.3 sub_level=0.5 flt_type=LP_24 cutoff=300 reso=0.2 "
  "flt_env=0.3 flt_d=0.3 flt_s=0.4 amp_a=0.004 amp_d=0.4 amp_s=0.6 amp_r=0.15 drive_type=Tube drive=0.2 low_keep=0.9 punch=0.3 delay=0.3 delay_time=1/4D "
  "delay_fb=0.5 reverb=0.35 reverb_size=0.8 lfo_shape=Sine lfo_sync=1/2 lfo_cutoff=0.25",
  "arp_mode=Down arp_rate=1/8 arp_oct=2 arp_octmode=Pedal arp_gate=0.9 arp_human=0.2",
  T("Xg5 . . . . . x . . . xg2 . . . . ."))

# ============================================================================ WAREHOUSE & RAVE (3)
WR = "Warehouse & Rave"

P("Mentasm Rolling Stabs", WR,
  "Hold a minor triad: fuzzed rave stabs with a downward scoop, each hit climbing to a new inversion.",
  "osc1_wave=Saw osc1_unison=5 osc1_detune=0.6 osc2_wave=Fold osc2_shape=0.6 osc2_fine=-10 osc2_level=0.5 cutoff=3600 reso=0.3 flt_env=0.35 flt_d=0.2 "
  "flt_s=0.3 flt_vel=0.4 vel_sens=0.5 amp_d=0.25 amp_s=0.4 amp_r=0.08 pitch_env=-12 pitch_decay=0.12 drive_type=Fuzz drive=0.4 low_keep=0.6 punch=0.35 "
  "chorus=0.2 reverb=0.2 width=1.4",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.6 arp_voicing=Rolling",
  T("Xg4 . . x . . Xg2 . . x . x . . X x"),
  "arp_chunk=Chord_Hits arp_strum=0.1 arp_accent=0.5")

P("Tin Drill Euclid", WR,
  "Hold two notes: a crushed, scrambled mono drill with octave jumps and stutters, thinned to eleven euclid hits.",
  "voice_mode=Mono osc1_wave=Square osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 sub_level=0.3 noise=0.1 flt_type=LP_24 cutoff=1500 reso=0.5 flt_env=0.6 flt_d=0.08 "
  "flt_s=0 flt_vel=0.6 vel_sens=0.5 amp_d=0.1 amp_s=0.2 amp_r=0.04 drive_type=Crush drive=0.5 low_keep=0.7 punch=0.5 glue=0.35 delay=0.2 delay_time=1/16D "
  "delay_fb=0.35 reverb=0.2",
  "arp_mode=Shuffle arp_rate=1/16 arp_oct=2 arp_gate=0.35 arp_euclid=11 arp_rotate=2 arp_stutter=0.3 arp_jump=0.2",
  T("X x x o X x o x X x x o X x xr3s3 o"),
  "pump_depth=0.4 pump_rate=1/8 pump_curve=Snap")

P("Nitro Pump Choir", WR,
  "Hold a minor 7th: wide offbeat chord stabs chopped by a fast 1/16 pump, with a roaming A vowel.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.7 osc2_wave=Saw osc2_oct=1 osc2_level=0.3 osc2_fine=9 flt_type=LP_12 cutoff=3200 reso=0.2 flt_env=0.2 "
  "flt_d=0.15 flt_s=0.6 amp_a=0.003 amp_d=0.15 amp_s=0.8 amp_r=0.06 drive_type=Hard drive=0.25 low_keep=0.75 chorus=0.3 reverb=0.25 width=1.6",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.7 arp_voicing=Spread",
  T(". . X . . . X . . . X . . . Xg4 xg1"),
  "vowel_mix=0.4 vowel_pos=0.0 vowel_scan=0.5 pump_depth=0.65 pump_rate=1/16 pump_curve=Snap")

# ============================================================================ MELODIC & AMBIENT (3)
MA = "Melodic & Ambient"

P("Glass Garden Drift", MA,
  "Hold a major 7th: glassy notes ring through every octave in turn while the order quietly rearranges itself.",
  "osc1_wave=Sine osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 osc2_fine=5 sub_level=0.1 cutoff=5000 reso=0.12 flt_env=0.2 flt_d=0.4 flt_s=0 amp_a=0.003 "
  "amp_d=0.7 amp_s=0 amp_r=0.5 chorus=0.4 chorus_rate=0.25 delay=0.45 delay_time=1/4D delay_fb=0.5 reverb=0.6 reverb_size=0.95 width=1.6 vel_sens=0.5 drift=0.3",
  "arp_mode=Up arp_rate=1/8 arp_oct=3 arp_octmode=Per_Note arp_gate=0.9 arp_scale=Lydian arp_key=E arp_mutate=0.45 arp_flip=4_bars arp_human=0.35",
  T("x . op60 . x . . o . xp80 . o x . . ."))

P("Spread Aurora Pad", MA,
  "Hold any open chord: a slow wide pad that blooms beat by beat, a faint vowel haze drifting over sixteen bars.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.4 osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 sub_level=0.2 flt_type=LP_12 cutoff=1800 reso=0.15 "
  "flt_env=0.25 flt_a=0.6 flt_d=1.2 flt_s=0.5 amp_a=0.6 amp_d=1.0 amp_s=0.8 amp_r=1.2 chorus=0.5 chorus_rate=0.2 reverb=0.6 reverb_size=1 width=1.8 "
  "delay=0.3 delay_time=1/2 delay_fb=0.4 drift=0.3",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.5 arp_steps=8 arp_voicing=Spread",
  T("X _ _ _ x _ _ ."),
  "vowel_mix=0.25 vowel_pos=0.25 vowel_scan=0.3 morph_bars=16_bars morph_curve=Sweep morph_cut=0.4 morph_fx=0.3 arp_strum=0.5")

P("Trill Music Box Lullaby", MA,
  "Hold a G major triad: a tiny music box trilling in waltz-like triplets, gently humanised, with a soft echo.",
  "osc1_wave=Triangle osc2_wave=FM osc2_shape=0.2 fm_ratio=4:1 osc2_oct=1 osc2_level=0.35 noise=0.02 cutoff=6000 reso=0.08 flt_env=0.2 flt_d=0.2 flt_s=0 "
  "vel_sens=0.6 amp_d=0.4 amp_s=0 amp_r=0.45 chorus=0.2 delay=0.4 delay_time=1/8D delay_fb=0.45 reverb=0.5 reverb_size=0.85 width=1.4 tone=0.2",
  "arp_mode=Trill arp_rate=1/8T arp_oct=2 arp_gate=0.6 arp_steps=12 arp_scale=Major_Pentatonic arp_key=G arp_human=0.3",
  T("X o x x o x Xg2 o x x o xr2s2"))

# ============================================================================ CHUNK PLUCK (3)
CP = "Chunk Pluck"

P("Marimba Pyramid Knock", CP,
  "Hold a major 7th: tight FM wood-block runs that grow bar by bar, with a bass knock on every accent.",
  "osc1_wave=FM osc1_shape=0.25 fm_ratio=4:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.4 sub_level=0.1 cutoff=5200 reso=0.12 flt_env=0.3 flt_d=0.1 flt_s=0 "
  "flt_vel=0.4 vel_sens=0.6 amp_d=0.16 amp_s=0 amp_r=0.08 pitch_env=5 pitch_decay=0.02 drive_type=Tube drive=0.3 low_keep=0.8 punch=0.5 glue=0.3 reverb=0.12",
  "arp_mode=Pyramid arp_rate=1/16 arp_oct=1 arp_gate=0.25",
  T("X x o x x o x . X x o x x . Xg3 xg1"),
  "arp_chunk=Bass_+_Arp arp_accent=0.6")

P("Kalimba Thirds Bounce", CP,
  "Hold a minor 7th: thumb-piano thirds with every other note dropped an octave, small and woody.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=2 osc2_level=0.35 noise=0.06 flt_type=LP_12 cutoff=4800 reso=0.1 flt_env=0.25 flt_d=0.12 flt_s=0 vel_sens=0.6 "
  "flt_vel=0.3 amp_d=0.22 amp_s=0 amp_r=0.12 pitch_env=3 pitch_decay=0.015 drive_type=Soft drive=0.2 low_keep=0.8 punch=0.4 glue=0.25 chorus=0.15 "
  "delay=0.2 delay_time=1/8D delay_fb=0.3 reverb=0.15",
  "arp_mode=Thirds arp_rate=1/8 arp_oct=2 arp_gate=0.35 arp_scale=Dorian arp_key=D",
  T("X x o x X o x . X x o x Xg2 . xr2s2 o"),
  "arp_chunk=Octave_Bounce arp_accent=0.5 arp_human=0.15")

P("Saw Pluck Skank Shuffle", CP,
  "Hold a minor triad: a scrambled saw pluck alternating with rolling chord stabs, swung and clipped short.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Pulse osc2_shape=0.4 osc2_level=0.4 flt_type=LP_24 cutoff=1300 reso=0.3 flt_env=0.55 flt_d=0.1 "
  "flt_s=0 flt_vel=0.5 vel_sens=0.55 amp_d=0.14 amp_s=0 amp_r=0.06 drive_type=Hard drive=0.35 low_keep=0.7 punch=0.55 glue=0.4 sub_level=0.2 reverb=0.1",
  "arp_mode=Shuffle arp_rate=1/8 arp_oct=2 arp_octmode=Rotate arp_gate=0.3 arp_voicing=Rolling arp_swing=0.15",
  T("X x X . x X x . X x X . x Xg3 x o"),
  "arp_chunk=Offbeat_Skank arp_accent=0.55")

# ============================================================================ CHUNK BASS (3)
CB = "Chunk Bass"

P("Drop2 Bass Push", CB,
  "Hold a minor 7th: house bass shoves on the accents, warm drop-2 chord stabs filling the gaps.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.4 flt_type=LP_24 cutoff=1100 reso=0.25 flt_env=0.45 "
  "flt_d=0.12 flt_s=0 flt_vel=0.5 vel_sens=0.5 amp_d=0.14 amp_s=0.05 amp_r=0.05 drive_type=Tube drive=0.4 low_keep=0.8 punch=0.55 glue=0.4 eq_low=1.5 reverb=0.12",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.28 arp_voicing=Drop_2",
  T("Xg3 . . x . . X . xg1 . . x . Xg3 . ."),
  "arp_chunk=Bass_+_Chords arp_accent=0.6 pump_depth=0.3 pump_rate=1/4 pump_curve=Snap")

P("Funk Pyramid Slap", CB,
  "Hold a Dorian seventh chord: slapped bass notes and a growing synth run in between, swung and ghost-noted.",
  "voice_mode=Mono glide=0.02 osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 sub_level=0.3 flt_type=LP_24 cutoff=700 reso=0.35 "
  "flt_env=0.7 flt_d=0.1 flt_s=0 flt_vel=0.7 vel_sens=0.6 amp_d=0.15 amp_s=0.1 amp_r=0.05 drive_type=Soft drive=0.3 low_keep=0.8 punch=0.5 glue=0.3",
  "arp_mode=Pyramid arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_swing=0.25 arp_scale=Dorian arp_key=E",
  T("X . o x . o X . . x o . X . o x"),
  "arp_chunk=Bass_+_Arp arp_accent=0.65 arp_human=0.2")

P("Triplet Shell Bass", CB,
  "Hold a major or minor 7th: falling triplet pushes, bass under open shell chords, a rolling house feel.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.2 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 sub_level=0.45 flt_type=LP_12 cutoff=900 reso=0.3 flt_env=0.5 "
  "flt_d=0.14 flt_s=0 flt_vel=0.45 vel_sens=0.5 amp_d=0.16 amp_s=0.05 amp_r=0.06 drive_type=Rectify drive=0.35 low_keep=0.85 punch=0.5 glue=0.35 "
  "pitch_env=5 pitch_decay=0.03 reverb=0.1",
  "arp_mode=Down arp_rate=1/8T arp_oct=1 arp_gate=0.3 arp_steps=12 arp_voicing=Shell",
  T("Xg3 x x X x x Xg3 x o X x xr2s2"),
  "arp_chunk=Bass_+_Chords arp_accent=0.6 arp_strum=0.12")

# ============================================================================ GARAGE & 2-STEP (3)
GA = "Garage & 2-Step"

P("Skip Shell Organ", GA,
  "Hold a minor 7th: skippy, swung organ stabs that keep only root, third and top. Classic 2-step chords.",
  "osc1_wave=Square osc2_wave=Pulse osc2_shape=0.3 osc2_oct=1 osc2_level=0.4 flt_type=LP_12 cutoff=2400 reso=0.2 flt_env=0.3 flt_d=0.12 flt_s=0.2 vel_sens=0.5 "
  "amp_d=0.18 amp_s=0.2 amp_r=0.07 chorus=0.35 chorus_rate=0.6 drive_type=Soft drive=0.2 delay=0.25 delay_time=1/8D delay_fb=0.35 reverb=0.25 width=1.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.35 arp_voicing=Shell",
  T("X . . x . . Xg2 . . x . . Xg2 . x ."),
  "arp_chunk=Chord_Hits arp_strum=0.12 arp_human=0.2")

P("Octave Wobble Sub", GA,
  "Hold a root note: a swung sub that flips between octaves, with a slow wobble in the filter. Bring the vocals.",
  "voice_mode=Mono glide=0.05 osc1_wave=Sine osc2_wave=Saw osc2_level=0.35 sub_level=0.5 flt_type=LP_24 cutoff=520 reso=0.3 flt_env=0.35 flt_d=0.18 flt_s=0.3 "
  "flt_vel=0.4 vel_sens=0.4 lfo_shape=Triangle lfo_sync=1/8 lfo_cutoff=0.3 amp_d=0.2 amp_s=0.6 amp_r=0.08 drive_type=Tube drive=0.35 low_keep=0.85 punch=0.35",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=1 arp_gate=0.55 arp_swing=0.3",
  T("Xg4 . . x . . . xg2 . . X . . x . xg1"))

P("Vocal Skitter Chops", GA,
  "Hold a minor triad: a spiralling chop line through a moving vowel filter, stuttering like a sample.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Pulse osc2_shape=0.4 osc2_level=0.4 flt_type=LP_12 cutoff=3000 reso=0.3 flt_env=0.3 flt_d=0.1 flt_s=0.1 "
  "vel_sens=0.55 amp_d=0.12 amp_s=0.1 amp_r=0.05 chorus=0.25 delay=0.3 delay_time=1/16D delay_fb=0.4 reverb=0.25",
  "arp_mode=Spiral arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_swing=0.3 arp_stutter=0.2 arp_scale=Minor arp_key=A#",
  T("X . x . . xr2s2 . x X . . xr3s1 . x . o"),
  "vowel_mix=0.8 vowel_pos=0.25 vowel_scan=0.7")

import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P


def T(s, n=16):
    t = s.split()
    assert len(t) == n, (len(t), n, s)
    return t


# =====================================================================================================
# DEEP & SOULFUL HOUSE  (10)
# =====================================================================================================
C = "Deep & Soulful House"

P("Rhodes Afterhours", C, "Hold a minor 7th: lazy, strummed electric-piano stabs on a swung 4am groove.",
  "osc1_wave=FM osc1_shape=0.22 fm_ratio=1:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.18 sub_level=0.12 cutoff=3200 reso=0.1 flt_env=0.25 flt_d=0.4 flt_s=0.1 flt_vel=0.4 "
  "vel_sens=0.7 amp_d=0.9 amp_s=0.15 amp_r=0.35 lfo_shape=Sine lfo_rate=4.5 lfo_amp=0.12 chorus=0.45 chorus_rate=0.4 drift=0.2 drive_type=Tube drive=0.12 "
  "delay=0.2 delay_time=1/8D delay_fb=0.35 reverb=0.35 reverb_size=0.7 width=1.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.45 arp_swing=0.4",
  T("X . . x . . X . . x . . X . . x"),
  "arp_chunk=Chord_Hits arp_strum=0.22 arp_human=0.35 arp_accent=0.4")

P("Sunday Church Organ", C, "Drawbar organ chords on every offbeat 8th with a slow leslie shimmer; hold a major 9th.",
  "osc1_wave=Square osc1_level=0.6 osc2_wave=Sine osc2_oct=1 osc2_level=0.5 sub_level=0.25 sub_wave=Sine cutoff=5200 reso=0.05 flt_env=0 amp_a=0.004 amp_d=0.2 amp_s=0.7 amp_r=0.08 "
  "lfo_shape=Sine lfo_rate=5.5 lfo_pitch=0.04 lfo_amp=0.08 chorus=0.55 chorus_rate=0.9 drive_type=Soft drive=0.15 reverb=0.3 reverb_size=0.6 width=1.3 drift=0.1",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.2",
  T(". . X . . . X . . . X . . . X x"),
  "arp_chunk=Chord_Hits arp_human=0.25")

P("Velvet Bass Walk", C, "A round, walking bass arp: accents drop the low root, between them the chord climbs.",
  "voice_mode=Poly osc1_wave=Triangle osc1_level=0.8 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 sub_level=0.4 cutoff=700 reso=0.2 flt_env=0.4 flt_d=0.18 flt_s=0 flt_vel=0.5 "
  "vel_sens=0.6 amp_d=0.28 amp_s=0.05 amp_r=0.1 drive_type=Tube drive=0.25 low_keep=0.8 punch=0.4 glue=0.3 delay=0.12 delay_time=1/8D reverb=0.15",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_swing=0.38",
  T("X . x . o x . x X . . x . o x ."),
  "arp_chunk=Bass_+_Arp arp_human=0.3 arp_accent=0.5")

P("Dusty Wurli Skank", C, "Warm Wurlitzer chords on the off-16ths with bass thumps between: classic Chicago swing.",
  "osc1_wave=Triangle osc1_level=0.7 osc2_wave=FM osc2_shape=0.3 fm_ratio=2:1 osc2_level=0.3 cutoff=2400 reso=0.15 flt_env=0.2 flt_d=0.2 flt_s=0.1 vel_sens=0.6 amp_d=0.35 amp_s=0.1 amp_r=0.12 "
  "drive_type=Tube drive=0.3 low_keep=0.7 chorus=0.3 reverb=0.2 tone=-0.2 eq_high=-2 drift=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.45",
  T("X x x x x x X x x x X x x x x x"),
  "arp_chunk=Offbeat_Skank arp_human=0.4 arp_accent=0.3")

P("Chicago Piano Stabs", C, "Italo-piano house stabs: short, bright, with a pumping duck. Hold a major 7th.",
  "osc1_wave=Saw osc1_level=0.7 osc2_wave=Pulse osc2_shape=0.35 osc2_level=0.5 osc2_oct=1 cutoff=1800 reso=0.15 flt_env=0.55 flt_d=0.14 flt_s=0 flt_vel=0.5 vel_sens=0.7 "
  "amp_d=0.22 amp_s=0 amp_r=0.1 punch=0.5 chorus=0.2 reverb=0.25 delay=0.18 delay_time=1/8D delay_fb=0.3 eq_low=-2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.3",
  T("X . . x . . X . . x . . X . x ."),
  "arp_chunk=Chord_Hits arp_accent=0.6 pump_depth=0.3 pump_rate=1/4 pump_curve=Pump")

P("Soul Strum Pad", C, "Gospel-ish pad chords strummed low to high, breathing with the beat. Hold a 9th chord.",
  "osc1_wave=SuperSaw osc1_unison=4 osc1_detune=0.25 osc1_level=0.6 osc2_wave=Triangle osc2_level=0.4 cutoff=1500 reso=0.1 flt_env=0.2 flt_d=0.5 flt_s=0.3 amp_a=0.02 amp_d=0.8 amp_s=0.5 amp_r=0.6 "
  "chorus=0.5 chorus_rate=0.25 reverb=0.5 reverb_size=0.9 width=1.5 drift=0.25 tone=-0.15",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=1.1 arp_swing=0.2",
  T("X . . . x . . . X . . x . . . ."),
  "arp_chunk=Chord_Hits arp_strum=0.4 arp_human=0.3 pump_depth=0.35 pump_rate=1/4 pump_curve=Breathe")

P("Lazy Sunday Stairs", C, "Triplet stairs climbing a Dorian chord with a heavy lilt; 12 steps gives the loop a rolling feel.",
  "osc1_wave=FM osc1_shape=0.18 fm_ratio=1:1 osc2_wave=Triangle osc2_level=0.35 cutoff=3800 flt_env=0.2 flt_d=0.35 flt_s=0 vel_sens=0.6 amp_d=0.7 amp_s=0 amp_r=0.3 "
  "chorus=0.35 drift=0.2 delay=0.28 delay_time=1/8D delay_fb=0.4 reverb=0.35 width=1.2 tone=-0.1",
  "arp_mode=Stairs arp_rate=1/8T arp_oct=1 arp_gate=0.7 arp_swing=0.15 arp_steps=12 arp_scale=Dorian arp_key=D",
  T("X x o x o x X o x x o x", 12),
  "arp_human=0.3")

P("Midnight Marimba Ghosts", C, "Soft wooden marimba with ghost notes and a swung bounce: a deep-house topline.",
  "osc1_wave=Sine osc1_level=0.8 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 osc2_semi=0.0 cutoff=5000 flt_env=0.3 flt_d=0.12 flt_s=0 amp_d=0.35 amp_s=0 amp_r=0.25 punch=0.4 "
  "pitch_env=3 pitch_decay=0.02 reverb=0.35 reverb_size=0.7 delay=0.22 delay_time=1/8D delay_fb=0.35 width=1.1",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_swing=0.55",
  T("X o x . x o X . o x . x X o . xr2s2"),
  "arp_human=0.3")

P("Vowel Soul Chops", C, "Chord stabs through a vowel filter that drifts: sampled vocal chops without the sample.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.18 osc1_level=0.7 osc2_wave=Square osc2_level=0.3 osc2_oct=-1 cutoff=4500 reso=0.2 flt_env=0.3 flt_d=0.2 flt_s=0 "
  "amp_d=0.3 amp_s=0.05 amp_r=0.15 chorus=0.25 reverb=0.3 delay=0.2 delay_time=1/8D delay_fb=0.3 width=1.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.35",
  T("X . . x . . x . X . . . x . x ."),
  "arp_chunk=Chord_Hits vowel_mix=0.55 vowel_pos=0.5 vowel_scan=0.25 arp_human=0.3")

P("Basement Strings Hop", C, "Hop mode plays every other chord tone then the gaps: a lush, loping string arp.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.3 osc1_level=0.65 osc2_wave=Saw osc2_oct=-1 osc2_level=0.2 cutoff=1100 reso=0.1 flt_env=0.35 flt_d=0.45 flt_s=0.2 "
  "amp_a=0.01 amp_d=0.5 amp_s=0.3 amp_r=0.4 chorus=0.4 reverb=0.45 reverb_size=0.85 width=1.5 delay=0.2 delay_time=1/8D delay_fb=0.35",
  "arp_mode=Hop arp_rate=1/8 arp_oct=2 arp_gate=0.9 arp_swing=0.25",
  T("X . x . x . x . X . x . x . x ."),
  "arp_human=0.25 pump_depth=0.25 pump_rate=1/4 pump_curve=Breathe")

# =====================================================================================================
# GARAGE & 2-STEP  (8)
# =====================================================================================================
C = "Garage & 2-Step"

P("Skippy Garage Stabs", C, "Bright shuffled chord stabs that skip the downbeat: the 2-step skeleton. Hold a minor 9th.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.12 osc1_level=0.7 osc2_wave=Pulse osc2_shape=0.4 osc2_level=0.4 osc2_oct=1 cutoff=2800 reso=0.2 flt_env=0.5 flt_d=0.12 flt_s=0 flt_vel=0.5 "
  "vel_sens=0.7 amp_d=0.2 amp_s=0 amp_r=0.08 punch=0.5 chorus=0.15 reverb=0.2 delay=0.2 delay_time=1/8D delay_fb=0.3 eq_low=-3",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.58",
  T(". . . X . . x . . x . . X . . x"),
  "arp_chunk=Chord_Hits arp_accent=0.5 arp_human=0.2")

P("Sweet Sixteen Sparkle", C, "Glossy plucked 16ths with an echoing ratchet on the last beat; swung hard like UK garage.",
  "osc1_wave=Pulse osc1_shape=0.3 osc1_level=0.7 osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 cutoff=3500 reso=0.25 flt_env=0.6 flt_d=0.1 flt_s=0 flt_vel=0.4 amp_d=0.18 amp_s=0 amp_r=0.1 "
  "chorus=0.3 reverb=0.3 reverb_size=0.7 delay=0.25 delay_time=1/16D delay_fb=0.35 width=1.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_swing=0.6 arp_scale=Minor arp_key=F",
  T("X o x . x o . x X o . x . o x xr3s2"),
  "arp_human=0.15")

P("Dark Garage Sub Skank", C, "Sub bass hits on the odd steps and chord skanks between: a dubby 2-step bassline.",
  "voice_mode=Poly osc1_wave=Saw osc1_level=0.6 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.5 cutoff=650 reso=0.3 flt_env=0.35 flt_d=0.16 flt_s=0 flt_vel=0.5 "
  "amp_d=0.22 amp_s=0.05 amp_r=0.08 drive_type=Hard drive=0.3 low_keep=0.85 punch=0.33 glue=0.22 reverb=0.12",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.55",
  T("X . x . . x X . . x . x . x X ."),
  "arp_chunk=Offbeat_Skank arp_accent=0.6")

P("Wobbly Garage Organ", C, "Wobbling square organ with a pitch LFO and a skipping 2-step pattern.",
  "osc1_wave=Square osc1_level=0.7 osc2_wave=Saw osc2_fine=-9 osc2_level=0.35 cutoff=2200 reso=0.35 flt_env=0.25 flt_d=0.2 flt_s=0.2 lfo_shape=Triangle lfo_rate=5.5 lfo_pitch=0.06 lfo_cutoff=0.15 "
  "amp_d=0.25 amp_s=0.35 amp_r=0.08 chorus=0.35 drive_type=Soft drive=0.2 reverb=0.2",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.45 arp_swing=0.55",
  T("X . x x . . X x . x . . X . x ."),
  "arp_human=0.2")

P("Shuffle Glock Hop", C, "Hop-mode glockenspiel dancing over a heavy shuffle; sparkles on every chord.",
  "osc1_wave=FM osc1_shape=0.35 fm_ratio=5:1 osc1_level=0.6 osc2_wave=Sine osc2_oct=1 osc2_level=0.4 cutoff=9000 flt_env=0 amp_d=0.35 amp_s=0 amp_r=0.4 punch=0.3 "
  "reverb=0.4 reverb_size=0.8 delay=0.25 delay_time=1/8D delay_fb=0.4 width=1.4",
  "arp_mode=Hop arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_swing=0.62",
  T("X . o x . o X . . x o . X . o x"),
  "arp_human=0.25")

P("Vocal Chop Skip", C, "Talking stabs on the 2-step skips with an echoing ratchet; the vowel slides each bar.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.15 osc1_level=0.7 osc2_wave=Square osc2_level=0.3 cutoff=3600 reso=0.3 flt_env=0.3 flt_d=0.15 flt_s=0 amp_d=0.25 amp_s=0 amp_r=0.1 "
  "chorus=0.25 reverb=0.25 delay=0.3 delay_time=1/8D delay_fb=0.4 width=1.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.5",
  T(". . X . . x . . . X . x . . xr3s2 ."),
  "arp_chunk=Chord_Hits vowel_mix=0.7 vowel_pos=0.25 vowel_scan=0.5")

P("UKG Bass Bounce", C, "Mono sub-heavy bounce: the arp note alternates an octave down for that wobbly 2-step bass.",
  "voice_mode=Mono glide=0.04 osc1_wave=Saw osc1_level=0.7 osc2_wave=Square osc2_level=0.35 osc2_oct=-1 sub_level=0.55 cutoff=520 reso=0.4 flt_env=0.55 flt_d=0.14 flt_s=0.05 flt_vel=0.6 "
  "amp_d=0.2 amp_s=0.25 amp_r=0.06 drive_type=Fold drive=0.3 low_keep=0.85 punch=0.5 glue=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5 arp_swing=0.57",
  T("X . x . . x . X . . x . x . X ."),
  "arp_chunk=Octave_Bounce arp_accent=0.5")

P("Nightbus Weave", C, "Weave mode over two octaves: low and high notes trade places under a warm, dubby wash.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.2 osc1_level=0.55 osc2_wave=Triangle osc2_oct=1 osc2_level=0.35 cutoff=1800 reso=0.15 flt_env=0.4 flt_d=0.3 flt_s=0.1 "
  "amp_d=0.45 amp_s=0.1 amp_r=0.3 chorus=0.4 reverb=0.5 reverb_size=0.9 delay=0.3 delay_time=1/8D delay_fb=0.45 width=1.5",
  "arp_mode=Weave arp_rate=1/16 arp_oct=2 arp_gate=0.7 arp_swing=0.5 arp_scale=Dorian arp_key=G",
  T("X . x x . x . x X . x . x x . x"),
  "arp_human=0.2")

# =====================================================================================================
# DISCO & FUNK  (8)
# =====================================================================================================
C = "Disco & Funk"

P("Disco Octave Bounce", C, "The Moroder-style bounce: root, octave, root, octave in eighths. Hold a single note or a chord.",
  "voice_mode=Mono osc1_wave=Saw osc1_level=0.7 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.25 cutoff=1100 reso=0.2 flt_env=0.45 flt_d=0.12 flt_s=0.1 flt_vel=0.4 "
  "amp_d=0.18 amp_s=0.3 amp_r=0.05 drive_type=Soft drive=0.2 low_keep=0.8 punch=0.4",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.55 arp_swing=0.1",
  T("X x X x X x X x X x X x X x X x"),
  "arp_chunk=Octave_Bounce arp_accent=0.4")

P("Clav Chop 16", C, "Tight clavinet-style chops: ghost notes on the 16ths and short gates. Hold a dominant 9th.",
  "osc1_wave=Pulse osc1_shape=0.2 osc1_level=0.8 osc2_wave=Saw osc2_oct=1 osc2_level=0.2 cutoff=1300 reso=0.25 flt_env=0.6 flt_d=0.07 flt_s=0 flt_vel=0.6 vel_sens=0.8 flt_key=0.5 "
  "amp_d=0.12 amp_s=0 amp_r=0.04 punch=0.5 eq_high=2 drive_type=Soft drive=0.15 reverb=0.1",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.28 arp_swing=0.2",
  T("X o x o X o o x . o X o x o o x"),
  "arp_accent=0.6 arp_human=0.2")

P("Strings & Strum Disco", C, "Fat disco string stabs with a quick strum, hitting the 16th upbeats like a rhythm guitar.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.3 osc1_level=0.7 osc2_wave=Saw osc2_fine=8 osc2_level=0.3 cutoff=2800 reso=0.1 flt_env=0.3 flt_d=0.2 flt_s=0.2 "
  "amp_d=0.35 amp_s=0.25 amp_r=0.15 chorus=0.5 chorus_rate=0.6 reverb=0.3 width=1.5 delay=0.15 delay_time=1/8D",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.12",
  T(". X . x . X . x . X . x . X . x"),
  "arp_chunk=Open_Hits arp_strum=0.3 arp_human=0.25 arp_accent=0.4")

P("Slap Bass and Chords", C, "Bass on every accent, chord stabs between: a one-person funk rhythm section.",
  "osc1_wave=Square osc1_level=0.7 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 sub_level=0.3 cutoff=900 reso=0.3 flt_env=0.65 flt_d=0.1 flt_s=0 flt_vel=0.7 vel_sens=0.8 "
  "amp_d=0.15 amp_s=0.05 amp_r=0.05 drive_type=Hard drive=0.25 low_keep=0.85 punch=0.6 glue=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.18",
  T("X . . x . x . X . . x . . x X ."),
  "arp_chunk=Bass_+_Chords arp_accent=0.7 arp_human=0.2")

P("Chicken Scratch Wah", C, "Muted guitar-ish chord scratches with a tempo-locked wah on the filter.",
  "osc1_wave=Saw osc1_level=0.8 osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.3 flt_type=Band cutoff=1800 reso=0.5 flt_env=0.2 flt_d=0.1 flt_s=0 lfo_shape=Triangle lfo_sync=1/4 lfo_cutoff=0.45 "
  "amp_d=0.1 amp_s=0 amp_r=0.04 punch=0.4 drive_type=Tube drive=0.2 reverb=0.1",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.2 arp_swing=0.15",
  T("X o x o . x X o x . x o X o . x"),
  "arp_chunk=Chord_Hits arp_strum=0.15 arp_human=0.3")

P("Funk Wah Triplet", C, "Rolling triplet funk lick up a pentatonic scale, with a slow envelope wah on each note.",
  "osc1_wave=Saw osc1_level=0.7 osc2_wave=Square osc2_level=0.35 osc2_oct=-1 flt_type=LP_24 cutoff=600 reso=0.55 flt_env=0.7 flt_d=0.15 flt_s=0.05 flt_vel=0.5 amp_d=0.2 amp_s=0.1 amp_r=0.06 "
  "drive_type=Soft drive=0.2 reverb=0.12 delay=0.15 delay_time=1/8D",
  "arp_mode=Up/Down arp_rate=1/8T arp_oct=2 arp_gate=0.55 arp_swing=0.1 arp_steps=12 arp_scale=Minor_Pentatonic arp_key=E",
  T("X x o X x o X o x X x o", 12),
  "arp_human=0.2 arp_accent=0.4")

P("Moog Walk in D", C, "A mono sliding bass walk with a short slur between steps; the gate tail glides into the next note.",
  "voice_mode=Legato glide=0.06 osc1_wave=Saw osc1_level=0.8 osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.3 cutoff=450 reso=0.4 flt_env=0.5 flt_d=0.22 flt_s=0.2 flt_vel=0.4 "
  "amp_d=0.25 amp_s=0.5 amp_r=0.08 drive_type=Tube drive=0.25 low_keep=0.9 punch=0.3",
  "arp_mode=Down/Up arp_rate=1/16 arp_oct=2 arp_gate=1.05 arp_swing=0.1 arp_scale=Dorian arp_key=D",
  T("X . x o . x_ _ x X . o x . x o ."),
  "arp_human=0.2")

P("Boogie Brass Stabs", C, "Fat brass-like synth hits on syncopated eighths, ducking gently; hold a major triad.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc1_level=0.8 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 cutoff=1400 reso=0.15 flt_env=0.55 flt_d=0.2 flt_s=0.15 flt_vel=0.5 "
  "amp_a=0.01 amp_d=0.25 amp_s=0.3 amp_r=0.08 drive_type=Soft drive=0.3 punch=0.5 chorus=0.2 reverb=0.2",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.5 arp_swing=0.3",
  T("X . . x . X . x X . . x . . X x"),
  "arp_chunk=Power_Hits arp_accent=0.5 pump_depth=0.25 pump_rate=1/4 pump_curve=Snap")

# =====================================================================================================
# TRAP & HALFTIME  (8)
# =====================================================================================================
C = "Trap & Halftime"

P("808 Pluck Rolls", C, "Sine 808-ish plucks with a pitch thump and hi-hat style ratchet rolls at the end of each bar.",
  "osc1_wave=Sine osc1_level=0.9 osc2_wave=Triangle osc2_oct=1 osc2_level=0.2 sub_level=0.35 cutoff=2500 flt_env=0.2 flt_d=0.1 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.1 "
  "pitch_env=12 pitch_decay=0.04 punch=0.5 drive_type=Soft drive=0.2 low_keep=0.8 reverb=0.2 delay=0.15 delay_time=1/8D",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Minor arp_key=F",
  T("X . . . . . x . . . X . . . xr4s1 xr4s3"),
  "arp_human=0.1")

P("Hat Roll Bells", C, "Icy FM bells playing rolling hi-hat figures: crescendos, bouncing balls and triplet bursts.",
  "osc1_wave=FM osc1_shape=0.4 fm_ratio=7:1 osc1_level=0.7 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=11000 amp_d=0.22 amp_s=0 amp_r=0.2 punch=0.3 "
  "reverb=0.35 reverb_size=0.8 delay=0.25 delay_time=1/8D delay_fb=0.4 width=1.4",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_scale=Phrygian arp_key=C",
  T("X . x xr3s1 X . xr2 x . xr4s3 X xr3s1 . x xr4s1 xr4s3"),
  "arp_accent=0.4")

P("Drill Slide Sub", C, "A gliding mono sub with 16th triplet bounce: UK-drill slides on a minor chord.",
  "voice_mode=Legato glide=0.07 osc1_wave=Sine osc1_level=0.9 osc2_wave=Saw osc2_level=0.2 osc2_oct=-1 sub_level=0.3 cutoff=900 reso=0.15 flt_env=0.2 flt_d=0.3 flt_s=0.4 amp_d=0.5 amp_s=0.5 amp_r=0.1 "
  "drive_type=Tube drive=0.3 low_keep=0.8 pitch_env=7 pitch_decay=0.03 punch=0.4",
  "arp_mode=As_Played arp_rate=1/16T arp_oct=1 arp_gate=0.9 arp_steps=12",
  T("X . . x_ _ . X . . x x .", 12),
  "arp_human=0.1")

P("Trap Lead Flip", C, "A snarling square lead that flips an octave at random; harmonic minor for that dark melody.",
  "voice_mode=Mono osc1_wave=Square osc1_level=0.7 osc2_wave=Saw osc2_fine=12 osc2_level=0.4 cutoff=2200 reso=0.3 flt_env=0.4 flt_d=0.15 flt_s=0.2 amp_d=0.2 amp_s=0.3 amp_r=0.07 "
  "drive_type=Hard drive=0.25 low_keep=0.7 delay=0.25 delay_time=1/8D delay_fb=0.4 reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Harmonic_Minor arp_key=D",
  T("X . x . x . X x . . x . X . x ."),
  "arp_jump=0.25 arp_human=0.15")

P("Halftime Chunk Bass", C, "Slow heavy halftime: bass slams on 1 and the and-of-3, chord bark between. Hold a minor triad.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc1_level=0.7 osc2_wave=Fold osc2_shape=0.4 osc2_oct=-1 osc2_level=0.4 sub_level=0.45 cutoff=800 reso=0.3 flt_env=0.5 flt_d=0.2 flt_s=0 flt_vel=0.5 "
  "amp_d=0.3 amp_s=0.1 amp_r=0.12 drive_type=Fold drive=0.35 low_keep=0.85 punch=0.7 glue=0.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5",
  T("X . . . . . x . . . X . . . x ."),
  "arp_chunk=Bass_+_Chords arp_accent=0.8")

P("Dark Choir Trap", C, "Slow ominous vowel choir on sparse halftime hits, in Phrygian. Hold a minor chord.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.3 osc1_level=0.6 osc2_wave=Triangle osc2_oct=-1 osc2_level=0.4 cutoff=2400 reso=0.2 flt_env=0.2 flt_d=0.6 flt_s=0.3 amp_a=0.05 amp_d=1 amp_s=0.4 amp_r=0.7 "
  "chorus=0.3 reverb=0.55 reverb_size=0.95 width=1.6 delay=0.2 delay_time=1/4D delay_fb=0.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=1.3 arp_scale=Phrygian arp_key=E",
  T("X . . . . . . . x . . . . . . ."),
  "arp_chunk=Chord_Hits arp_strum=0.35 vowel_mix=0.75 vowel_pos=0.75 vowel_scan=0.15")

P("Ice Pluck Cascade", C, "Cascade mode: falling runs of three that start higher each time, with echoing ratchets.",
  "osc1_wave=Triangle osc1_level=0.7 osc2_wave=FM osc2_shape=0.3 fm_ratio=4:1 osc2_oct=1 osc2_level=0.35 cutoff=7000 flt_env=0.3 flt_d=0.1 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.25 "
  "reverb=0.4 reverb_size=0.85 delay=0.3 delay_time=1/16D delay_fb=0.4 width=1.4 punch=0.3",
  "arp_mode=Cascade arp_rate=1/16 arp_oct=2 arp_gate=0.35 arp_scale=Minor arp_key=G#",
  T("X . x . x . X xr2s2 . x . . X . xr3s2 ."),
  "arp_human=0.1")

P("Memphis Stutter Cowbell", C, "Lo-fi crushed cowbell-like tones with random stutters: gritty Memphis bounce.",
  "osc1_wave=Square osc1_level=0.6 osc2_wave=Square osc2_semi=7 osc2_level=0.5 flt_type=Band cutoff=1700 reso=0.35 flt_env=0.25 flt_d=0.08 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.1 "
  "drive_type=Crush drive=0.3 low_keep=0.5 punch=0.5 reverb=0.12 delay=0.2 delay_time=1/8D",
  "arp_mode=Random arp_rate=1/16 arp_oct=1 arp_gate=0.25 arp_scale=Minor_Pentatonic arp_key=A",
  T("X . . x . . X . . x . . X . . x"),
  "arp_stutter=0.3 arp_accent=0.5")

# =====================================================================================================
# POP & FUTURE BASS  (8)
# =====================================================================================================
C = "Pop & Future Bass"

P("Future Chop Chords", C, "Wide supersaw chord chops with a hard duck: the syncopated future-bass hook. Hold a major 7th.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.55 osc1_level=0.7 osc2_wave=SuperSaw osc2_unison=5 osc2_detune=0.4 osc2_oct=1 osc2_level=0.3 cutoff=5500 reso=0.1 flt_env=0.2 flt_d=0.2 flt_s=0.3 "
  "amp_d=0.3 amp_s=0.4 amp_r=0.12 chorus=0.3 width=1.8 reverb=0.3 reverb_size=0.7",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4",
  T("X . . x . . X . . x . x . . x ."),
  "arp_chunk=Chord_Hits arp_accent=0.5 pump_depth=0.55 pump_rate=1/4 pump_curve=Pump")

P("Sugar Rush Arp", C, "Sparkling bright pluck up and down a major scale over three octaves: pure pop sugar.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.15 osc1_level=0.7 osc2_wave=Pulse osc2_shape=0.4 osc2_oct=1 osc2_level=0.35 cutoff=4800 reso=0.15 flt_env=0.4 flt_d=0.14 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.2 "
  "chorus=0.3 reverb=0.35 delay=0.25 delay_time=1/8D delay_fb=0.35 width=1.5",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.45 arp_scale=Major arp_key=D",
  T("X x x x x x x x X x x x x x x x"),
  "arp_accent=0.3")

P("Wobble Bloom", C, "Chord pad with a synced 1/8 wobble that opens and closes the filter like a vocal swell.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.6 osc1_level=0.7 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=1400 reso=0.3 flt_env=0.1 flt_d=0.3 flt_s=0.4 "
  "lfo_shape=Triangle lfo_sync=1/8 lfo_cutoff=0.6 amp_a=0.005 amp_d=0.4 amp_s=0.6 amp_r=0.2 width=1.8 drive_type=Soft drive=0.2 reverb=0.3",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.0 arp_swing=0.0",
  T("X . . . x . . . X . . . x . . ."),
  "arp_chunk=Chord_Hits pump_depth=0.4 pump_rate=1/8 pump_curve=Breathe")

P("Kawaii Pluck Hop", C, "FM pluck in Lydian hopping every other note; cute, springy and a bit swung.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=3:1 osc1_level=0.7 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=6500 flt_env=0.3 flt_d=0.1 flt_s=0 amp_d=0.22 amp_s=0 amp_r=0.2 "
  "punch=0.4 chorus=0.25 reverb=0.35 delay=0.2 delay_time=1/8D delay_fb=0.3 width=1.4",
  "arp_mode=Hop arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_swing=0.3 arp_scale=Lydian arp_key=F",
  T("X . x x . x X . x . x x X . x o"),
  "arp_jump=0.12")

P("Radio Hook Stairs", C, "Stairs mode: 1-2-1, 2-3-2, 3-4-3 on a bright saw: a ready-made radio hook line.",
  "osc1_wave=Saw osc1_unison=4 osc1_detune=0.2 osc1_level=0.7 osc2_wave=Square osc2_oct=1 osc2_level=0.25 cutoff=3600 reso=0.2 flt_env=0.35 flt_d=0.2 flt_s=0.1 amp_d=0.3 amp_s=0.15 amp_r=0.15 "
  "chorus=0.3 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.3 width=1.4",
  "arp_mode=Stairs arp_rate=1/8 arp_oct=2 arp_gate=0.65 arp_swing=0.12 arp_scale=Major arp_key=G",
  T("X x x X x x X x X x x X x x x o"),
  "arp_accent=0.4")

P("Pop Drop Pump", C, "Big eighth-note chords sidechained so hard they breathe in time: a festival pop drop.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.5 osc1_level=0.75 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=3200 reso=0.1 flt_env=0.15 flt_d=0.2 flt_s=0.4 "
  "amp_d=0.3 amp_s=0.6 amp_r=0.1 chorus=0.3 width=1.8 reverb=0.35 reverb_size=0.8 glue=0.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.95",
  T("X x X x X x X x X x X x X x X x"),
  "arp_chunk=Chord_Hits pump_depth=0.75 pump_rate=1/4 pump_curve=Snap")

P("Festival Roll", C, "Roll mode: overlapping runs of three climbing over two octaves, supersaw and wide.",
  "osc1_wave=SuperSaw osc1_unison=6 osc1_detune=0.45 osc1_level=0.7 osc2_wave=Pulse osc2_shape=0.5 osc2_oct=1 osc2_level=0.3 cutoff=2200 reso=0.2 flt_env=0.5 flt_d=0.2 flt_s=0.1 "
  "amp_d=0.3 amp_s=0.1 amp_r=0.15 reverb=0.4 reverb_size=0.85 delay=0.3 delay_time=1/8D delay_fb=0.4 width=1.7",
  "arp_mode=Roll arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor arp_key=A",
  T("X x x X x x X x x X x x X x x x"),
  "morph_bars=4_bars morph_curve=Sweep morph_cut=0.45 pump_depth=0.3 pump_rate=1/4 pump_curve=Pump")

P("Glitter Vox Chops", C, "Pitchy, chopped vocal-ish stabs that stutter at random and scan through the vowels.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.35 osc1_level=0.7 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=6000 reso=0.2 flt_env=0.25 flt_d=0.15 flt_s=0 "
  "amp_d=0.2 amp_s=0.05 amp_r=0.1 chorus=0.3 width=1.6 reverb=0.3 delay=0.25 delay_time=1/16D delay_fb=0.35",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.2",
  T("X . x . . X . x . . X . x . . xr2s1"),
  "arp_chunk=Chord_Hits vowel_mix=0.65 vowel_pos=0.5 vowel_scan=0.8 arp_stutter=0.2 arp_accent=0.4")

# =====================================================================================================
# REGGAETON & LATIN  (6)
# =====================================================================================================
C = "Reggaeton & Latin"

P("Dembow Nylon Pluck", C, "A nylon-string style pluck riding the 3-3-2 dembow, picking up the chord. Hold a minor 7th.",
  "osc1_wave=Triangle osc1_level=0.8 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=3600 reso=0.1 flt_env=0.4 flt_d=0.15 flt_s=0 flt_vel=0.4 vel_sens=0.6 amp_d=0.4 amp_s=0 amp_r=0.2 "
  "punch=0.4 pitch_env=2 pitch_decay=0.02 reverb=0.25 delay=0.15 delay_time=1/8D width=1.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.6",
  T("X . . x . . x . X . . x . . x ."),
  "arp_human=0.25 arp_strum=0.1")

P("Perreo Bass Chords", C, "808 bass slams on the dembow accents and chord stabs in between: a one-hand reggaeton riddim.",
  "osc1_wave=Sine osc1_level=0.8 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 sub_level=0.4 cutoff=1200 reso=0.15 flt_env=0.4 flt_d=0.15 flt_s=0 flt_vel=0.5 amp_d=0.3 amp_s=0.1 amp_r=0.1 "
  "pitch_env=10 pitch_decay=0.04 drive_type=Tube drive=0.3 low_keep=0.8 punch=0.6 glue=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4",
  T("X . . x . . x . X . . x . . x ."),
  "arp_chunk=Bass_+_Chords arp_accent=0.7")

P("Cumbia Marimba Bounce", C, "Wooden marimba bounce in major pentatonic with a bouncy swing: cumbia on the beach.",
  "osc1_wave=Sine osc1_level=0.8 osc2_wave=Triangle osc2_oct=2 osc2_level=0.25 cutoff=5500 flt_env=0.2 flt_d=0.1 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.3 punch=0.35 "
  "reverb=0.3 delay=0.2 delay_time=1/8D delay_fb=0.3 width=1.2",
  "arp_mode=As_Played arp_rate=1/8 arp_oct=2 arp_gate=0.55 arp_swing=0.4 arp_scale=Major_Pentatonic arp_key=C",
  T("X o x X o x X o x X x o X o x x", 16),
  "arp_human=0.3")

P("Latin Trap Guitar Strum", C, "Open-voiced guitar chords strummed with a lazy dembow lilt, in Phrygian. Hold a minor chord.",
  "osc1_wave=Pulse osc1_shape=0.35 osc1_level=0.7 osc2_wave=Triangle osc2_level=0.5 cutoff=2400 reso=0.1 flt_env=0.35 flt_d=0.22 flt_s=0 flt_vel=0.4 amp_d=0.5 amp_s=0.05 amp_r=0.25 "
  "chorus=0.2 drift=0.3 reverb=0.3 reverb_size=0.7 delay=0.2 delay_time=1/8D delay_fb=0.3 width=1.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.7 arp_swing=0.12",
  T("X . . x . . x . x . . x . . X ."),
  "arp_chunk=Open_Hits arp_strum=0.38 arp_human=0.35 arp_accent=0.3")

P("Salsa Montuno Climb", C, "Piano-like montuno: octave-leaping notes on the 3-2 son clave. Hold a minor 7th.",
  "osc1_wave=Saw osc1_level=0.6 osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.5 osc2_oct=1 cutoff=2200 reso=0.1 flt_env=0.5 flt_d=0.1 flt_s=0 flt_vel=0.5 vel_sens=0.7 amp_d=0.2 amp_s=0.1 amp_r=0.1 "
  "punch=0.5 reverb=0.2 chorus=0.15",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.4",
  T("X . . x+12 . . X . . . x . x+12 . . ."),
  "arp_human=0.25 arp_accent=0.4")

P("Bossa Nylon Roll", C, "Bossa-nova rolling arpeggio on a nylon-ish tone with a gentle bossa clave and soft tails.",
  "osc1_wave=Triangle osc1_level=0.8 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=3000 flt_env=0.3 flt_d=0.2 flt_s=0 amp_d=0.6 amp_s=0 amp_r=0.35 vel_sens=0.5 "
  "chorus=0.25 reverb=0.4 reverb_size=0.75 drift=0.2",
  "arp_mode=Roll arp_rate=1/8 arp_oct=2 arp_gate=0.85 arp_swing=0.05 arp_scale=Dorian arp_key=D",
  T("X . . x . . x . . x . . X . . x"),
  "arp_human=0.3 arp_strum=0.12")

# =====================================================================================================
# DUB & MINIMAL  (8)
# =====================================================================================================
C = "Dub & Minimal"

P("Dub Chord Stab Echo", C, "One chord stab on the offbeat, thrown into a long feedback echo. Hold a minor 7th.",
  "osc1_wave=Saw osc1_level=0.7 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=1100 reso=0.25 flt_env=0.4 flt_d=0.18 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.1 "
  "chorus=0.2 delay=0.5 delay_time=1/8D delay_fb=0.72 reverb=0.35 reverb_size=0.85 eq_low=-2",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.3 arp_steps=8",
  T(". X . . . X . x", 8),
  "arp_chunk=Chord_Hits arp_human=0.2")

P("Steppers Skank", C, "Steppers dub skank: chord on the offbeats with the bass thumping under, plus a wide spring echo.",
  "osc1_wave=Square osc1_level=0.7 osc2_wave=Saw osc2_fine=6 osc2_level=0.4 sub_level=0.4 cutoff=900 reso=0.3 flt_env=0.35 flt_d=0.15 flt_s=0 amp_d=0.18 amp_s=0.05 amp_r=0.08 "
  "drive_type=Tube drive=0.25 low_keep=0.8 punch=0.45 delay=0.45 delay_time=1/4D delay_fb=0.65 reverb=0.3 reverb_size=0.8 tone=-0.2",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.3 arp_steps=8",
  T("X x X x X x X x", 8),
  "arp_chunk=Offbeat_Skank arp_accent=0.6 arp_human=0.2")

P("Spring Reverb Pluck", C, "Sparse single plucks that drift by chance into a huge wet spring: dub for the headphones.",
  "osc1_wave=Triangle osc1_level=0.8 osc2_wave=Sine osc2_oct=1 osc2_level=0.35 cutoff=2800 flt_env=0.3 flt_d=0.15 flt_s=0 amp_d=0.35 amp_s=0 amp_r=0.3 "
  "reverb=0.6 reverb_size=1.0 delay=0.4 delay_time=1/4D delay_fb=0.6 chorus=0.15 tone=-0.2",
  "arp_mode=Random arp_rate=1/8 arp_oct=2 arp_gate=0.4 arp_scale=Minor_Pentatonic arp_key=G",
  T("X . xp50 . . xp60 . . x . . xp40 . xp50 . ."),
  "arp_human=0.3")

P("Minimal Click Chance", C, "Tiny noisy clicks and ticks, every bar a little different: probability does the minimalism.",
  "osc1_wave=Pulse osc1_shape=0.15 osc1_level=0.5 noise=0.3 flt_type=Band cutoff=3500 reso=0.5 flt_env=0.3 flt_d=0.03 flt_s=0 amp_d=0.04 amp_s=0 amp_r=0.03 punch=0.4 "
  "reverb=0.2 reverb_size=0.4 delay=0.3 delay_time=1/16D delay_fb=0.45 width=1.4",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.1",
  T("X . xp60 xp40 . xp70 . xp30 x . xp50 . xp80 . xp40 xp25"),
  "arp_accent=0.4")

P("Glitch Blip Lattice", C, "Thirteen-step blip loop against the beat: the pattern never sits still. Euclid thins it further.",
  "osc1_wave=Sine osc1_level=0.8 osc2_wave=Triangle osc2_oct=1 osc2_level=0.25 cutoff=9000 amp_d=0.1 amp_s=0 amp_r=0.06 punch=0.3 pitch_env=5 pitch_decay=0.015 "
  "reverb=0.25 delay=0.4 delay_time=1/8D delay_fb=0.5 width=1.3",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.25 arp_steps=13",
  T("X x . x . o x . X . x o . ", 13),
  "arp_euclid=9 arp_rotate=2")

P("Dub Techno Chord Fog", C, "Slow chord pulses sinking into echo and reverb; the filter drifts open over four bars.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc1_level=0.6 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=700 reso=0.2 flt_env=0.3 flt_d=0.4 flt_s=0.05 amp_d=0.5 amp_s=0.1 amp_r=0.4 "
  "chorus=0.35 chorus_rate=0.2 delay=0.5 delay_time=1/8D delay_fb=0.7 reverb=0.55 reverb_size=1.0 width=1.6 drift=0.3",
  "arp_mode=Chord arp_rate=1/8D arp_oct=1 arp_gate=0.5",
  T("X . . x . . . . X . . . . x . ."),
  "arp_chunk=Chord_Hits arp_human=0.3 morph_bars=4_bars morph_curve=Sweep morph_cut=0.4 morph_fx=0.3")

P("Pulse Width Seven", C, "Seven steps of pulse-width blips: a hypnotic 7-against-4 minimal groove with a slow shape LFO.",
  "voice_mode=Mono osc1_wave=Pulse osc1_shape=0.3 osc1_level=0.7 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=1500 reso=0.35 flt_env=0.5 flt_d=0.1 flt_s=0 flt_vel=0.4 "
  "lfo_shape=Triangle lfo_rate=0.3 lfo_shapemod=0.5 amp_d=0.12 amp_s=0.05 amp_r=0.05 delay=0.3 delay_time=1/16D delay_fb=0.4 reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.35 arp_steps=7",
  T("X x o x X o x", 7),
  "arp_human=0.15")

P("Rim Click Stairs", C, "Dry rim-click ticks climbing in stairs; very short gates and an organic, laid-back feel.",
  "osc1_wave=Triangle osc1_level=0.7 noise=0.2 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 flt_type=Band cutoff=2600 reso=0.45 flt_env=0.35 flt_d=0.04 flt_s=0 amp_d=0.06 amp_s=0 amp_r=0.04 punch=0.5 "
  "reverb=0.25 reverb_size=0.5 delay=0.3 delay_time=1/8D delay_fb=0.45 width=1.2",
  "arp_mode=Stairs arp_rate=1/16 arp_oct=2 arp_gate=0.12 arp_swing=0.25",
  T("X . x o . x . o X . . x o . x ."),
  "arp_euclid=11 arp_human=0.4")


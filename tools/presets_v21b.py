import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P


def T(s, n=16):
    t = s.split()
    assert len(t) == n, (len(t), n, s)
    return t


# =====================================================================================================
# VOICING LAB (14): chord hits spread with Drop_2 / Spread / Shell / Rolling
# =====================================================================================================
V = "Voicing Lab"

# ---- Drop_2 (4) ------------------------------------------------------------------------------------
P("Rhodes Drop-Two Lilt", V,
  "Hold a minor 9th: Rhodes chords with the inner voice dropped, lilting in triplets under a slow tremolo.",
  "osc1_wave=FM osc1_shape=0.2 fm_ratio=1:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.14 osc2_fine=7 sub_level=0.1 cutoff=2600 reso=0.08 flt_env=0.3 flt_d=0.5 flt_s=0.05 flt_vel=0.5 "
  "vel_sens=0.75 amp_d=1.1 amp_s=0.1 amp_r=0.4 punch=0.25 lfo_shape=Sine lfo_rate=3.8 lfo_amp=0.16 chorus=0.4 chorus_rate=0.35 drift=0.2 drive_type=Tube drive=0.14 "
  "delay=0.18 delay_time=1/4 delay_fb=0.3 reverb=0.3 reverb_size=0.65 width=1.2",
  "arp_mode=Chord arp_rate=1/8T arp_oct=1 arp_gate=0.7 arp_swing=0.1 arp_steps=12",
  T("X . x . . o Xg3 . . x . o", 12),
  "arp_voicing=Drop_2 arp_chunk=Chord_Hits arp_strum=0.25 arp_human=0.45 arp_accent=0.35")

P("Dusty Dropped Soul Keys", V,
  "Hold a major 7th: bass root on the accents, warm dropped-voice chords between, swung for a 3am house loop.",
  "osc1_wave=Pulse osc1_shape=0.4 osc2_wave=Saw osc2_fine=9 osc2_level=0.3 sub_level=0.15 flt_type=LP_12 cutoff=1900 reso=0.15 flt_env=0.45 flt_d=0.16 flt_s=0 flt_vel=0.6 vel_sens=0.7 "
  "amp_d=0.25 amp_s=0.05 amp_r=0.09 drive_type=Tube drive=0.3 low_keep=0.7 punch=0.4 glue=0.3 chorus=0.2 tone=-0.2 eq_low=1 delay=0.2 delay_time=1/8D delay_fb=0.3 reverb=0.22",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.32 arp_swing=0.5",
  T("X . o x . . x o . x . X . o x ."),
  "arp_voicing=Drop_2 arp_chunk=Bass_+_Chords arp_human=0.3 arp_accent=0.55 pump_depth=0.25 pump_rate=1/4 pump_curve=Pump")

P("Cathedral Drop Pad", V,
  "Hold a suspended or add9 chord: a slow, strummed pad bloom, the inner voice dropped for a dark, deep floor.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.2 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 flt_type=LP_12 cutoff=1400 reso=0.1 flt_env=0.15 flt_a=1.2 flt_d=2 flt_s=0.5 "
  "amp_a=0.8 amp_d=2 amp_s=0.7 amp_r=2.5 lfo_shape=Sine lfo_rate=0.15 lfo_cutoff=0.2 chorus=0.5 drift=0.4 delay=0.25 delay_time=1/4D delay_fb=0.4 reverb=0.55 reverb_size=0.95 width=1.6",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.5 arp_steps=8",
  T("X . . . x . . .", 8),
  "arp_voicing=Drop_2 arp_chunk=Chord_Hits arp_strum=0.5 arp_human=0.3 morph_bars=8_bars morph_curve=Sweep morph_cut=0.3 morph_fx=0.3")

P("Mirrorball Drop Two", V,
  "Hold a major 7th: sixteenth disco chops, the dropped voicing keeping the middle warm under ghost notes.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.12 osc2_wave=Square osc2_oct=1 osc2_level=0.25 cutoff=3800 reso=0.12 flt_env=0.35 flt_d=0.14 flt_s=0.1 flt_vel=0.4 vel_sens=0.6 "
  "amp_d=0.16 amp_s=0.05 amp_r=0.06 chorus=0.5 chorus_rate=0.8 drive_type=Soft drive=0.15 punch=0.35 glue=0.3 eq_high=1.5 delay=0.15 delay_time=1/8D reverb=0.25",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.25 arp_swing=0.12",
  T("X o x o X o x o X o x o X o xr2 o"),
  "arp_voicing=Drop_2 arp_chunk=Chord_Hits arp_human=0.15 arp_accent=0.5")

# ---- Spread (4) ------------------------------------------------------------------------------------
P("Wide Wall Anthem", V,
  "Hold a minor triad: a stadium-wide trance wall, alternate notes thrown up an octave, 3-3-2, pumping hard.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.55 osc2_wave=Saw osc2_oct=1 osc2_level=0.3 flt_type=LP_24 cutoff=5000 reso=0.12 flt_env=0.25 flt_d=0.2 flt_s=0.35 "
  "amp_d=0.2 amp_s=0.4 amp_r=0.08 drive_type=Soft drive=0.2 glue=0.3 punch=0.3 eq_low=-1 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.3 width=1.5",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.5",
  T("X . . x . . x . X . . x . x . ."),
  "arp_voicing=Spread arp_chunk=Chord_Hits arp_strum=0.08 arp_accent=0.4 pump_depth=0.5 pump_rate=1/4 pump_curve=Pump")

P("Skyline Spread Pulse", V,
  "Hold a minor 7th: widescreen eighth pulses, the chord opened over two octaves, chorused like a night drive.",
  "osc1_wave=Pulse osc1_shape=0.3 osc1_unison=2 osc1_detune=0.15 osc2_wave=Saw osc2_fine=-8 osc2_level=0.5 flt_type=LP_24 cutoff=2200 reso=0.2 flt_env=0.3 flt_d=0.3 flt_s=0.3 "
  "amp_d=0.4 amp_s=0.5 amp_r=0.2 chorus=0.6 chorus_rate=0.6 drift=0.3 tone=0.1 drive_type=Tube drive=0.1 delay=0.3 delay_time=1/8D delay_fb=0.35 reverb=0.4 reverb_size=0.8 width=1.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.9 arp_steps=8",
  T("X . x x . x o x", 8),
  "arp_voicing=Spread arp_chunk=Chord_Hits arp_human=0.2 arp_strum=0.15 pump_depth=0.3 pump_rate=1/8 pump_curve=Breathe")

P("Choir Stack Dawn", V,
  "Hold an open fifth or minor triad: a vowel choir rising over three bars, strummed wide like a film sunrise.",
  "osc1_wave=SuperSaw osc1_unison=4 osc1_detune=0.18 osc2_wave=Triangle osc2_level=0.4 flt_type=LP_12 cutoff=1000 reso=0.1 flt_env=0.3 flt_a=1 flt_d=1.5 flt_s=0.6 "
  "amp_a=0.5 amp_d=1.5 amp_s=0.8 amp_r=2 chorus=0.35 delay=0.2 delay_time=1/2 delay_fb=0.35 reverb=0.6 reverb_size=1 width=1.5 drift=0.3",
  "arp_mode=Chord arp_rate=1/4 arp_oct=1 arp_gate=1.5 arp_steps=12",
  T("X . . . . x . . . x . .", 12),
  "arp_voicing=Spread arp_chunk=Chord_Hits arp_strum=0.6 arp_human=0.4 vowel_mix=0.45 vowel_pos=0.5 vowel_scan=0.35 morph_bars=16_bars morph_curve=Ramp morph_cut=0.4")

P("Glasshouse Bloom", V,
  "Hold a major 9th: sparse thirteen-step glass bells, spread wide and strummed softly, never lining up twice.",
  "osc1_wave=FM osc1_shape=0.35 fm_ratio=2:1 osc2_wave=Sine osc2_oct=1 osc2_fine=5 osc2_level=0.3 cutoff=6000 reso=0.05 amp_a=0.3 amp_d=1.8 amp_s=0.4 amp_r=2.2 "
  "lfo_shape=Triangle lfo_rate=0.12 lfo_shapemod=0.3 chorus=0.4 drift=0.5 tone=0.15 delay=0.4 delay_time=1/4D delay_fb=0.45 reverb=0.55 reverb_size=0.9 width=1.7",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.8 arp_steps=13",
  T("X . . x . . . o . . x . .", 13),
  "arp_voicing=Spread arp_chunk=Chord_Hits arp_strum=0.35 arp_human=0.5 morph_bars=8_bars morph_curve=Random morph_cut=0.2 morph_shape=0.3")

# ---- Shell (3) -------------------------------------------------------------------------------------
P("Pocket Shell Rhodes", V,
  "Hold a minor 11th: just root, third and top, behind-the-beat Rhodes with ghost notes for a neo-soul pocket.",
  "osc1_wave=Triangle osc1_level=0.7 osc2_wave=FM osc2_shape=0.25 fm_ratio=1:1 osc2_oct=1 osc2_level=0.35 sub_level=0.12 flt_type=LP_12 cutoff=2100 reso=0.1 flt_env=0.35 flt_d=0.22 flt_s=0 flt_vel=0.6 "
  "vel_sens=0.8 amp_d=0.55 amp_s=0.1 amp_r=0.22 punch=0.3 chorus=0.3 drive_type=Tube drive=0.2 tone=-0.15 reverb=0.25 delay=0.15 delay_time=1/8D",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.62",
  T("X . . o . xg2 . o . . X . o . x o"),
  "arp_voicing=Shell arp_chunk=Chord_Hits arp_human=0.55 arp_accent=0.35 arp_strum=0.12")

P("Dub Shell Skank", V,
  "Hold a minor 7th: thin three-note skanks on the offbeats, band-passed and thrown into a long dub echo.",
  "osc1_wave=Saw osc2_wave=Pulse osc2_shape=0.4 osc2_oct=-1 osc2_level=0.4 flt_type=Band cutoff=1100 reso=0.35 flt_env=0.4 flt_d=0.25 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.15 "
  "tone=-0.3 eq_low=2 chorus=0.1 drive_type=Soft drive=0.15 delay=0.5 delay_time=1/4D delay_fb=0.55 reverb=0.4 reverb_size=0.7",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.28 arp_swing=0.2",
  T(". . X . . . x . . . X . . . x ."),
  "arp_voicing=Shell arp_chunk=Chord_Hits arp_human=0.25 arp_accent=0.5")

P("Shell Game Piano", V,
  "Hold a major triad plus a seventh: stripped, modern pop piano pushes with the second-from-top dropped as well.",
  "osc1_wave=Triangle osc1_level=0.6 osc2_wave=Saw osc2_level=0.35 cutoff=3800 reso=0.08 flt_env=0.5 flt_d=0.25 flt_s=0.05 flt_vel=0.5 vel_sens=0.7 amp_d=0.6 amp_s=0.05 amp_r=0.2 "
  "punch=0.5 glue=0.3 chorus=0.15 eq_high=1 reverb=0.3 delay=0.2 delay_time=1/8D delay_fb=0.3",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.6",
  T("X . . x x . x . X . . x x . xr2 ."),
  "arp_voicing=Shell arp_chunk=Open_Hits arp_human=0.2 arp_accent=0.45")

# ---- Rolling (3) -----------------------------------------------------------------------------------
P("Rolling Pop Confetti", V,
  "Hold any 7th chord: bright sixteenth hits where each strike turns the chord over into a new inversion.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=1 osc2_level=0.2 cutoff=3500 reso=0.15 flt_env=0.4 flt_d=0.2 flt_s=0.1 flt_vel=0.5 "
  "amp_d=0.25 amp_s=0.1 amp_r=0.1 chorus=0.3 punch=0.4 glue=0.3 delay=0.2 delay_time=1/16D delay_fb=0.3 reverb=0.3 width=1.3",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  T("Xg2 . x . x . X . . x . x X . x o"),
  "arp_voicing=Rolling arp_chunk=Chord_Hits arp_accent=0.5 pump_depth=0.35 pump_rate=1/8 pump_curve=Snap")

P("Trance Inversion Rise", V,
  "Hold a minor triad: nonstop hits climb through every inversion while the filter ramps open over four bars.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.4 osc2_wave=Saw osc2_oct=1 osc2_level=0.3 flt_type=LP_24 cutoff=1600 reso=0.2 flt_env=0.5 flt_d=0.3 flt_s=0.2 "
  "amp_d=0.2 amp_s=0.3 amp_r=0.07 drive_type=Soft drive=0.2 glue=0.3 delay=0.35 delay_time=1/8D delay_fb=0.45 reverb=0.35 width=1.4",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4",
  T("X x o x X x o x X x o x X o xr3s1 xr3s1"),
  "arp_voicing=Rolling arp_chunk=Chord_Hits pump_depth=0.4 pump_rate=1/4 pump_curve=Snap morph_bars=4_bars morph_curve=Ramp morph_cut=0.6")

P("Retro Rolling Turnaround", V,
  "Hold a minor 7th: low root on the accents, then the chord rolls through its inversions in a gallop.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 sub_level=0.2 flt_type=LP_12 cutoff=1800 reso=0.25 flt_env=0.5 flt_d=0.22 flt_s=0.1 "
  "amp_d=0.3 amp_s=0.2 amp_r=0.12 chorus=0.5 drive_type=Soft drive=0.15 low_keep=0.8 delay=0.3 delay_time=1/4D delay_fb=0.35 reverb=0.35 width=1.3",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.5",
  T("X x . x x . x . X x . x . x x ."),
  "arp_voicing=Rolling arp_chunk=Bass_+_Chords arp_human=0.15 arp_accent=0.4")

# =====================================================================================================
# CHUNK STABS (+4, with a voicing)
# =====================================================================================================
C = "Chunk Stabs"

P("Shell Techno Knock", C,
  "Hold a minor 7th: three-note knocks on a dark filter with a tiny pitch thump, space between for the kick.",
  "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 flt_type=LP_24 cutoff=1100 reso=0.4 flt_env=0.6 flt_d=0.08 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.04 pitch_env=4 pitch_decay=0.03 "
  "drive_type=Hard drive=0.35 low_keep=0.75 punch=0.5 glue=0.3 reverb=0.25 reverb_size=0.7 delay=0.2 delay_time=1/8D delay_fb=0.3",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.2",
  T("X . . x . . X . . x . . Xg1 . o ."),
  "arp_voicing=Shell arp_chunk=Chord_Hits arp_accent=0.6")

P("Rolling Rave Climber", C,
  "Hold a major triad: each hoover stab lands in a new inversion so the riff climbs alone, with a ratchet.",
  "osc1_wave=SuperSaw osc1_unison=6 osc1_detune=0.65 osc2_wave=Saw osc2_semi=7 osc2_level=0.3 cutoff=3000 reso=0.3 flt_env=0.5 flt_d=0.14 flt_s=0 amp_d=0.16 amp_s=0.05 amp_r=0.05 "
  "pitch_env=-5 pitch_decay=0.04 drive_type=Hard drive=0.35 low_keep=0.6 punch=0.4 glue=0.3 reverb=0.2 delay=0.2 delay_time=1/16D delay_fb=0.3",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.1",
  T("X . x . . x X . . xg1 . x Xg1 . xr3s1 ."),
  "arp_voicing=Rolling arp_chunk=Chord_Hits arp_accent=0.65 arp_human=0.1")

P("Drop-Two Velvet Jab", C,
  "Hold a minor 9th: swung jabs where the accent drops the bass and the other hits are dropped-voicing keys.",
  "osc1_wave=Triangle osc1_level=0.8 osc2_wave=FM osc2_shape=0.3 fm_ratio=2:1 osc2_level=0.25 sub_level=0.2 flt_type=LP_12 cutoff=1500 reso=0.2 flt_env=0.45 flt_d=0.12 flt_s=0 flt_vel=0.55 "
  "vel_sens=0.7 amp_d=0.22 amp_s=0 amp_r=0.07 drive_type=Tube drive=0.25 low_keep=0.75 punch=0.45 glue=0.25 chorus=0.15 reverb=0.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.35",
  T("X . . o x . . X . o x . . o x ."),
  "arp_voicing=Drop_2 arp_chunk=Bass_+_Chords arp_human=0.25 arp_accent=0.55")

P("Wide Hoover Triplets", C,
  "Hold a power chord or minor triad: spread-wide FM stabs in triplet eighths, twelve steps against the bar.",
  "osc1_wave=FM osc1_shape=0.45 fm_ratio=3:1 osc2_wave=SuperSaw osc2_unison=3 osc2_detune=0.4 osc2_level=0.5 flt_type=LP_12 cutoff=2800 reso=0.25 flt_env=0.5 flt_d=0.13 flt_s=0 "
  "amp_d=0.17 amp_s=0 amp_r=0.05 pitch_env=-3 pitch_decay=0.03 drive_type=Fold drive=0.3 low_keep=0.65 punch=0.4 reverb=0.2 width=1.4",
  "arp_mode=Chord arp_rate=1/8T arp_oct=1 arp_gate=0.4 arp_steps=12",
  T("X . x . . x Xg1 . . x . o", 12),
  "arp_voicing=Spread arp_chunk=Chord_Hits arp_accent=0.6")

# =====================================================================================================
# DEEP & SOULFUL HOUSE (+3)
# =====================================================================================================
D = "Deep & Soulful House"

P("Basement Gospel Keys", D,
  "Hold a major 7th: an organ rolling thirds through the chord, leslie wobble on top, church-meets-warehouse.",
  "osc1_wave=Square osc1_level=0.55 osc2_wave=Sine osc2_oct=1 osc2_level=0.45 sub_level=0.2 cutoff=4200 reso=0.05 amp_a=0.005 amp_d=0.25 amp_s=0.6 amp_r=0.1 "
  "lfo_shape=Sine lfo_rate=6.2 lfo_pitch=0.03 lfo_amp=0.1 chorus=0.5 chorus_rate=0.8 drive_type=Tube drive=0.2 reverb=0.3 reverb_size=0.6 width=1.2",
  "arp_mode=Thirds arp_rate=1/16 arp_oct=1 arp_gate=0.55 arp_swing=0.3",
  T("X . x x . x . x X . x . x x . o"),
  "arp_human=0.25 arp_accent=0.4")

P("Lowlight Pedal Pulse", D,
  "Hold a minor 7th: a mono sub-pluck bouncing off the lowest note every other step, glided and heavily swung.",
  "voice_mode=Mono glide=0.04 osc1_wave=Triangle osc1_level=0.8 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 sub_level=0.35 flt_type=LP_24 cutoff=900 reso=0.2 flt_env=0.45 flt_d=0.15 flt_s=0 flt_vel=0.5 "
  "vel_sens=0.6 amp_d=0.22 amp_s=0.05 amp_r=0.08 drive_type=Tube drive=0.25 low_keep=0.8 punch=0.4 glue=0.3 delay=0.15 delay_time=1/8D reverb=0.15",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_swing=0.55 arp_octmode=Pedal",
  T("X . o x . x . o X . x . o x . ."),
  "arp_human=0.3 arp_accent=0.5")

P("Dotted Moonlight Spiral", D,
  "Hold a minor or major 9th: dotted-sixteenth glass notes spiralling out from the middle in a ten-step loop.",
  "osc1_wave=FM osc1_shape=0.15 fm_ratio=1:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.25 cutoff=5200 flt_env=0.2 flt_d=0.4 flt_s=0 amp_d=0.6 amp_s=0 amp_r=0.35 punch=0.25 "
  "chorus=0.3 drift=0.2 delay=0.4 delay_time=1/8 delay_fb=0.4 reverb=0.45 reverb_size=0.8 width=1.3",
  "arp_mode=Spiral arp_rate=1/16D arp_oct=2 arp_gate=0.6 arp_steps=10",
  T("X o x . x o X . x o", 10),
  "arp_human=0.3")

# =====================================================================================================
# POP & FUTURE BASS (+3)
# =====================================================================================================
F = "Pop & Future Bass"

P("Confetti Cannon Gates", F,
  "Hold a minor triad: wide supersaw chords chopped by a heavy sidechain, the voicing opened across the keyboard.",
  "osc1_wave=SuperSaw osc1_unison=7 osc1_detune=0.6 osc2_wave=Saw osc2_semi=-12 osc2_level=0.35 sub_level=0.2 flt_type=LP_12 cutoff=4200 reso=0.1 flt_env=0.3 flt_d=0.2 flt_s=0.3 "
  "amp_d=0.2 amp_s=0.4 amp_r=0.08 chorus=0.25 drive_type=Soft drive=0.15 glue=0.3 width=1.6 delay=0.25 delay_time=1/8D delay_fb=0.35 reverb=0.35",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.45",
  T("X . x . X . . x X . x . X . x ."),
  "arp_voicing=Spread arp_chunk=Chord_Hits arp_accent=0.4 pump_depth=0.6 pump_rate=1/8 pump_curve=Pump")

P("Bubblegum Pedal Pluck", F,
  "Hold a major triad: a bouncy FM pluck that returns to the bottom note between each climb, all in pentatonic.",
  "osc1_wave=FM osc1_shape=0.3 fm_ratio=4:1 osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 cutoff=6500 flt_env=0.3 flt_d=0.15 flt_s=0 vel_sens=0.5 amp_d=0.25 amp_s=0 amp_r=0.12 "
  "punch=0.4 pitch_env=2 pitch_decay=0.02 chorus=0.2 delay=0.25 delay_time=1/8D delay_fb=0.3 reverb=0.3 eq_high=1.5 width=1.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_swing=0.1 arp_octmode=Pedal arp_scale=Major_Pentatonic arp_key=F",
  T("X o x x o x X o x . x x o x x ."),
  "arp_accent=0.4")

P("Trillbird Topline", F,
  "Hold a major 7th: a glided mono lead fluttering between neighbour notes, ready to sing over a pop drop.",
  "voice_mode=Legato glide=0.05 osc1_wave=Saw osc1_unison=2 osc1_detune=0.1 osc2_wave=Pulse osc2_shape=0.4 osc2_level=0.35 flt_type=LP_12 cutoff=5000 reso=0.12 flt_env=0.2 flt_d=0.3 flt_s=0.4 flt_vel=0.3 "
  "amp_a=0.01 amp_d=0.3 amp_s=0.6 amp_r=0.15 lfo_shape=Sine lfo_rate=5.5 lfo_pitch=0.03 lfo_delay=0.4 chorus=0.3 delay=0.3 delay_time=1/8D delay_fb=0.35 reverb=0.3 width=1.1",
  "arp_mode=Trill arp_rate=1/8 arp_oct=1 arp_gate=0.85",
  T("X . x x _ x . x X x . x _ _ x ."),
  "arp_human=0.2")

# =====================================================================================================
# SYNTHWAVE & RETRO (+4)
# =====================================================================================================
S = "Synthwave & Retro"

P("VHS Pedal Chase", S,
  "Hold a minor triad: a galloping mono bass-arp that keeps hitting the root, wrapped in tape-warped shimmer.",
  "voice_mode=Mono glide=0.02 osc1_wave=Saw osc1_unison=2 osc1_detune=0.12 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 flt_type=LP_24 cutoff=1500 reso=0.25 flt_env=0.45 flt_d=0.2 flt_s=0.1 "
  "amp_d=0.25 amp_s=0.15 amp_r=0.08 drive_type=Soft drive=0.2 low_keep=0.8 chorus=0.5 chorus_rate=0.5 drift=0.4 delay=0.25 delay_time=1/8D delay_fb=0.35 reverb=0.25",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_octmode=Pedal arp_scale=Minor arp_key=A",
  T("X . x x X . x . x x X . x . x x"),
  "arp_accent=0.4")

P("Chrome Coupe Stabs", S,
  "Hold a minor 7th: brass-ish eighth-note stabs with a dropped voicing, syncopated like a car-chase hook.",
  "osc1_wave=SuperSaw osc1_unison=3 osc1_detune=0.3 osc2_wave=Saw osc2_fine=7 osc2_level=0.4 flt_type=LP_24 cutoff=3000 reso=0.15 flt_env=0.5 flt_d=0.3 flt_s=0.2 flt_vel=0.4 "
  "amp_a=0.01 amp_d=0.35 amp_s=0.25 amp_r=0.15 chorus=0.4 drive_type=Tube drive=0.15 glue=0.25 delay=0.3 delay_time=1/4D delay_fb=0.35 reverb=0.35 width=1.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.5",
  T("X . . x . x . . X . . x . x x ."),
  "arp_voicing=Drop_2 arp_chunk=Chord_Hits arp_accent=0.5 arp_human=0.1")

P("Laser Rink Roller", S,
  "Hold a minor triad: triplet runs of three climbing two octaves on a bright PWM pulse, roller-disco chase.",
  "osc1_wave=Pulse osc1_shape=0.35 osc2_wave=Pulse osc2_shape=0.6 osc2_fine=10 osc2_level=0.5 flt_type=LP_12 cutoff=3800 reso=0.2 flt_env=0.35 flt_d=0.18 flt_s=0.1 flt_vel=0.4 "
  "amp_d=0.2 amp_s=0.1 amp_r=0.1 lfo_shape=Triangle lfo_rate=0.6 lfo_shapemod=0.5 chorus=0.45 delay=0.3 delay_time=1/8D delay_fb=0.35 reverb=0.3 width=1.3",
  "arp_mode=Roll arp_rate=1/16T arp_oct=2 arp_gate=0.5 arp_steps=12",
  T("X x x o x x X x x o x xr2", 12),
  "arp_accent=0.35")

P("Palm Street Shuffle", S,
  "Hold a major 7th: notes always arrive in the same scrambled order, swung and warm like an old demo reel.",
  "osc1_wave=Saw osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 flt_type=LP_12 cutoff=2600 reso=0.18 flt_env=0.35 flt_d=0.2 flt_s=0.1 amp_d=0.3 amp_s=0.1 amp_r=0.12 "
  "chorus=0.55 chorus_rate=0.4 drift=0.3 drive_type=Tube drive=0.2 tone=-0.1 delay=0.3 delay_time=1/8D delay_fb=0.35 reverb=0.3",
  "arp_mode=Shuffle arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_swing=0.4",
  T("X . x o x . x x X . x o x x . x"),
  "arp_human=0.2 arp_accent=0.4")

# =====================================================================================================
# CINEMATIC (+3)
# =====================================================================================================
N = "Cinematic"

P("Siege Engine Octaves", N,
  "Hold a low minor chord: a menacing ostinato, every note doubled an octave up, Phrygian and brass-heavy.",
  "osc1_wave=Saw osc1_oct=-1 osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 flt_type=LP_24 cutoff=900 reso=0.2 flt_env=0.4 flt_d=0.2 flt_s=0.1 "
  "amp_d=0.3 amp_s=0.25 amp_r=0.15 pitch_env=3 pitch_decay=0.03 drive_type=Fuzz drive=0.3 low_keep=0.8 punch=0.45 glue=0.3 reverb=0.5 reverb_size=1 width=1.3",
  "arp_mode=Octaves arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_scale=Phrygian arp_key=D",
  T("X . x x X . x . X . x x X . Xr2 ."),
  "arp_accent=0.55")

P("Ghost Choir Spiral", N,
  "Hold a minor 7th: a slowly spiralling vowel choir, notes tied together, drifting over eight bars.",
  "osc1_wave=SuperSaw osc1_unison=4 osc1_detune=0.25 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 flt_type=LP_12 cutoff=1800 reso=0.12 flt_env=0.2 flt_a=0.8 flt_d=1.5 flt_s=0.5 "
  "amp_a=0.3 amp_d=1 amp_s=0.7 amp_r=1.8 chorus=0.4 drift=0.4 delay=0.35 delay_time=1/4D delay_fb=0.45 reverb=0.6 reverb_size=1 width=1.6",
  "arp_mode=Spiral arp_rate=1/8 arp_oct=2 arp_gate=1.2",
  T("X _ . . x . . . x _ . . . . x ."),
  "vowel_mix=0.5 vowel_pos=0.3 vowel_scan=0.5 arp_human=0.4 morph_bars=8_bars morph_curve=Sweep morph_cut=0.3 morph_fx=0.3")

P("Submarine Heartbeat", N,
  "Hold a low minor root and fifth: a deep pedal pulse that lurches like a heartbeat, flipping every two bars.",
  "osc1_wave=Sine osc1_level=0.8 osc2_wave=FM osc2_shape=0.3 fm_ratio=1.5:1 osc2_level=0.25 sub_level=0.4 flt_type=LP_12 cutoff=600 reso=0.15 flt_env=0.3 flt_d=0.3 flt_s=0 "
  "amp_d=0.6 amp_s=0.1 amp_r=0.4 punch=0.4 drive_type=Tube drive=0.2 low_keep=0.85 delay=0.35 delay_time=1/4D delay_fb=0.45 reverb=0.55 reverb_size=1 width=1.2",
  "arp_mode=Up arp_rate=1/8 arp_oct=2 arp_gate=0.6 arp_octmode=Pedal arp_flip=2_bars",
  T("X . o . . . x . X . o . . . . ."),
  "arp_accent=0.5 arp_human=0.2")

# =====================================================================================================
# DISCO & FUNK (+3)
# =====================================================================================================
G = "Disco & Funk"

P("Studio 54 Pedal Bass", G,
  "Hold a major 7th: a mono octave-style bass that keeps returning to the root, the classic Chic-era bounce.",
  "voice_mode=Mono glide=0.03 osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.25 flt_type=LP_24 cutoff=1100 reso=0.2 flt_env=0.5 flt_d=0.15 flt_s=0 flt_vel=0.5 "
  "vel_sens=0.6 amp_d=0.2 amp_s=0.1 amp_r=0.06 drive_type=Tube drive=0.2 low_keep=0.85 punch=0.45 glue=0.3 reverb=0.12",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_swing=0.1 arp_octmode=Pedal",
  T("X . xg2 x X . o x X . x x X . o x"),
  "arp_accent=0.5 arp_human=0.15")

P("Philly Strings Thirds", G,
  "Hold a minor 7th: lush chopped strings that skip a note at a time, with a sigh on the fourth of every beat.",
  "osc1_wave=SuperSaw osc1_unison=5 osc1_detune=0.22 osc2_wave=Saw osc2_oct=1 osc2_level=0.25 flt_type=LP_12 cutoff=4500 reso=0.1 flt_env=0.2 flt_d=0.3 flt_s=0.4 "
  "amp_a=0.02 amp_d=0.3 amp_s=0.6 amp_r=0.15 chorus=0.6 chorus_rate=0.7 tone=0.1 reverb=0.3 reverb_size=0.7 width=1.5",
  "arp_mode=Thirds arp_rate=1/16 arp_oct=1 arp_gate=0.7 arp_swing=0.15",
  T("X x x x o x x x X x x x o x x xg1"),
  "arp_human=0.2 arp_accent=0.45")

P("Wah Pedal Trill", G,
  "Hold a dominant 7th: a clavinet flutter between neighbour notes, with an eighth-note wah sweeping through it.",
  "osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Square osc2_oct=1 osc2_level=0.3 flt_type=Band cutoff=1400 reso=0.5 flt_env=0.3 flt_d=0.1 flt_s=0 flt_vel=0.5 vel_sens=0.8 "
  "amp_d=0.14 amp_s=0 amp_r=0.05 lfo_shape=Triangle lfo_sync=1/8 lfo_cutoff=0.6 drive_type=Soft drive=0.2 low_keep=0.6 punch=0.4 chorus=0.1 reverb=0.12",
  "arp_mode=Trill arp_rate=1/16 arp_oct=1 arp_gate=0.25",
  T("X o x o . x o x X o . x o x o x"),
  "arp_human=0.3 arp_accent=0.5")

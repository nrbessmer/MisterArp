import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from mapreset import P

def S(s):
    return s.split()

# =====================================================================================================
# CHUNK STABS (14)
# =====================================================================================================
P("Piano House Hammer", "Chunk Stabs",
  "Hold a minor 9th chord: swung piano-house hits with a loud downbeat and a tick on the pickup.",
  "osc1_wave=Square osc1_unison=2 osc1_detune=0.08 osc2_wave=Triangle osc2_oct=1 osc2_level=0.45 cutoff=2800 reso=0.15 flt_env=0.35 flt_d=0.12 flt_s=0 flt_vel=0.5 vel_sens=0.7 amp_d=0.2 amp_s=0.05 amp_r=0.07 drive_type=Tube drive=0.25 low_keep=0.7 punch=0.30 glue=0.18 chorus=0.15 reverb=0.2 reverb_size=0.4",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.15",
  S("X . . x . . Xg2 . . x . X . . xg1 o"),
  "arp_chunk=Chord_Hits arp_accent=0.6 arp_human=0.15")

P("Rave Stab Machine", "Chunk Stabs",
  "Hold a major or minor triad: hoover-style rave stabs that dive in pitch, with a ratchet echo on the last hit.",
  "osc1_wave=SuperSaw osc1_detune=0.7 osc2_wave=Saw osc2_semi=7 osc2_level=0.35 cutoff=3200 reso=0.3 flt_env=0.5 flt_d=0.15 flt_s=0 amp_d=0.18 amp_s=0.05 amp_r=0.06 pitch_env=-7 pitch_decay=0.05 drive_type=Hard drive=0.4 low_keep=0.6 punch=0.45 glue=0.3 reverb=0.2 delay=0.2 delay_time=1/8D delay_fb=0.35",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35",
  S("X . x . X . . x X . x . X . xr2s2 ."),
  "arp_chunk=Chord_Hits arp_accent=0.7")

P("Trance Gate Slam", "Chunk Stabs",
  "Hold a minor chord: offbeat supersaw gate with a sidechain duck on every beat, big 4x4 trance energy.",
  "osc1_wave=SuperSaw osc1_detune=0.5 osc2_wave=Saw osc2_level=0.3 osc2_oct=1 cutoff=4500 reso=0.15 flt_env=0.2 flt_d=0.15 flt_s=0.3 amp_d=0.18 amp_s=0.3 amp_r=0.06 drive_type=Soft drive=0.2 punch=0.35 glue=0.3 width=1.3 reverb=0.3 delay=0.25 delay_time=1/8D delay_fb=0.4",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_scale=Minor",
  S(". x X x . x X x . x X x . x Xr2 x"),
  "arp_chunk=Chord_Hits pump_depth=0.55 pump_rate=1/4 pump_curve=Pump")

P("Warehouse Power Stack", "Chunk Stabs",
  "Hold a single root note: root, fifth and octave slammed as hard warehouse techno hits with a pitch thump.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=1800 reso=0.3 flt_env=0.5 flt_d=0.1 flt_s=0 amp_d=0.14 amp_s=0 amp_r=0.05 pitch_env=5 pitch_decay=0.03 drive_type=Hard drive=0.45 low_keep=0.75 punch=0.33 glue=0.22 reverb=0.25 reverb_size=0.8",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.25",
  S("X . . x . . X . . . x . . X . o"),
  "arp_chunk=Power_Hits arp_accent=0.5")

P("Garage Skip Open Stab", "Chunk Stabs",
  "Hold a minor 7th chord: swung 2-step stabs with the second-from-top note dropped, lightly strummed.",
  "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.35 flt_type=LP_12 cutoff=1500 reso=0.3 flt_env=0.4 flt_d=0.12 flt_s=0 amp_d=0.2 amp_s=0.05 amp_r=0.07 vel_sens=0.6 flt_vel=0.4 drive_type=Soft drive=0.2 low_keep=0.7 punch=0.35 chorus=0.2 reverb=0.25",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.55 arp_scale=Dorian",
  S("X . . x . X . . . x . . X . xg1 ."),
  "arp_chunk=Open_Hits arp_strum=0.2 arp_human=0.25")

P("Funk Clav Chop", "Chunk Stabs",
  "Hold a dominant 7th chord: dry clavinet chops with ghost notes dancing between the accents.",
  "osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Square osc2_semi=12 osc2_level=0.3 cutoff=2400 reso=0.3 flt_env=0.55 flt_d=0.08 flt_s=0 flt_vel=0.6 vel_sens=0.8 amp_d=0.12 amp_s=0 amp_r=0.05 drive_type=Soft drive=0.2 low_keep=0.6 punch=0.4 glue=0.25 chorus=0.1",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.2 arp_swing=0.1",
  S("X og1 x . og1 x X . og1 . x og1 X . x og1"),
  "arp_chunk=Chord_Hits arp_human=0.3 arp_accent=0.5")

P("Hardhouse Offbeat Bounce", "Chunk Stabs",
  "Hold a minor chord: chord on the beat, bass note on the offbeat, pumping hard-house skank in eighths.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 osc2_wave=Square osc2_level=0.3 sub_level=0.3 cutoff=1400 reso=0.2 flt_env=0.4 flt_d=0.12 flt_s=0.1 amp_d=0.2 amp_s=0.15 amp_r=0.06 drive_type=Hard drive=0.3 low_keep=0.8 punch=0.5 glue=0.3",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.4",
  S("X x X x X x X x X x X x X x Xr2 x"),
  "arp_chunk=Offbeat_Skank pump_depth=0.4 pump_rate=1/4 pump_curve=Snap")

P("Dembow Chord Chopper", "Chunk Stabs",
  "Hold a minor chord: 3-3-2 dembow stabs with an open voicing and a quick strum for reggaeton.",
  "osc1_wave=Saw osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 cutoff=3000 reso=0.2 flt_env=0.3 flt_d=0.12 flt_s=0 amp_d=0.22 amp_s=0.05 amp_r=0.08 drive_type=Tube drive=0.2 low_keep=0.7 punch=0.4 chorus=0.2 reverb=0.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.1 arp_scale=Minor",
  S("X . . x . . x . X . . x . . x ."),
  "arp_chunk=Open_Hits arp_strum=0.15 arp_accent=0.4")

P("Afro Triplet Stabs", "Chunk Stabs",
  "Hold a minor 7th chord: a 12-step triplet bar of airy afro-house stabs with a ratcheted turnaround.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.4 noise=0.04 cutoff=2200 reso=0.15 flt_env=0.3 flt_d=0.12 flt_s=0 amp_d=0.18 amp_s=0 amp_r=0.08 vel_sens=0.7 tone=0.1 drive_type=Tube drive=0.15 low_keep=0.7 punch=0.35 reverb=0.3 reverb_size=0.55 width=1.2",
  "arp_mode=Chord arp_rate=1/8T arp_oct=1 arp_gate=0.3 arp_steps=12 arp_scale=Dorian",
  S("X . x x . x X . x . xr2 ."),
  "arp_chunk=Open_Hits arp_human=0.3 arp_strum=0.1")

P("Boom Bap Rhodes Jab", "Chunk Stabs",
  "Hold a 9th chord: lazy swung Rhodes jabs, strummed and laid back, with a long hit before the snare.",
  "osc1_wave=FM osc1_shape=0.25 fm_ratio=1:1 osc2_wave=Sine osc2_level=0.4 cutoff=2600 reso=0.1 flt_env=0.2 flt_d=0.2 flt_s=0.1 amp_d=0.3 amp_s=0.1 amp_r=0.1 vel_sens=0.8 tone=-0.1 chorus=0.35 chorus_rate=0.6 drive_type=Tube drive=0.15 low_keep=0.7 punch=0.3 reverb=0.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.6",
  S("X . . . . x . . . . Xg3 . . . xg2 ."),
  "arp_chunk=Open_Hits arp_strum=0.3 arp_human=0.4")

P("Neon Highway Gate", "Chunk Stabs",
  "Hold a minor chord: gated 80s supersaw chords in eighths, chorus-wide with a gentle breathing duck.",
  "osc1_wave=SuperSaw osc1_detune=0.4 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=2600 reso=0.1 flt_env=0.25 flt_d=0.2 flt_s=0.3 amp_d=0.2 amp_s=0.5 amp_r=0.08 chorus=0.4 chorus_rate=0.4 drive_type=Soft drive=0.15 width=1.4 reverb=0.4 reverb_size=0.7 delay=0.3 delay_time=1/8D delay_fb=0.4",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.45 arp_scale=Minor",
  S("X x . x X . x . X x . x X . x o"),
  "arp_chunk=Chord_Hits pump_depth=0.3 pump_rate=1/4 pump_curve=Breathe")

P("Half-Time Crunch Hits", "Chunk Stabs",
  "Hold a low root: half-time dubstep power hits, one huge slam, a long hit and a bouncing-ball roll to close.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.2 osc2_wave=Fold osc2_shape=0.5 osc2_oct=-1 osc2_level=0.5 cutoff=900 reso=0.4 flt_env=0.6 flt_d=0.12 flt_s=0.1 amp_d=0.25 amp_s=0.1 amp_r=0.08 lfo_shape=Square lfo_sync=1/8T lfo_cutoff=0.3 drive_type=Fuzz drive=0.5 low_keep=0.75 punch=0.6 glue=0.4",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S("X . . . . . . . Xg5 . . . x . . xr3s3"),
  "arp_chunk=Power_Hits arp_accent=0.8")

P("Jungle Break Stabs", "Chunk Stabs",
  "Hold a minor 7th chord: band-passed stabs following an amen-style break with ghost ratchets.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Saw osc2_fine=12 osc2_level=0.5 flt_type=Band cutoff=1400 reso=0.4 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.05 drive_type=Hard drive=0.3 low_keep=0.6 punch=0.4 glue=0.3 delay=0.25 delay_time=1/8D delay_fb=0.35 reverb=0.2",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.25 arp_scale=Minor",
  S("X . . . x . o x . . X . x . o xr2s2"),
  "arp_chunk=Open_Hits arp_accent=0.6 arp_human=0.15")

P("Planet Rock Robot Hits", "Chunk Stabs",
  "Hold a triad: electro robot chords with a crushed edge, power-chord hits on the strong beats.",
  "osc1_wave=Fold osc1_shape=0.5 osc2_wave=Square osc2_semi=7 osc2_level=0.3 cutoff=2000 reso=0.35 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.05 drive_type=Crush drive=0.3 low_keep=0.7 punch=0.45 glue=0.3 chorus=0.1 delay=0.2 delay_time=1/16D delay_fb=0.3",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S("X . x . . XR5 . . X . x . . XR5 . x"),
  "arp_chunk=Chord_Hits arp_accent=0.5")

# =====================================================================================================
# CHUNK BASS (14)
# =====================================================================================================
P("Deep House Sub Chords", "Chunk Bass",
  "Hold a minor 7th chord: round sub on the accents, chord stabs between, swung deep-house bounce.",
  "osc1_wave=Saw osc2_wave=Sine osc2_oct=-1 osc2_level=0.5 sub_level=0.5 cutoff=800 reso=0.25 flt_env=0.4 flt_d=0.15 flt_s=0.05 amp_d=0.22 amp_s=0.1 amp_r=0.07 vel_sens=0.7 flt_vel=0.5 drive_type=Tube drive=0.3 low_keep=0.85 punch=0.5 glue=0.3 chorus=0.1",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_swing=0.25",
  S("Xg2 . . x . o x . Xg2 . . x . X . o"),
  "arp_chunk=Bass_+_Chords arp_accent=0.6 arp_human=0.15")

P("Tech House Bass & Stab", "Chunk Bass",
  "Hold a chord: the root drops an octave on every accent, short chord stabs fill the gaps, tech-house style.",
  "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.3 cutoff=1200 reso=0.3 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.18 amp_s=0.05 amp_r=0.06 drive_type=Hard drive=0.35 low_keep=0.75 punch=0.55 glue=0.35",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.15",
  S("X . . X . . x o X . . X . . x ."),
  "arp_chunk=Bass_+_Chords arp_accent=0.7")

P("Garage Wobble Skip", "Chunk Bass",
  "Hold a minor chord: a skippy UK-garage bassline with a wobbling filter, accents land on the bass note.",
  "voice_mode=Mono glide=0.03 osc1_wave=Saw osc1_unison=2 osc1_detune=0.1 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.4 cutoff=700 reso=0.4 flt_env=0.45 flt_d=0.14 flt_s=0.1 amp_d=0.2 amp_s=0.15 amp_r=0.06 lfo_shape=Triangle lfo_sync=1/8T lfo_cutoff=0.3 drive_type=Tube drive=0.4 low_keep=0.85 punch=0.5 glue=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.55 arp_scale=Minor",
  S("X . x . . Xg2 . . . x . . X . x ."),
  "arp_chunk=Bass_+_Arp arp_accent=0.6")

P("Skank Roller Bass", "Chunk Bass",
  "Hold a minor chord: chord upbeat, deep bass on the beat, a rolling reggae-dancehall skank in eighths.",
  "osc1_wave=Square osc2_wave=Sine osc2_oct=-1 osc2_level=0.6 sub_level=0.4 cutoff=1000 reso=0.2 flt_env=0.3 flt_d=0.15 flt_s=0.1 amp_d=0.22 amp_s=0.1 amp_r=0.07 drive_type=Tube drive=0.3 low_keep=0.85 punch=0.45 eq_low=2 glue=0.3 chorus=0.15",
  "arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.4 arp_swing=0.2",
  S("x x x x X x x x x x x x X x xr2 o"),
  "arp_chunk=Offbeat_Skank arp_human=0.2")

P("Psy Octave Roller", "Chunk Bass",
  "Hold one low note: offbeat triplet-feel psy bass, every other hit an octave down with a kick-like thump.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 cutoff=900 reso=0.45 flt_env=0.5 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0.05 amp_r=0.04 pitch_env=12 pitch_decay=0.02 drive_type=Soft drive=0.3 low_keep=0.85 punch=0.6 eq_low=2",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5 arp_scale=Phrygian",
  S(". x x X . x x x . x x X . x x x"),
  "arp_chunk=Octave_Bounce arp_accent=0.4")

P("Neuro Chunk Sequence", "Chunk Bass",
  "Hold a minor chord: drum and bass neuro growl, bass note on the accents and the arp line in between.",
  "voice_mode=Mono osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Fold osc2_shape=0.5 osc2_oct=-1 osc2_level=0.4 sub_level=0.4 cutoff=700 reso=0.5 flt_env=0.5 flt_d=0.12 flt_s=0.1 amp_d=0.2 amp_s=0.15 amp_r=0.05 lfo_shape=Triangle lfo_sync=1/16T lfo_cutoff=0.35 drive_type=Fold drive=0.5 low_keep=0.8 punch=0.5 glue=0.35",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_scale=Minor",
  S("Xg2 . . . . x . x . . X . . Xr2s2 . o"),
  "arp_chunk=Bass_+_Arp arp_accent=0.7")

P("Amen Sub & Stab", "Chunk Bass",
  "Hold a minor chord: sub-heavy jungle bass doubling an amen kick pattern, filtered chord hits between.",
  "osc1_wave=Sine osc2_wave=Saw osc2_level=0.3 sub_level=0.6 cutoff=1100 reso=0.2 flt_env=0.6 flt_d=0.1 flt_s=0 amp_d=0.2 amp_s=0.1 amp_r=0.05 drive_type=Tube drive=0.4 low_keep=0.9 eq_low=3 punch=0.30 glue=0.18 reverb=0.15",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35 arp_scale=Minor",
  S("Xg5 . . . . . xg1 xg1 . x X . . . x ."),
  "arp_chunk=Bass_+_Chords arp_accent=0.6")

P("Electro Funk Slapper", "Chunk Bass",
  "Hold a single note: a slap-style mono bass with ghost notes and octave pops, dynamic filter on velocity.",
  "voice_mode=Mono osc1_wave=Pulse osc1_shape=0.4 osc2_wave=Saw osc2_level=0.4 cutoff=900 reso=0.45 flt_env=0.65 flt_d=0.07 flt_s=0 flt_vel=0.6 vel_sens=0.8 amp_d=0.15 amp_s=0.05 amp_r=0.05 drive_type=Soft drive=0.3 low_keep=0.8 punch=0.5 glue=0.3",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S("X . o X . o x . X . o x . X o ."),
  "arp_chunk=Octave_Bounce arp_human=0.25 arp_accent=0.6")

P("Disco Octave Pulse", "Chunk Bass",
  "Hold one note: the classic disco octave pulse in eighths, accented on the offbeats, with a long closing note.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=1500 reso=0.2 flt_env=0.3 flt_d=0.15 flt_s=0.1 amp_d=0.2 amp_s=0.2 amp_r=0.06 drive_type=Tube drive=0.2 low_keep=0.85 punch=0.4 glue=0.25 chorus=0.15",
  "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.45 arp_swing=0.1",
  S("o X x X o X x X o X x X o X xp70 Xg3"),
  "arp_chunk=Octave_Bounce arp_human=0.2")

P("808 Chord Slam", "Chunk Bass",
  "Hold a minor chord: boom-bap half-time 808 with a thumping pitch drop, chord hits answering the bass.",
  "osc1_wave=Sine osc2_wave=Triangle osc2_level=0.25 sub_level=0.5 cutoff=1000 reso=0.15 flt_env=0.3 flt_d=0.2 flt_s=0.1 amp_d=0.35 amp_s=0.1 amp_r=0.1 pitch_env=12 pitch_decay=0.06 drive_type=Tube drive=0.4 low_keep=0.9 punch=0.33 eq_low=3 glue=0.17",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.5 arp_scale=Minor",
  S("X . . . . . . x . . Xg3 . . . . or2"),
  "arp_chunk=Bass_+_Chords arp_accent=0.7")

P("Night Drive Gallop", "Chunk Bass",
  "Hold a minor chord: synthwave galloping bass, the low note on the accents with the arp line riding on top.",
  "voice_mode=Mono osc1_wave=Saw osc2_wave=Saw osc2_oct=-1 osc2_fine=8 osc2_level=0.5 cutoff=1000 reso=0.3 flt_env=0.4 flt_d=0.14 flt_s=0.1 amp_d=0.2 amp_s=0.2 amp_r=0.07 drive_type=Soft drive=0.25 low_keep=0.8 punch=0.4 chorus=0.25 delay=0.2 delay_time=1/8D delay_fb=0.3 reverb=0.2",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_scale=Minor",
  S("X o x X o x X o X o x X o x Xr2 o"),
  "arp_chunk=Bass_+_Arp arp_accent=0.5")

P("Half-Time Vowel Growl", "Chunk Bass",
  "Hold a low chord: dubstep half-time growl, one long wobbling bass and a formant sweep that talks.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Square osc2_oct=-1 osc2_level=0.4 sub_level=0.5 cutoff=500 reso=0.5 flt_env=0.5 flt_d=0.2 flt_s=0.2 amp_d=0.3 amp_s=0.3 amp_r=0.06 lfo_shape=Triangle lfo_sync=1/8T lfo_cutoff=0.5 drive_type=Fuzz drive=0.5 low_keep=0.8 punch=0.5 glue=0.35",
  "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.5",
  S("Xg7 . . . . . . . . . xg2 . . x . o"),
  "arp_chunk=Bass_+_Chords vowel_mix=0.55 vowel_pos=0.3 vowel_scan=0.6")

P("Afro Bass & Chord Bounce", "Chunk Bass",
  "Hold a minor 7th chord: a 12-step triplet loop where the low note and chords trade places, warm and bouncy.",
  "osc1_wave=Triangle osc2_wave=Sine osc2_oct=-1 osc2_level=0.5 sub_level=0.3 cutoff=900 reso=0.15 flt_env=0.3 flt_d=0.15 flt_s=0.1 amp_d=0.22 amp_s=0.1 amp_r=0.08 vel_sens=0.7 drive_type=Soft drive=0.2 low_keep=0.85 punch=0.4 reverb=0.2",
  "arp_mode=Chord arp_rate=1/8T arp_oct=1 arp_gate=0.35 arp_steps=12 arp_scale=Dorian",
  S("X . x . x X . x . x . o"),
  "arp_chunk=Bass_+_Chords arp_human=0.3 arp_accent=0.6")

P("Hardgroove Power Bass", "Chunk Bass",
  "Hold a root note: root, fifth and octave stacked into a rumbling driven hardgroove bass on the offbeats.",
  "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.4 cutoff=650 reso=0.35 flt_env=0.5 flt_d=0.1 flt_s=0.05 amp_d=0.16 amp_s=0.05 amp_r=0.05 drive_type=Hard drive=0.5 low_keep=0.8 punch=0.6 glue=0.4",
  "arp_mode=Down arp_rate=1/16 arp_oct=1 arp_gate=0.3",
  S(". . X . . o X . . . X . x . X o"),
  "arp_chunk=Power_Hits arp_accent=0.6 pump_depth=0.35 pump_rate=1/4 pump_curve=Snap")

# =====================================================================================================
# CHUNK PLUCK (12)
# =====================================================================================================
P("Marimba Garage Pluck", "Chunk Pluck",
  "Hold a minor 7th chord: swung wooden marimba notes in minor pentatonic, 2-step bounce.",
  "osc1_wave=FM osc1_shape=0.25 fm_ratio=4:1 osc2_wave=Sine osc2_level=0.5 cutoff=5000 reso=0.1 flt_env=0.2 flt_d=0.1 flt_s=0 amp_d=0.22 amp_s=0 amp_r=0.1 vel_sens=0.7 punch=0.3 glue=0.2 reverb=0.25 delay=0.2 delay_time=1/8D delay_fb=0.3",
  "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_swing=0.55 arp_scale=Minor_Pentatonic",
  S("X . . x . x . x . X . x . . xg1 xg1"),
  "arp_human=0.2")

P("Tube Pluck Hop", "Chunk Pluck",
  "Hold a 4-note chord: the Hop mode skips through the chord like a deep-house pluck with tube weight.",
  "osc1_wave=Saw osc2_wave=Square osc2_level=0.35 cutoff=1100 reso=0.25 flt_env=0.55 flt_d=0.14 flt_s=0 amp_d=0.22 amp_s=0 amp_r=0.08 drive_type=Tube drive=0.45 low_keep=0.6 punch=0.5 glue=0.3 reverb=0.2",
  "arp_mode=Hop arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_swing=0.2",
  S("X o x . x X . x o X . x . Xg2 x ."),
  "arp_accent=0.5")

P("FM Glass Stairs", "Chunk Pluck",
  "Hold a major 7th chord: bright FM glass notes climbing in stairs, ending on a crescendo ratchet.",
  "osc1_wave=FM osc1_shape=0.4 fm_ratio=3:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=6000 reso=0.1 flt_env=0.2 flt_d=0.15 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.12 punch=0.3 chorus=0.2 reverb=0.3 reverb_size=0.6",
  "arp_mode=Stairs arp_rate=1/16 arp_oct=2 arp_gate=0.35 arp_scale=Lydian",
  S("X x o x X o x x X x o x Xr2s1 o x x"),
  "arp_human=0.15")

P("Kalimba Weave", "Chunk Pluck",
  "Hold a minor 7th chord: a 12-step triplet kalimba that weaves low and high notes, afro-house style.",
  "osc1_wave=FM osc1_shape=0.2 fm_ratio=5:1 osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=4500 reso=0.1 flt_env=0.2 flt_d=0.12 flt_s=0 amp_d=0.25 amp_s=0 amp_r=0.1 vel_sens=0.7 tone=0.1 punch=0.3 reverb=0.3 width=1.2",
  "arp_mode=Weave arp_rate=1/8T arp_oct=2 arp_gate=0.35 arp_steps=12 arp_scale=Dorian",
  S("X x . x o x X . x x o ."),
  "arp_human=0.3")

P("Trap Bell Roll", "Chunk Pluck",
  "Hold a minor chord: icy bell runs with hi-hat style ratchets, half-time trap feel.",
  "osc1_wave=FM osc1_shape=0.5 fm_ratio=7:1 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=8000 reso=0.1 flt_env=0.1 flt_d=0.2 flt_s=0 amp_d=0.45 amp_s=0 amp_r=0.3 punch=0.3 reverb=0.35 delay=0.3 delay_time=1/8D delay_fb=0.35",
  "arp_mode=Roll arp_rate=1/16 arp_oct=2 arp_gate=0.4 arp_scale=Minor",
  S("X . x . xr3s3 . X . x . . xr2 X . xr4s3 ."),
  "arp_accent=0.4")

P("Psy Rubber Cascade", "Chunk Pluck",
  "Hold a 3-note chord: rubbery mono psy pluck, the Cascade runs fall and restart higher with a kick-like thump.",
  "voice_mode=Mono osc1_wave=Saw cutoff=600 reso=0.55 flt_env=0.65 flt_d=0.08 flt_s=0 amp_d=0.14 amp_s=0.05 amp_r=0.05 pitch_env=7 pitch_decay=0.03 drive_type=Hard drive=0.3 low_keep=0.7 punch=0.5 delay=0.2 delay_time=1/16D delay_fb=0.3",
  "arp_mode=Cascade arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_scale=Phrygian",
  S(". x x X . x x x . x X x . x x xr2"),
  "arp_accent=0.4")

P("Jungle Pinky Skank", "Chunk Pluck",
  "Hold a minor chord: short breakbeat plucks, the bass note on accents and the pinky-style arp in between.",
  "osc1_wave=Pulse osc1_shape=0.35 osc2_wave=Saw osc2_level=0.3 cutoff=2400 reso=0.3 flt_env=0.5 flt_d=0.08 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.05 drive_type=Soft drive=0.25 low_keep=0.7 punch=0.4 glue=0.25 delay=0.2 delay_time=1/8D delay_fb=0.3",
  "arp_mode=Pinky arp_rate=1/16 arp_oct=1 arp_gate=0.25 arp_scale=Minor",
  S("X . . x . . x o X . . . x . x ."),
  "arp_chunk=Bass_+_Arp arp_accent=0.6")

P("Tech House Thumb Pluck", "Chunk Pluck",
  "Hold a chord: the bottom note thumps under tick-short plucks, swung tech-house with a tube edge.",
  "osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=1500 reso=0.25 flt_env=0.5 flt_d=0.1 flt_s=0 amp_d=0.16 amp_s=0 amp_r=0.06 drive_type=Tube drive=0.3 low_keep=0.7 punch=0.55 glue=0.3",
  "arp_mode=Thumb arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.3",
  S("X . x . X . . x o . X . x . o x"),
  "arp_chunk=Bass_+_Arp arp_human=0.2")

P("Neon Pizzicato", "Chunk Pluck",
  "Hold a minor chord: an 80s pizzicato arp up and down, chorused and gently echoed.",
  "osc1_wave=Saw osc2_wave=Saw osc2_fine=10 osc2_level=0.5 flt_type=LP_12 cutoff=1800 reso=0.2 flt_env=0.5 flt_d=0.13 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.08 chorus=0.4 drive_type=Soft drive=0.15 punch=0.3 reverb=0.3 delay=0.3 delay_time=1/8D delay_fb=0.4",
  "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.3 arp_scale=Minor",
  S("X x o x x o x x X x o x x o x xr2s2"),
  "arp_human=0.1")

P("Afterhours Converge Pluck", "Chunk Pluck",
  "Hold a minor chord: melodic-techno pluck converging from both ends, long dotted delay behind it.",
  "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 cutoff=1000 reso=0.3 flt_env=0.5 flt_d=0.18 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.1 drive_type=Soft drive=0.15 punch=0.35 glue=0.2 delay=0.45 delay_time=1/8D delay_fb=0.5 reverb=0.4 reverb_size=0.8",
  "arp_mode=Converge arp_rate=1/16 arp_oct=2 arp_gate=0.35 arp_scale=Minor",
  S("X x . x . x x . X . x x . x . xp70"),
  "arp_accent=0.4")

P("Perreo Pluck Line", "Chunk Pluck",
  "Hold a minor chord: a reggaeton melody pluck following the 3-3-2 dembow, ratchet at the end of each bar.",
  "osc1_wave=Triangle osc2_wave=Saw osc2_level=0.3 cutoff=3000 reso=0.2 flt_env=0.4 flt_d=0.12 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.08 drive_type=Tube drive=0.2 low_keep=0.7 punch=0.4 chorus=0.15 reverb=0.2",
  "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.1 arp_scale=Minor",
  S("X . . x . . x . X . x . . x . xr2s2"),
  "arp_human=0.2")

P("Disco Octave Strings", "Chunk Pluck",
  "Hold a major 7th chord: plucked disco strings, every other note an octave down, shimmering with chorus.",
  "osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Square osc2_level=0.3 flt_type=LP_12 cutoff=2600 reso=0.15 flt_env=0.35 flt_d=0.14 flt_s=0 amp_d=0.18 amp_s=0 amp_r=0.08 chorus=0.35 chorus_rate=0.5 drive_type=Tube drive=0.15 punch=0.35 reverb=0.25",
  "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.3 arp_swing=0.1",
  S("o x x o X o x x o x x o X o xr2 x"),
  "arp_chunk=Octave_Bounce arp_human=0.2")

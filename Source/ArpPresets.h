/*
  ==============================================================================
    Mister Arp - ArpPresets.h
    (c)(p) 2026 Tully EDM Vibe

    Sound + arp settings + a 16-step pattern ("steps=", see setPatternFromCode):
      x on   X accent   o soft   . rest   _ tie   rN ratchet   pNN probability   +N/-N transpose
    Hold a chord to hear them.
  ==============================================================================
*/
#pragma once
#include "SynthParams.h"
#include "ArpPresetsV2.h"

namespace marp
{
    // The 104 presets up to 1.9 - never reorder or edit them: saved songs and host program numbers refer to their position.
    inline const std::vector<tsyn::Preset>& legacyPresets()
    {
        static const std::vector<tsyn::Preset> p = {
        // ------------------------------------------------------------------ TRANCE
        { "Trance Gate Arp", "Trance", "Rolling 16th supersaw pluck, accents on the beat. Hold a minor chord.",
          "osc1_wave=SuperSaw osc1_detune=0.4 cutoff=900 reso=0.2 flt_env=0.55 flt_d=0.2 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.25 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.3 width=1.3 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 steps=X,x,o,x,X,x,o,x,X,x,o,x,X,x,o,x volume=-2.7" },
        { "Uplifting Climb", "Trance", "Up/Down over 3 octaves with a dotted delay: the breakdown classic.",
          "osc1_wave=SuperSaw osc1_detune=0.45 osc2_wave=Saw osc2_oct=1 osc2_level=0.3 cutoff=1500 flt_env=0.45 flt_d=0.25 flt_s=0.1 amp_d=0.35 amp_s=0 amp_r=0.3 delay=0.35 delay_time=1/8D delay_fb=0.45 reverb=0.45 reverb_size=0.85 "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.6 steps=X,x,x,x,X,x,x,x,X,x,x,x,X,x,x,x volume=-4.0" },
        { "Offbeat Trance", "Trance", "Rests on the beat, notes on the offbeats.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 cutoff=1100 reso=0.3 flt_env=0.5 flt_d=0.15 flt_s=0 amp_d=0.25 amp_s=0 delay=0.25 delay_time=1/8D reverb=0.3 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=.,x,X,x,.,x,X,x,.,x,X,x,.,x,X,x volume=-0.2" },
        { "Vocal Trance Arp", "Trance", "Soft FM bell arp, wide and airy.",
          "osc1_wave=FM osc1_shape=0.3 fm_ratio=4:1 osc2_wave=Sine osc2_level=0.5 cutoff=9000 flt_env=0 amp_d=0.6 amp_s=0 amp_r=0.5 chorus=0.3 delay=0.3 delay_time=1/8D reverb=0.45 "
          "arp_mode=Up arp_rate=1/8 arp_oct=2 arp_gate=0.8 steps=X,x,x,x,X,x,x,x,X,x,x,x,X,x,x,x volume=-3.9" },
        { "Ratchet Riser", "Trance", "Ratchets on the last steps for a build-up feel.",
          "osc1_wave=SuperSaw osc1_detune=0.4 cutoff=1200 flt_env=0.5 flt_d=0.18 flt_s=0 amp_d=0.25 amp_s=0 reverb=0.3 delay=0.2 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,x,x,x,X,x,x,x,X,x,x,x,Xr2,xr2,xr3,xr4 volume=-1.5" },
        { "Classic 90s Arp", "Trance", "Square-saw pluck, Down/Up, the old-school way.",
          "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=1400 reso=0.35 flt_env=0.4 flt_d=0.2 flt_s=0 amp_d=0.25 amp_s=0 delay=0.3 delay_time=1/8D "
          "arp_mode=Down/Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 volume=3.0" },
        { "Euphoric 8ths", "Trance", "Slower 8th-note arp with a long tail.",
          "osc1_wave=SuperSaw osc1_detune=0.5 cutoff=2500 flt_env=0.3 flt_d=0.4 flt_s=0.2 amp_d=0.6 amp_s=0.1 amp_r=0.6 chorus=0.3 reverb=0.5 reverb_size=0.9 delay=0.25 "
          "arp_mode=Up/Down arp_rate=1/8 arp_oct=2 arp_gate=0.8 steps=X,x,x,x,x,x,x,x,X,x,x,x,x,x,x,x volume=-4.1" },
        { "Pinky Lead Arp", "Trance", "Pinky mode: every note alternates with the top note.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 cutoff=1800 flt_env=0.4 flt_d=0.2 flt_s=0.1 amp_d=0.3 amp_s=0.1 delay=0.3 delay_time=1/8D reverb=0.3 "
          "arp_mode=Pinky arp_rate=1/16 arp_oct=1 arp_gate=0.55 volume=-2.3" },

        // ------------------------------------------------------------------ PSY
        { "Psy Rolling Arp", "Psy", "Fast resonant 16ths with accent and ratchet for psytrance.",
          "voice_mode=Mono osc1_wave=Saw cutoff=800 reso=0.6 flt_env=0.6 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0.2 drive_type=Hard drive=0.25 delay=0.25 delay_time=1/16D delay_fb=0.4 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Phrygian arp_key=F# steps=X,x,o,x,X,x,o,xr2,X,x,o,x,X,x+12,o,x volume=3.0" },
        { "Goa Spiral", "Psy", "Converge mode squelch with a 16th delay.",
          "voice_mode=Mono osc1_wave=Saw osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.5 cutoff=1200 reso=0.55 flt_env=0.5 flt_d=0.15 flt_s=0 lfo_rate=0.4 lfo_shapemod=0.4 delay=0.3 delay_time=1/16D "
          "arp_mode=Converge arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Harmonic_Minor volume=1.0" },
        { "Full-On Twister", "Psy", "FM zaps jumping octaves with probability.",
          "osc1_wave=FM osc1_shape=0.6 fm_ratio=3:1 cutoff=700 reso=0.5 flt_env=0.75 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 delay=0.3 delay_time=1/16D "
          "arp_mode=Random arp_rate=1/16 arp_oct=3 arp_gate=0.4 steps=X,x,x,xp60,X,x,xp60,x,X,x,x,xp60,X,xr2,x,xp60 volume=6.0" },
        { "Dark Forest", "Psy", "Low, folded and random in Phrygian.",
          "voice_mode=Mono osc1_wave=Fold osc1_shape=0.6 cutoff=1400 reso=0.55 flt_env=0.4 flt_d=0.12 amp_d=0.15 amp_s=0.2 drive_type=Hard drive=0.3 lfo_shape=S&H lfo_sync=1/16 lfo_shapemod=0.4 "
          "arp_mode=Random arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_scale=Phrygian steps=X,x,.,x,X,.,x,x,X,x,.,x,X,xr3,.,x volume=0.4" },
        { "Acid Arp", "Psy", "303-style arp with slides (gate over 100%) and accents.",
          "voice_mode=Legato glide=0.05 osc1_wave=Saw cutoff=420 reso=0.8 flt_env=0.7 flt_d=0.18 flt_s=0 drive_type=Soft drive=0.4 delay=0.15 delay_time=1/16D "
          "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_gate=1.1 steps=X,o,x,o,X,o,x_,_,X,o,x,o,X+12,o,x,o volume=-0.1" },
        { "Hypno Triplets", "Psy", "16th triplets with a tempo-synced filter wobble.",
          "voice_mode=Mono osc1_wave=Square cutoff=900 reso=0.5 flt_env=0.4 flt_d=0.12 lfo_shape=Triangle lfo_sync=1/2 lfo_cutoff=0.3 amp_d=0.2 amp_s=0.3 delay=0.2 delay_time=1/8D "
          "arp_mode=Up/Down arp_rate=1/16T arp_oct=2 arp_gate=0.5 arp_steps=12 volume=-0.7" },
        { "Zen Psy Pluck", "Psy", "Softer psy pluck in minor pentatonic.",
          "osc1_wave=FM osc1_shape=0.3 fm_ratio=2:1 cutoff=2000 flt_env=0.4 flt_d=0.15 flt_s=0 amp_d=0.2 amp_s=0 delay=0.35 delay_time=1/8D delay_fb=0.45 reverb=0.3 "
          "arp_mode=Diverge arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor_Pentatonic volume=-3.0" },
        { "Thumb Bounce", "Psy", "Thumb mode: the bottom note bounces under the others.",
          "voice_mode=Mono osc1_wave=Saw cutoff=1000 reso=0.45 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0.1 drive_type=Soft drive=0.3 delay=0.2 delay_time=1/16D "
          "arp_mode=Thumb arp_rate=1/16 arp_oct=2 arp_gate=0.45 volume=4.5" },

        // ------------------------------------------------------------------ HOUSE & TECHNO
        { "Deep House Stab Arp", "House & Techno", "Swung chord stabs, deep and round.",
          "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=500 reso=0.35 flt_env=0.5 flt_d=0.25 flt_s=0 amp_d=0.35 amp_s=0 chorus=0.3 reverb=0.3 "
          "arp_mode=Chord arp_rate=1/16 arp_gate=0.5 arp_swing=0.35 steps=.,.,X,.,.,x,.,.,.,.,X,.,.,x,.,x volume=-2.2" },
        { "Melodic Techno", "House & Techno", "Dark saw arp, long delay, Afterlife style.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 cutoff=600 reso=0.4 flt_env=0.45 flt_d=0.3 flt_s=0 amp_d=0.4 amp_s=0 delay=0.4 delay_time=1/8D delay_fb=0.55 reverb=0.4 reverb_size=0.85 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_scale=Minor steps=X,x,x,x,X,x,x,.,X,x,x,x,X,x,.,x volume=-2.9" },
        { "Garage Organ", "House & Techno", "Swung organ-ish square arp.",
          "osc1_wave=Square osc2_wave=Sine osc2_oct=1 osc2_level=0.5 cutoff=3000 flt_env=0.2 amp_d=0.25 amp_s=0.3 amp_r=0.1 reverb=0.2 "
          "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.45 arp_swing=0.5 volume=-5.8" },
        { "Minimal Blip", "House & Techno", "Sparse sine blips with probability: never repeats the same way.",
          "osc1_wave=Sine cutoff=8000 flt_env=0 amp_d=0.12 amp_s=0 amp_r=0.08 delay=0.35 delay_time=1/8D delay_fb=0.5 reverb=0.25 "
          "arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.3 steps=X,.,xp50,.,xp70,.,xp40,x,X,.,xp50,.,xp70,xp30,.,x volume=2.9" },
        { "Tech House Pluck", "House & Techno", "Short plucky square with swing.",
          "osc1_wave=Square cutoff=700 reso=0.3 flt_env=0.55 flt_d=0.12 flt_s=0 amp_d=0.18 amp_s=0 delay=0.2 delay_time=1/8D "
          "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.3 steps=X,.,x,x,.,x,X,.,x,.,x,x,.,x,X,. volume=3.2" },
        { "Peak Time Arp", "House & Techno", "Driven saw arp for big-room techno.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 cutoff=900 reso=0.45 flt_env=0.5 flt_d=0.15 flt_s=0 amp_d=0.2 amp_s=0 drive_type=Hard drive=0.3 reverb=0.3 delay=0.2 delay_time=1/16D "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.45 volume=-3.8" },
        { "Afro Marimba", "House & Techno", "Marimba-like arp with a swung 12/8 groove.",
          "osc1_wave=Sine osc2_wave=Triangle osc2_oct=1 osc2_level=0.4 cutoff=6000 flt_env=0 amp_d=0.3 amp_s=0 amp_r=0.25 reverb=0.3 "
          "arp_mode=As_Played arp_rate=1/8T arp_oct=2 arp_gate=0.6 arp_steps=12 steps=X,x,o,X,x,o,X,o,x,X,o,x volume=-3.0" },
        { "Rave Stab Chords", "House & Techno", "90s rave stabs in chord mode, octave hopping.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.3 osc2_wave=Square osc2_level=0.5 cutoff=2500 flt_env=0.3 flt_d=0.2 amp_d=0.3 amp_s=0 reverb=0.3 "
          "arp_mode=Chord arp_rate=1/8 arp_oct=2 arp_gate=0.5 steps=X,.,x,.,X,x,.,x,X,.,x,.,X,.,x,x volume=-4.8" },

        // ------------------------------------------------------------------ MELODIC & AMBIENT
        { "Glass Cascade", "Melodic & Ambient", "Bell arp falling down three octaves into reverb.",
          "osc1_wave=FM osc1_shape=0.3 fm_ratio=7:1 cutoff=12000 flt_env=0 amp_d=1.2 amp_s=0 amp_r=1 reverb=0.55 reverb_size=0.9 delay=0.3 delay_time=1/4D "
          "arp_mode=Down arp_rate=1/16 arp_oct=3 arp_gate=0.7 volume=-10.7" },
        { "Music Box", "Melodic & Ambient", "Tiny, sweet sine-and-bell arp.",
          "osc1_wave=Sine osc2_wave=FM osc2_shape=0.25 osc2_level=0.4 osc2_oct=1 fm_ratio=4:1 cutoff=9000 flt_env=0 amp_d=0.6 amp_s=0 amp_r=0.6 reverb=0.4 "
          "arp_mode=Up/Down arp_rate=1/8 arp_oct=2 arp_gate=0.7 arp_scale=Major_Pentatonic volume=-4.1" },
        { "Slow Bloom", "Melodic & Ambient", "Slow-attack 8th arp that melts into a pad.",
          "osc1_wave=SuperSaw osc1_detune=0.4 amp_a=0.08 amp_d=0.8 amp_s=0.5 amp_r=1.5 cutoff=2500 flt_env=0.15 chorus=0.4 reverb=0.6 reverb_size=0.95 "
          "arp_mode=As_Played arp_rate=1/8 arp_oct=2 arp_gate=1.2 volume=-8.7" },
        { "Cinematic Pulse", "Melodic & Ambient", "Steady 8th pulse with a slow filter LFO.",
          "osc1_wave=Saw osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 cutoff=1200 reso=0.25 lfo_shape=Sine lfo_rate=0.1 lfo_cutoff=0.4 amp_d=0.3 amp_s=0.2 reverb=0.45 "
          "arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.6 volume=-0.9" },
        { "Harp Arp", "Melodic & Ambient", "Triangle harp, three octaves up and down.",
          "osc1_wave=Triangle osc2_wave=Saw osc2_oct=-1 osc2_level=0.15 cutoff=3500 flt_env=0.3 flt_d=0.4 flt_s=0 amp_d=0.9 amp_s=0 amp_r=0.7 reverb=0.45 "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.9 volume=-6.6" },
        { "Ambient Drift", "Melodic & Ambient", "Random notes with probability and a huge reverb.",
          "osc1_wave=Sine osc2_wave=Triangle osc2_oct=1 osc2_level=0.3 cutoff=5000 flt_env=0 amp_a=0.02 amp_d=1.5 amp_s=0 amp_r=1.5 reverb=0.7 reverb_size=1 delay=0.35 delay_time=1/4D delay_fb=0.55 "
          "arp_mode=Random arp_rate=1/8 arp_oct=3 arp_gate=0.9 arp_scale=Major_Pentatonic steps=X,.,xp50,.,xp60,.,.,xp40,x,.,xp50,.,xp60,.,.,xp40 volume=-4.2" },
        { "Lo-Fi Keys Arp", "Melodic & Ambient", "Warm FM keys with tremolo and swing.",
          "osc1_wave=FM osc1_shape=0.25 fm_ratio=1:1 cutoff=4000 flt_env=0 amp_d=1 amp_s=0.2 amp_r=0.4 lfo_rate=4 lfo_amp=0.2 chorus=0.4 drive_type=Crush drive=0.1 reverb=0.3 "
          "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.8 arp_swing=0.4 volume=-10.5" },

        // ------------------------------------------------------------------ SYNTHWAVE & RETRO
        { "Synthwave Drive", "Synthwave & Retro", "Chorused 16th saw arp, straight out of 1985.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 cutoff=1500 flt_env=0.4 flt_d=0.2 flt_s=0.1 amp_d=0.25 amp_s=0.2 chorus=0.5 delay=0.3 delay_time=1/8D reverb=0.4 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.6 volume=-2.1" },
        { "Berlin Sequence", "Synthwave & Retro", "Tangerine-style 16th sequence with filter movement.",
          "voice_mode=Mono osc1_wave=Saw osc2_wave=Pulse osc2_shape=0.3 osc2_level=0.5 cutoff=800 reso=0.45 flt_env=0.5 flt_d=0.15 flt_s=0 lfo_rate=0.15 lfo_cutoff=0.35 delay=0.3 delay_time=1/8D reverb=0.35 "
          "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,x,x,X,x,x,X,x,X,x,x,X,x,x,X,x volume=-4.9" },
        { "Chiptune Arp", "Synthwave & Retro", "Fast 32nd chord arp like an old game console.",
          "osc1_wave=Pulse osc1_shape=0.25 flt_type=LP_12 cutoff=20000 flt_env=0 amp_d=0.1 amp_s=0.6 amp_r=0.02 drive_type=Crush drive=0.3 "
          "arp_mode=Up arp_rate=1/32 arp_oct=1 arp_gate=0.9 volume=0.1" },
        { "Retro Bass Arp", "Synthwave & Retro", "Octave-jumping bass arp for driving tracks.",
          "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.6 cutoff=600 reso=0.3 flt_env=0.45 flt_d=0.15 flt_s=0.1 amp_d=0.2 amp_s=0.4 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.6 steps=X,x+12,x,x+12,X,x+12,x,x+12,X,x+12,x,x+12,X,x+12,x,x+12 volume=0.7" },
        { "80s Bell Arp", "Synthwave & Retro", "DX-style bell arp with chorus.",
          "osc1_wave=FM osc1_shape=0.4 fm_ratio=3:1 cutoff=8000 flt_env=0 amp_d=0.5 amp_s=0 amp_r=0.4 chorus=0.5 reverb=0.4 delay=0.25 "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.6 volume=-5.3" },
        { "Outrun Gallop", "Synthwave & Retro", "Galloping 8th + two 16ths rhythm.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 cutoff=1800 flt_env=0.35 flt_d=0.15 amp_d=0.2 amp_s=0.2 chorus=0.4 reverb=0.35 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,.,x,x,X,.,x,x,X,.,x,x,X,.,x,x volume=-0.0" },

        // ------------------------------------------------------------------ CHORDS & STABS
        { "Supersaw Chords", "Chords & Stabs", "Chord mode: the whole chord on every step.",
          "osc1_wave=SuperSaw osc1_detune=0.45 cutoff=4000 flt_env=0.2 amp_d=0.3 amp_s=0.2 reverb=0.35 width=1.3 "
          "arp_mode=Chord arp_rate=1/8 arp_gate=0.5 steps=X,.,x,.,X,x,.,x,X,.,x,.,X,.,x,. volume=-4.0" },
        { "Pumping Chords", "Chords & Stabs", "Sidechain-style chord pumps on every 8th.",
          "osc1_wave=SuperSaw osc1_detune=0.4 cutoff=6000 amp_a=0.03 amp_d=0.25 amp_s=0.3 reverb=0.3 "
          "arp_mode=Chord arp_rate=1/8 arp_gate=0.85 volume=-6.4" },
        { "Reggaeton Stab", "Chords & Stabs", "Dembow-ish chord rhythm.",
          "osc1_wave=Saw osc2_wave=Square osc2_level=0.5 cutoff=2500 flt_env=0.3 flt_d=0.15 amp_d=0.2 amp_s=0 reverb=0.2 "
          "arp_mode=Chord arp_rate=1/16 arp_gate=0.5 steps=X,.,.,x,.,.,X,.,X,.,.,x,.,.,X,. volume=-3.9" },
        { "House Piano Stabs", "Chords & Stabs", "FM piano chords, offbeat house rhythm.",
          "osc1_wave=FM osc1_shape=0.3 fm_ratio=1:1 osc2_wave=Triangle osc2_level=0.4 cutoff=6000 flt_env=0 amp_d=0.5 amp_s=0 amp_r=0.3 reverb=0.25 "
          "arp_mode=Chord arp_rate=1/8 arp_gate=0.5 steps=.,X,.,x,.,X,.,x,.,X,.,x,.,X,x,x volume=-4.5" },
        { "Trance Gate Chords", "Chords & Stabs", "16th gated chords with accents.",
          "osc1_wave=SuperSaw osc1_detune=0.4 cutoff=7000 amp_d=0.1 amp_s=0.8 amp_r=0.05 reverb=0.3 "
          "arp_mode=Chord arp_rate=1/16 arp_gate=0.6 steps=X,x,.,x,X,.,x,x,X,x,.,x,X,.,x,x volume=-7.6" },

        // ------------------------------------------------------------------ EXPERIMENTAL
        { "Probability Rain", "Experimental", "Every step has a chance to play: always different.",
          "osc1_wave=FM osc1_shape=0.35 fm_ratio=5:1 cutoff=9000 flt_env=0 amp_d=0.4 amp_s=0 amp_r=0.4 reverb=0.5 delay=0.35 delay_time=1/8D delay_fb=0.5 "
          "arp_mode=Random arp_rate=1/16 arp_oct=3 arp_gate=0.5 arp_scale=Dorian steps=xp70,xp40,xp60,xp30,xp70,xp40,xp60,xp30,xp70,xp40,xp60,xp30,xp70,xp40,xp60,xp30 volume=-2.9" },
        { "Glitch Ratchets", "Experimental", "Ratchets and rests for stuttering IDM lines.",
          "osc1_wave=Fold osc1_shape=0.5 cutoff=3000 reso=0.3 flt_env=0.3 amp_d=0.12 amp_s=0 drive_type=Crush drive=0.25 delay=0.2 delay_time=1/16D "
          "arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.4 steps=Xr3,.,x,xr2,.,Xr4,x,.,xr2,X,.,xr3,x,.,Xr2,x volume=6.0" },
        { "Polymeter 5", "Experimental", "5-step pattern against the 4/4 bar.",
          "osc1_wave=Square cutoff=1500 reso=0.35 flt_env=0.4 flt_d=0.12 amp_d=0.15 amp_s=0 delay=0.3 delay_time=1/8D reverb=0.3 "
          "arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_steps=5 steps=X,x,o,x+7,o volume=-3.1" },
        { "Polymeter 7", "Experimental", "7-step pattern drifting over the bar.",
          "osc1_wave=FM osc1_shape=0.4 fm_ratio=2:1 cutoff=3000 flt_env=0.3 flt_d=0.15 amp_d=0.2 amp_s=0 delay=0.3 reverb=0.3 "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_steps=7 steps=X,x,o,x,X,o,x-5 volume=-2.5" },
        { "Melody Maker", "Experimental", "Transposes per step: one held note becomes a tune.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 cutoff=1800 flt_env=0.4 flt_d=0.2 amp_d=0.3 amp_s=0.1 delay=0.3 delay_time=1/8D reverb=0.35 "
          "arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.6 arp_scale=Minor steps=X,x+3,x+7,x+10,X+12,x+10,x+7,x+3,X+5,x+8,x+12,x+8,X+3,x+7,x+5,x+2 volume=-3.1" },
        { "Tied Legato Line", "Experimental", "Ties make long notes inside a fast pattern.",
          "voice_mode=Legato glide=0.06 osc1_wave=Saw osc2_wave=Saw osc2_fine=8 osc2_level=0.6 cutoff=1600 reso=0.35 flt_env=0.35 lfo_rate=5.5 lfo_pitch=0.15 lfo_delay=0.3 reverb=0.3 "
          "arp_mode=As_Played arp_rate=1/16 arp_oct=2 arp_gate=0.9 steps=X,_,_,x,X,_,x,x,X,_,_,_,x,x,X,_ volume=-6.4" },

        // ------------------------------------------------------------------ NEW IN 1.2
        { "Afterlife Arc", "Melodic Techno", "Dark saw pluck climbing in triplets; long dotted echoes. Hold a minor chord.",
          "osc1_wave=Saw osc1_unison=2 osc1_detune=0.18 osc2_wave=Pulse osc2_oct=-1 osc2_level=0.3 flt_type=LP_12 cutoff=700 reso=0.4 flt_env=0.5 flt_d=0.22 flt_s=0 amp_d=0.3 amp_s=0 amp_r=0.3 delay=0.4 delay_time=1/8D delay_fb=0.55 reverb=0.45 reverb_size=0.85 width=1.2 "
          "arp_mode=Up arp_rate=1/8T arp_oct=2 arp_gate=0.5 steps=X,x,x,o,x,x,X,x,x,o,x,x volume=-4.9" },
        { "Rolling Minor Sixteenths", "Melodic Techno", "Hypnotic 16th sequence with a skipped step that keeps it moving.",
          "osc1_wave=Saw cutoff=520 reso=0.55 flt_env=0.55 flt_d=0.14 flt_s=0 flt_key=0.6 amp_d=0.2 amp_s=0 amp_r=0.12 delay=0.3 delay_time=1/16D delay_fb=0.5 reverb=0.3 "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=1 arp_gate=0.45 steps=X,x,.,x,x,x,.,x,X,x,.,x,x,o,x,. volume=2.2" },
        { "Sunrise Bells", "Melodic & Ambient", "FM bells in random order with probability, like wind chimes over a pad.",
          "osc1_wave=FM fm_ratio=3:1 osc1_shape=0.35 osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=12000 flt_env=0 amp_d=1.2 amp_s=0 amp_r=1.0 chorus=0.25 delay=0.35 delay_time=1/4D delay_fb=0.45 reverb=0.6 reverb_size=0.9 width=1.3 "
          "arp_mode=Random arp_rate=1/8 arp_oct=3 arp_gate=0.8 steps=X,xp70,op60,x,Xp80,.,xp70,o volume=-9.3" },
        { "Kalimba Walk", "Afro & Organic", "Wooden sine pluck stepping up and down with a light shuffle.",
          "osc1_wave=Sine osc1_level=0.9 osc2_wave=Triangle osc2_oct=2 osc2_level=0.25 cutoff=4000 flt_env=0.3 flt_d=0.08 flt_s=0 amp_d=0.35 amp_s=0 amp_r=0.25 reverb=0.3 reverb_size=0.5 "
          "arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.6 arp_swing=0.25 steps=X,x,o,x,x,o,X,x,o,x,x,o,x,x,o,x volume=-4.9" },
        { "Afro House Guitar", "Afro & Organic", "Muted plucked-string figure with off-beat accents and a 1/8 shuffle.",
          "osc1_wave=Pulse osc1_shape=0.25 osc2_wave=Saw osc2_level=0.3 osc2_fine=6 flt_type=Band cutoff=1500 reso=0.35 flt_env=0.4 flt_d=0.1 flt_s=0 amp_d=0.18 amp_s=0 amp_r=0.1 chorus=0.2 delay=0.2 delay_time=1/8 delay_fb=0.3 reverb=0.25 "
          "arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.4 arp_swing=0.3 steps=x,.,X,x,.,x,X,.,x,.,X,x,.,x,X,o volume=3.5" },
        { "Balafon Run", "Afro & Organic", "Bright mallet tone running through the chord with ratchets on the turn.",
          "osc1_wave=Triangle osc1_level=0.85 osc2_wave=Sine osc2_semi=12 osc2_level=0.35 cutoff=6000 flt_env=0.25 flt_d=0.07 flt_s=0 amp_d=0.22 amp_s=0 amp_r=0.15 reverb=0.3 "
          "arp_mode=Converge arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,x,x,x,X,x,xr2,x,X,x,x,x,X,x,xr3,o volume=-2.0" },
        { "Tension Ostinato", "Cinematic", "Low staccato strings-like pulse for trailers; accents every third step.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 flt_type=LP_12 cutoff=1100 reso=0.15 flt_env=0.35 flt_d=0.15 flt_s=0.1 amp_d=0.2 amp_s=0.2 amp_r=0.12 reverb=0.4 reverb_size=0.85 width=1.2 "
          "arp_mode=Thumb arp_rate=1/16 arp_oct=1 arp_gate=0.55 steps=X,x,x,X,x,x,X,x,x,X,x,x,X,x,X,x volume=-4.8" },
        { "Harp Glissando", "Cinematic", "Fast up-down sweep across four octaves, like a harp run into a chorus.",
          "osc1_wave=Triangle osc2_wave=Sine osc2_oct=1 osc2_level=0.3 cutoff=7000 flt_env=0.2 flt_d=0.1 flt_s=0 amp_d=0.6 amp_s=0 amp_r=0.6 reverb=0.55 reverb_size=0.85 width=1.2 "
          "arp_mode=Up/Down arp_rate=1/32 arp_oct=4 arp_gate=0.9 steps=X,x,x,x,x,x,x,x,x,x,x,x,x,x,x,x volume=-10.6" },
        { "Breakbeat Stabs", "Breaks & DnB", "Syncopated chord stabs on a breakbeat grid. Hold a 7th chord.",
          "osc1_wave=Square osc1_unison=3 osc1_detune=0.25 osc2_wave=Saw osc2_level=0.4 cutoff=1800 reso=0.3 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.1 reverb=0.2 "
          "arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.4 steps=X,.,.,x,.,.,X,.,.,x,.,X,.,.,x,. volume=-4.0" },
        { "Liquid Roller", "Breaks & DnB", "Soft Rhodes-like FM arp for liquid drum & bass at 170.",
          "osc1_wave=FM fm_ratio=1:1 osc1_shape=0.25 osc2_wave=Sine osc2_level=0.4 cutoff=5000 flt_env=0.15 amp_d=0.5 amp_s=0.2 amp_r=0.4 chorus=0.35 delay=0.25 delay_time=1/8D reverb=0.4 width=1.2 "
          "arp_mode=Pinky arp_rate=1/16 arp_oct=2 arp_gate=0.7 steps=X,x,o,x,x,o,x,x,X,x,o,x,x,o,x,o volume=-9.4" },
        { "Lo-Fi Tape Keys", "Lo-Fi", "Dusty, slightly detuned keys rolling through the chord with a lazy swing.",
          "osc1_wave=Triangle osc1_level=0.8 osc2_wave=Square osc2_level=0.15 osc2_fine=-12 noise=0.04 cutoff=2400 reso=0.1 flt_env=0.2 flt_d=0.3 flt_s=0.2 amp_d=0.6 amp_s=0.2 amp_r=0.5 lfo_rate=0.6 lfo_pitch=0.04 chorus=0.3 reverb=0.3 "
          "arp_mode=As_Played arp_rate=1/8 arp_oct=1 arp_gate=0.8 arp_swing=0.4 steps=X,x,x,o,x,x,x,o volume=-3.7" },
        { "Lo-Fi Music Box", "Lo-Fi", "Small, warm music box with skipped notes, made for chill beats.",
          "osc1_wave=Sine osc1_level=0.8 osc2_wave=Sine osc2_oct=2 osc2_level=0.2 noise=0.03 cutoff=3500 flt_env=0.1 amp_d=0.7 amp_s=0 amp_r=0.6 lfo_rate=0.5 lfo_pitch=0.03 reverb=0.4 reverb_size=0.6 "
          "arp_mode=Down arp_rate=1/8 arp_oct=2 arp_gate=0.7 arp_swing=0.2 steps=X,x,xp60,x,o,x,xp70,. volume=-4.8" },

        // ------------------------------------------------------------------ SQ TECHNO MORPHING (new in 1.4): driving sequences whose sound morphs over the bars
        { "SQ Techno Trance", "SQ Techno Morphing", "Driving supersaw sequence with octave and fifth jumps; the filter, resonance and space swell over 4 bars. Hold a minor chord.",
          "osc1_wave=SuperSaw osc1_detune=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.35 cutoff=700 reso=0.35 flt_env=0.5 flt_d=0.18 flt_s=0.05 amp_d=0.25 amp_s=0.1 amp_r=0.15 delay=0.25 delay_time=1/8D delay_fb=0.4 reverb=0.25 arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,x,x+12,x,X,x,_,x,X,x,x+7,x,X,xr2,x+12,x morph_bars=4_bars morph_curve=Sweep morph_cut=0.55 morph_reso=0.3 morph_env=0.3 morph_fx=0.4 volume=-2.0" },
        { "SQ Techno Trance Lift", "SQ Techno Morphing", "The Techno Trance sequence as a 16-bar lift: it opens, brightens and widens all the way, then starts again.",
          "osc1_wave=SuperSaw osc1_detune=0.35 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=550 reso=0.3 flt_env=0.5 flt_d=0.18 flt_s=0.05 amp_d=0.25 amp_s=0.1 amp_r=0.15 delay=0.2 delay_time=1/8D delay_fb=0.4 reverb=0.2 width=1.2 arp_mode=Up arp_rate=1/16 arp_oct=3 arp_gate=0.5 steps=X,x,x+12,x,X,x,x+7,x,X,x,x+12,x,X,xr2,xr3,x+12 morph_bars=16_bars morph_curve=Ramp morph_cut=0.7 morph_reso=0.2 morph_fx=0.6 volume=-1.7" },
        { "SQ Acid Morph", "SQ Techno Morphing", "Squelchy acid line with slides and octave drops; resonance and drive climb every 2 bars.",
          "voice_mode=Legato glide=0.05 osc1_wave=Saw cutoff=380 reso=0.75 flt_env=0.7 flt_d=0.2 flt_s=0 flt_key=0.3 drive_type=Soft drive=0.35 delay=0.15 delay_time=1/16D arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.7 steps=X,x,x+12,o,X,_,x,x-12,X,x,x+12,o,X,x_,_,x morph_bars=2_bars morph_curve=Ramp morph_cut=0.6 morph_reso=0.25 morph_drive=0.4 volume=-2.0" },
        { "SQ Rolling Berlin", "SQ Techno Morphing", "Endless 16th Berlin-school sequence; the filter and waveshape travel over 8 bars.",
          "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.4 cutoff=600 reso=0.3 flt_env=0.45 flt_d=0.15 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.12 delay=0.3 delay_time=1/8D delay_fb=0.45 reverb=0.2 arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=x,x,x,x,X,x,x,x,x,x,x,x,X,x,x,x morph_bars=8_bars morph_curve=Sweep morph_cut=0.7 morph_env=0.3 morph_shape=0.3 volume=-2.0" },
        { "SQ Hypnotic Pulse", "SQ Techno Morphing", "Pulse sequence with rests that pull the groove; pulse width and filter step through four states.",
          "osc1_wave=Pulse osc1_shape=0.3 cutoff=900 reso=0.25 flt_env=0.35 flt_d=0.12 flt_s=0.05 amp_d=0.18 amp_s=0 delay=0.25 delay_time=1/8D reverb=0.2 arp_mode=Converge arp_rate=1/16 arp_oct=1 arp_gate=0.5 steps=X,.,x,x,.,x,X,.,x,.,x,x,X,.,xr2,. morph_bars=4_bars morph_curve=Steps morph_shape=0.5 morph_cut=0.4 morph_fx=0.3 volume=-1.4" },
        { "SQ Peak Time Stab", "SQ Techno Morphing", "Syncopated peak-time chord stabs; each bar lands on a new filter and drive setting.",
          "osc1_wave=Square osc1_unison=3 osc1_detune=0.2 osc2_wave=Saw osc2_level=0.4 cutoff=1200 reso=0.3 flt_env=0.5 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.1 drive_type=Hard drive=0.2 reverb=0.2 arp_mode=Chord arp_rate=1/16 arp_oct=1 arp_gate=0.35 steps=X,.,.,x,.,.,X,.,.,x,.,.,X,.,x,. morph_bars=2_bars morph_curve=Random morph_cut=0.4 morph_drive=0.3 volume=-4.1" },
        { "SQ Dark Rumble", "SQ Techno Morphing", "Low, driven rolling sequence for dark techno; the low end growls open and closed over 4 bars.",
          "osc1_wave=Saw osc2_wave=Saw osc2_oct=-1 osc2_level=0.6 sub_level=0.3 cutoff=300 reso=0.4 flt_env=0.5 flt_d=0.2 flt_s=0.05 amp_d=0.2 amp_s=0.1 drive_type=Soft drive=0.4 arp_mode=Down arp_rate=1/16 arp_oct=1 arp_gate=0.55 steps=X,x,o,x,X,x,o,x,X,x,o,x,X,xr2,o,x morph_bars=4_bars morph_curve=Sweep morph_cut=0.5 morph_reso=0.3 morph_drive=0.3 volume=-0.2" },
        { "SQ Trance Gate Morph", "SQ Techno Morphing", "Gated supersaw sequence that builds over 8 bars: brighter and wider every bar, then back to the start.",
          "osc1_wave=SuperSaw osc1_detune=0.45 cutoff=2500 reso=0.1 flt_env=0.2 amp_d=0.1 amp_s=0.6 amp_r=0.08 delay=0.2 delay_time=1/8D reverb=0.3 width=1.2 arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.4 steps=X,x,.,x,X,.,x,x,X,x,.,x,X,.,x,x morph_bars=8_bars morph_curve=Ramp morph_cut=0.6 morph_fx=0.5 volume=-1.6" },
        { "SQ Melodic Techno Arc", "SQ Techno Morphing", "Up and down through three octaves with fifths and octaves in the pattern; a 16-bar arc of filter, shape and space.",
          "osc1_wave=Saw osc1_unison=2 osc1_detune=0.15 osc2_wave=Pulse osc2_oct=-1 osc2_level=0.3 cutoff=800 reso=0.3 flt_env=0.45 flt_d=0.25 flt_s=0.1 amp_d=0.3 amp_s=0.1 delay=0.35 delay_time=1/4D delay_fb=0.45 reverb=0.35 arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.55 steps=X,x,x,x+7,x,x,X,x,x,x+12,x,x,X,x,x+7,x morph_bars=16_bars morph_curve=Sweep morph_cut=0.6 morph_shape=0.3 morph_fx=0.4 volume=-3.6" },
        { "SQ Minimal Blip Morph", "SQ Techno Morphing", "Sparse FM blips with chance on every other step; the tone changes every bar.",
          "osc1_wave=FM osc1_shape=0.2 fm_ratio=2:1 cutoff=3000 flt_env=0.2 amp_d=0.12 amp_s=0 amp_r=0.1 delay=0.3 delay_time=1/8D delay_fb=0.4 reverb=0.25 arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,.,xp60,.,x,.,.,xp50,X,.,xp70,.,x,.,xr2p50,. morph_bars=4_bars morph_curve=Random morph_shape=0.6 morph_fx=0.4 volume=3.0" },
        { "SQ Rave Hoover Seq", "SQ Techno Morphing", "Fat detuned rave sequence with octave leaps; it sweeps darker and drier, then back, every 2 bars.",
          "osc1_wave=Saw osc1_unison=5 osc1_detune=0.6 osc2_wave=Saw osc2_oct=-1 osc2_level=0.5 cutoff=1500 reso=0.2 flt_env=0.2 amp_s=0.8 amp_r=0.15 reverb=0.25 arp_mode=Up arp_rate=1/8 arp_oct=1 arp_gate=0.9 steps=X,x,x+12,x,X,x,x-12,x morph_bars=2_bars morph_curve=Sweep morph_cut=-0.4 morph_drive=0.3 volume=-5.7" },
        { "SQ Industrial Grind", "SQ Techno Morphing", "Folded, distorted ratchet sequence; the fold and filter rip open across every bar.",
          "osc1_wave=Fold osc1_shape=0.6 cutoff=1100 reso=0.4 flt_env=0.4 flt_d=0.1 flt_s=0.05 amp_d=0.15 amp_s=0.05 drive_type=Hard drive=0.4 arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.5 steps=X,x,xr2,x,X,.,x,xr3,X,x,xr2,.,X,x,xr4,x morph_bars=1_bar morph_curve=Ramp morph_shape=0.4 morph_cut=0.4 volume=0.1" },
        { "SQ Offbeat Bassline", "SQ Techno Morphing", "Offbeat 16th bass sequence, rests on every kick; it breathes open over 4 bars.",
          "osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 cutoff=450 reso=0.35 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.08 arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5 steps=.,x,X,x,.,x,X,x,.,x,X,x,.,x,X,x morph_bars=4_bars morph_curve=Sweep morph_cut=0.5 morph_env=0.3 volume=5.4" },
        { "SQ Euphoric Morph", "SQ Techno Morphing", "Three-octave supersaw cascade that rises into a wash over 16 bars - the breakdown in one note.",
          "osc1_wave=SuperSaw osc1_detune=0.45 osc2_wave=Saw osc2_oct=1 osc2_level=0.15 cutoff=1500 flt_env=0.4 flt_d=0.3 flt_s=0.1 amp_d=0.35 amp_s=0.05 amp_r=0.3 delay=0.3 delay_time=1/8D reverb=0.4 reverb_size=0.85 arp_mode=Up arp_rate=1/16 arp_oct=3 arp_gate=0.6 steps=X,x,x,x,X,x,x,x,X,x,x,x,X,x,xr2,xr3 morph_bars=16_bars morph_curve=Ramp morph_cut=0.5 morph_fx=0.5 volume=-4.4" },
        { "SQ Psy Roller", "SQ Techno Morphing", "Psytrance roller: rests on the kick, tight 16ths between; the filter snaps a little wider every bar.",
          "osc1_wave=Saw cutoff=700 reso=0.5 flt_env=0.6 flt_d=0.1 flt_s=0 amp_d=0.12 amp_s=0 amp_r=0.06 drive_type=Soft drive=0.2 arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.6 steps=.,x,x,x,.,x,x,x,.,x,x,x,.,x,x,x morph_bars=1_bar morph_curve=Sweep morph_cut=0.35 morph_reso=0.25 volume=6.0" },
        { "SQ Detroit Chords", "SQ Techno Morphing", "Swinging Detroit chord sequence in fifths; the chords open and fall back into the echoes over 8 bars.",
          "osc1_wave=Square osc1_unison=3 osc1_detune=0.2 osc2_wave=Saw osc2_semi=7 osc2_level=0.4 cutoff=900 reso=0.25 flt_env=0.45 flt_d=0.2 flt_s=0.1 amp_d=0.3 amp_s=0.1 delay=0.3 delay_time=1/8D reverb=0.3 arp_mode=Chord arp_rate=1/8 arp_oct=1 arp_gate=0.5 arp_swing=0.25 steps=X,.,x,.,.,x,.,x morph_bars=8_bars morph_curve=Sweep morph_cut=0.5 morph_fx=0.4 volume=-9.6" },
        { "SQ Glitch Ratchet", "SQ Techno Morphing", "Random ratchets and stutters; the shape and filter jump to a new place every bar.",
          "osc1_wave=Square cutoff=2000 reso=0.2 flt_env=0.3 flt_d=0.1 amp_d=0.15 amp_s=0 amp_r=0.08 delay=0.2 delay_time=1/16 arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.45 steps=Xr2,x,.,xr3,x,.,Xr4,x,x,.,xr2,x,Xr3,.,x,xr4 morph_bars=2_bars morph_curve=Random morph_cut=0.5 morph_shape=0.5 volume=2.9" },
        { "SQ Warehouse Pluck", "SQ Techno Morphing", "Thumb-style pluck sequence for warehouse techno; four filter states per 4 bars.",
          "osc1_wave=Triangle osc2_wave=Saw osc2_level=0.4 cutoff=1000 reso=0.2 flt_env=0.5 flt_d=0.15 flt_s=0 amp_d=0.2 amp_s=0 amp_r=0.12 delay=0.25 delay_time=1/8D reverb=0.25 arp_mode=Thumb arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,x,x,X,x,x,X,x,x,X,x,x,X,x,X,x morph_bars=4_bars morph_curve=Steps morph_cut=0.5 morph_reso=0.3 volume=-1.0" },
        { "SQ Afterhours Drift", "SQ Techno Morphing", "Slow dotted-eighth sequence falling through two octaves; a 16-bar drift of filter, shape and long echoes.",
          "osc1_wave=Pulse osc1_shape=0.25 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=650 reso=0.3 flt_env=0.4 flt_d=0.3 flt_s=0.1 amp_d=0.4 amp_s=0.1 amp_r=0.3 delay=0.4 delay_time=1/8D delay_fb=0.55 reverb=0.4 arp_mode=Down arp_rate=1/8D arp_oct=2 arp_gate=0.6 morph_bars=16_bars morph_curve=Sweep morph_cut=0.6 morph_shape=0.4 morph_fx=0.4 volume=-0.7" },
        { "SQ Hard Techno Drive", "SQ Techno Morphing", "Relentless driven 16ths for hard techno; drive and filter build through every bar.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.25 cutoff=1400 reso=0.3 flt_env=0.5 flt_d=0.08 flt_s=0 amp_d=0.12 amp_s=0.05 amp_r=0.06 drive_type=Hard drive=0.5 arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.4 steps=X,x,X,x,X,x,X,x,X,x,X,x,X,xr2,X,xr3 morph_bars=1_bar morph_curve=Ramp morph_cut=0.3 morph_drive=0.3 volume=0.9" },

        // ------------------------------------------------------------------ GRITTY & DRIVING (1.6)
        { "Distorted Rolling 16ths", "Gritty & Driving", "Hard-clipped saw rolling in 16ths with an octave jump - a relentless techno engine.",
          "voice_mode=Mono osc1_wave=Saw osc1_unison=2 osc1_detune=0.1 cutoff=1400 reso=0.4 flt_env=0.5 flt_d=0.12 flt_s=0.1 amp_d=0.2 amp_s=0.3 drive_type=Hard drive=0.55 delay=0.15 delay_time=1/16D arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5 steps=X,x,x+12,x,X,x,x,x+12,X,x,x+12,x,X,x,xr2,x low_keep=0.6 punch=0.35 glue=0.2 volume=-4.5" },
        { "Crushed Gallop", "Gritty & Driving", "Bit-crushed square in a galloping 8th-16th-16th rhythm.",
          "voice_mode=Mono osc1_wave=Square osc2_wave=Square osc2_oct=-1 osc2_level=0.35 cutoff=2500 reso=0.3 flt_env=0.35 flt_d=0.15 amp_d=0.18 amp_s=0.2 drive_type=Crush drive=0.5 arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.45 steps=X,.,x,x,X,.,x,x,X,.,x,x,X,.,xr2,x low_keep=0.6 punch=0.35 glue=0.2 volume=-4.5" },
        { "Industrial Fold Arp", "Gritty & Driving", "Wavefolded pulse with random 16th shape moves: metallic and restless.",
          "voice_mode=Mono osc1_wave=Fold osc1_shape=0.6 cutoff=2000 reso=0.45 flt_env=0.4 flt_d=0.15 flt_s=0.2 amp_d=0.2 amp_s=0.3 drive_type=Hard drive=0.35 lfo_shape=S&H lfo_sync=1/16 lfo_shapemod=0.5 delay=0.2 delay_time=1/8D delay_fb=0.4 arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.45 arp_scale=Phrygian steps=X,x,x,x,X,x,xp70,x,X,x,x,xr2,X,x,xp70,x low_keep=0.6 punch=0.35 glue=0.2 volume=-5.2" },
        { "Acid Driver", "Gritty & Driving", "Driven acid sequence with slides and accents; the resonance and drive climb over 4 bars.",
          "voice_mode=Legato glide=0.05 osc1_wave=Saw cutoff=420 reso=0.8 flt_env=0.72 flt_d=0.18 flt_s=0 flt_key=0.3 flt_drive=0.5 drive_type=Hard drive=0.45 delay=0.15 delay_time=1/16D arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.7 steps=X,x,x+12,x,X,x_,_,x,X,x,x-12,x,X,x+12,x,x morph_bars=4_bars morph_curve=Ramp morph_cut=0.5 morph_reso=0.2 morph_drive=0.4 low_keep=0.6 punch=0.35 glue=0.2 volume=-5.7" },
        { "Peak Time Pulse", "Gritty & Driving", "Distorted supersaw stabs on the off-beats with ratchets: peak-time techno and hard dance.",
          "osc1_wave=SuperSaw osc1_detune=0.3 cutoff=3000 reso=0.3 flt_env=0.4 flt_d=0.15 flt_s=0.2 amp_d=0.2 amp_s=0.2 drive_type=Hard drive=0.5 reverb=0.15 arp_mode=Chord arp_rate=1/16 arp_gate=0.4 steps=.,.,X,.,.,.,X,.,.,.,X,.,.,xr2,X,. low_keep=0.6 punch=0.35 glue=0.2 volume=-8.7" },
        { "Grind Bass Sequence", "Gritty & Driving", "Low, gritty bass sequence with a sub: hold one note for a driving bassline.",
          "voice_mode=Mono osc1_wave=Saw sub_level=0.5 cutoff=700 reso=0.4 flt_env=0.55 flt_d=0.15 flt_s=0.1 amp_d=0.22 amp_s=0.3 drive_type=Fold drive=0.35 arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.55 steps=X,x,x,x-12,X,x,x,x,X,x,x-12,x,X,x,xr2,x low_keep=0.6 punch=0.35 glue=0.2 volume=-4.5" },
        { "Noise Gate Stabs", "Gritty & Driving", "Saw and noise chord stabs gated hard in a broken pattern - breaks and industrial.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 noise=0.3 cutoff=2200 reso=0.35 flt_env=0.5 flt_d=0.12 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.06 drive_type=Hard drive=0.4 delay=0.2 delay_time=1/16D delay_fb=0.35 arp_mode=Chord arp_rate=1/16 arp_gate=0.35 steps=X,.,x,.,.,X,.,x,.,.,X,.,x,.,X,x low_keep=0.6 punch=0.35 glue=0.2 volume=-3.9" },
        { "Rave Stab Run", "Gritty & Driving", "Detuned rave stabs running up and down three octaves with a crunchy edge.",
          "osc1_wave=Pulse osc1_shape=0.3 osc1_unison=4 osc1_detune=0.4 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 cutoff=3500 reso=0.2 flt_env=0.3 flt_d=0.2 amp_d=0.25 amp_s=0.3 drive_type=Soft drive=0.6 reverb=0.2 arp_mode=Up/Down arp_rate=1/16 arp_oct=3 arp_gate=0.5 steps=X,x,x,x,X,x,x,x,X,x,x,x,X,xr2,x,x low_keep=0.6 punch=0.35 glue=0.2 volume=-10.3" },
        { "Dark Morph Engine", "Gritty & Driving", "Folded saw sequence whose shape, filter and drive slowly travel over 8 bars.",
          "voice_mode=Mono osc1_wave=Fold osc1_shape=0.4 osc2_wave=Saw osc2_oct=-1 osc2_level=0.4 cutoff=1100 reso=0.45 flt_env=0.45 flt_d=0.15 flt_s=0.15 amp_d=0.25 amp_s=0.3 drive_type=Hard drive=0.3 delay=0.15 delay_time=1/8D arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor steps=X,x,x,x,X,x,x,x,X,x,x,x,X,x,x,x morph_bars=8_bars morph_curve=Sweep morph_cut=0.5 morph_shape=0.4 morph_drive=0.35 low_keep=0.6 punch=0.35 glue=0.2 volume=-5.5" },
        { "Triplet Grinder", "Gritty & Driving", "Driven square in 16th triplets with accents every third step - rolling and hypnotic.",
          "voice_mode=Mono osc1_wave=Square osc2_wave=Saw osc2_semi=7 osc2_level=0.3 cutoff=1600 reso=0.35 flt_env=0.45 flt_d=0.12 flt_s=0.1 amp_d=0.18 amp_s=0.2 drive_type=Hard drive=0.45 arp_mode=Up/Down arp_rate=1/16T arp_oct=2 arp_gate=0.5 arp_steps=12 steps=X,x,x,X,x,x,X,x,x,X,xr2,x low_keep=0.6 punch=0.35 glue=0.2 volume=-6.1" },
        { "Crunch Pluck Drive", "Gritty & Driving", "Short FM pluck through the crusher, driving 16ths with random accents.",
          "osc1_wave=FM osc1_shape=0.55 fm_ratio=2:1 cutoff=2800 reso=0.3 flt_env=0.55 flt_d=0.1 flt_s=0 amp_d=0.15 amp_s=0 amp_r=0.08 drive_type=Crush drive=0.4 delay=0.25 delay_time=1/8D delay_fb=0.4 arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.45 steps=X,x,xp60,x,X,xp60,x,x,X,x,xp60,x,X,x,xr3,x low_keep=0.6 punch=0.35 glue=0.2 volume=-3.6" },
        { "Warehouse Stomp", "Gritty & Driving", "Heavy, distorted 8th-note chords with a filter pump - big-room warehouse power.",
          "osc1_wave=Saw osc1_unison=5 osc1_detune=0.3 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 cutoff=2000 reso=0.3 flt_env=0.35 flt_d=0.2 flt_s=0.3 drive_type=Hard drive=0.55 lfo_shape=Saw lfo_sync=1/8 lfo_cutoff=0.3 reverb=0.2 arp_mode=Chord arp_rate=1/8 arp_gate=0.6 steps=X,x,X,x,X,x,X,xr2,X,x,X,x,X,x,X,x low_keep=0.6 punch=0.35 glue=0.2 volume=-10.5" },
        { "Laser Zap Sequence", "Deep Impact", "Every 16th fires in from two octaves up through a tube: a laser-gun sequence with real punch.",
          "voice_mode=Mono osc1_wave=Saw osc1_unison=2 osc1_detune=0.12 cutoff=2400 reso=0.3 flt_env=0.4 flt_d=0.12 flt_s=0.15 amp_d=0.2 amp_s=0.25 pitch_env=24 pitch_decay=0.03 drive_type=Tube drive=0.5 low_keep=0.5 punch=0.5 delay=0.2 delay_time=1/8D arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 steps=X,x,x,x,X,x,x+12,x,X,x,x,x,X,x,xr2,x volume=-4.4" },
        { "Tube Bass Roller", "Deep Impact", "A deep rolling bassline: the top is driven hot through a tube, the sub stays clean and heavy.",
          "voice_mode=Mono osc1_wave=Saw osc2_wave=Square osc2_oct=-1 osc2_level=0.5 sub_level=0.5 cutoff=700 reso=0.35 flt_env=0.5 flt_d=0.15 flt_s=0.1 amp_d=0.22 amp_s=0.3 drive_type=Tube drive=0.65 low_keep=0.85 eq_low=3 punch=0.45 glue=0.3 arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.6 steps=o,x,x,x,o,x,x,x,o,x,x,x,o,x,xr2,x volume=-8.2" },
        { "Rectifier Rave", "Deep Impact", "A rectified square with accents and ratchets: raw, octave-doubled rave energy.",
          "voice_mode=Mono osc1_wave=Square osc2_wave=Saw osc2_semi=12 osc2_level=0.25 cutoff=2200 reso=0.35 flt_env=0.4 flt_d=0.12 flt_s=0.15 amp_d=0.18 amp_s=0.2 drive_type=Rectify drive=0.5 punch=0.4 tone=0.15 arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.45 steps=X,x,x,X,x,x,X,x,xr2,X,x,x,X,x,xr3,x volume=-1.1" },
        { "Fuzz Gallop", "Deep Impact", "Fuzzed saws in a galloping rhythm, glued together: a heavy, driving sequence for big rooms.",
          "voice_mode=Mono osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 cutoff=2600 reso=0.25 flt_env=0.3 flt_d=0.15 amp_d=0.2 amp_s=0.3 drive_type=Fuzz drive=0.5 low_keep=0.6 glue=0.45 arp_mode=Up arp_rate=1/16 arp_oct=1 arp_gate=0.5 steps=X,.,x,x,X,.,x,x,X,.,x,x,X,.,xr2,x volume=-2.2" },
        { "Psy Thump Bass", "Deep Impact", "Offbeat psytrance bass: a sine and square with a kick-like pitch thump on every hit.",
          "voice_mode=Mono osc1_wave=Square osc2_wave=Sine osc2_oct=-1 osc2_level=0.7 cutoff=900 reso=0.25 flt_env=0.45 flt_d=0.08 flt_s=0 amp_d=0.1 amp_s=0 amp_r=0.04 pitch_env=12 pitch_decay=0.02 drive_type=Tube drive=0.4 low_keep=0.8 punch=0.8 eq_low=3 arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.6 steps=.,x,x,x,.,x,x,x,.,x,x,x,.,x,x,x volume=-6.7" },
        { "Analog Drift Sequence", "Deep Impact", "A Berlin-school saw sequence that drifts like old hardware and opens up on the accents.",
          "voice_mode=Mono osc1_wave=Saw osc2_wave=Pulse osc2_shape=0.3 osc2_fine=-7 osc2_level=0.5 cutoff=800 reso=0.45 flt_env=0.6 flt_d=0.18 flt_s=0.1 amp_d=0.25 amp_s=0.3 drift=0.6 flt_vel=0.7 drive_type=Soft drive=0.4 tone=0.1 delay=0.25 delay_time=1/8D delay_fb=0.45 reverb=0.2 arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.55 arp_scale=Minor steps=X,x,o,x,X,o,x,x,X,x,o,x,X,o,x,x volume=-5.5" },
        { "Impact Chord Stabs", "Deep Impact", "Tube-driven chord stabs with a hard transient and glue: every hit lands like a drum.",
          "osc1_wave=Saw osc1_unison=5 osc1_detune=0.3 osc2_wave=Square osc2_oct=-1 osc2_level=0.35 cutoff=2800 reso=0.2 flt_env=0.4 flt_d=0.15 flt_s=0.1 amp_d=0.25 amp_s=0.1 amp_r=0.12 drive_type=Tube drive=0.4 low_keep=0.6 punch=0.55 glue=0.5 reverb=0.25 arp_mode=Chord arp_rate=1/8 arp_gate=0.4 steps=X,.,x,.,.,x,.,x,X,.,x,.,.,x,X,. volume=-11.9" },
        { "Rawstyle Pitch Stabs", "Deep Impact", "Rectified chord stabs with a short pitch kick: the hard, screeching chords of rawstyle.",
          "osc1_wave=Saw osc1_unison=3 osc1_detune=0.2 cutoff=2400 reso=0.55 flt_env=0.4 flt_d=0.12 flt_s=0.2 amp_d=0.22 amp_s=0.2 pitch_env=7 pitch_decay=0.05 drive_type=Rectify drive=0.55 punch=0.35 glue=0.35 reverb=0.25 arp_mode=Chord arp_rate=1/8 arp_gate=0.5 steps=X,x,.,X,x,.,X,x,X,x,.,X,x,.,X,xr2 volume=-9.7" },
        { "Deep Morph Grinder", "Deep Impact", "Folded saw 16ths over a clean sub, with drive, filter and shape climbing for 8 bars.",
          "voice_mode=Mono osc1_wave=Fold osc1_shape=0.35 osc2_wave=Saw osc2_oct=-1 osc2_level=0.45 sub_level=0.35 cutoff=900 reso=0.45 flt_env=0.45 flt_d=0.15 flt_s=0.15 amp_d=0.25 amp_s=0.3 drive_type=Tube drive=0.35 low_keep=0.8 glue=0.3 arp_mode=Up arp_rate=1/16 arp_oct=2 arp_gate=0.5 arp_scale=Minor steps=X,x,x,x,X,x,x,x,X,x,x,x,X,x,xr2,x morph_bars=8_bars morph_curve=Sweep morph_cut=0.55 morph_shape=0.4 morph_drive=0.4 volume=-2.5" },
        { "Scoop Pulse Arp", "Deep Impact", "Pulse notes that scoop up into pitch through a tube: an elastic, bouncy sequence.",
          "voice_mode=Mono osc1_wave=Pulse osc1_shape=0.3 osc2_wave=Saw osc2_oct=-1 osc2_level=0.3 cutoff=1800 reso=0.3 flt_env=0.4 flt_d=0.15 flt_s=0.2 amp_d=0.2 amp_s=0.3 pitch_env=-12 pitch_decay=0.06 drive_type=Tube drive=0.4 punch=0.3 delay=0.2 delay_time=1/8D arp_mode=Up/Down arp_rate=1/16 arp_oct=2 arp_gate=0.55 steps=X,x,x,x,X,x,x+12,x,X,x,x,x,X,xp60,x,x volume=-1.9" },
        { "Industrial Ratchets", "Deep Impact", "Metallic FM through fuzz with triple and quadruple ratchets: a machine-shop sequence.",
          "voice_mode=Mono osc1_wave=FM osc1_shape=0.55 fm_ratio=3:1 osc2_wave=Square osc2_oct=-1 osc2_level=0.3 cutoff=3000 reso=0.3 flt_env=0.45 flt_d=0.1 flt_s=0.1 amp_d=0.15 amp_s=0.1 drive_type=Fuzz drive=0.5 low_keep=0.5 punch=0.6 delay=0.15 delay_time=1/16D arp_mode=Random arp_rate=1/16 arp_oct=2 arp_gate=0.45 steps=X,x,xr3,x,X,.,x,xr4,X,x,xr3,.,X,x,xr4,x volume=-5.2" },
        { "Velocity Acid Driver", "Deep Impact", "A 303-style line where the accents open the filter and slam the tube: acid that really bites.",
          "voice_mode=Legato glide=0.05 osc1_wave=Saw cutoff=380 reso=0.82 flt_env=0.75 flt_d=0.18 flt_s=0 flt_key=0.3 flt_vel=0.8 vel_sens=0.6 drive_type=Tube drive=0.55 low_keep=0.5 punch=0.3 delay=0.15 delay_time=1/16D arp_mode=As_Played arp_rate=1/16 arp_oct=1 arp_gate=0.7 steps=X,o,x+12,o,X,_,o,x-12,X,o,x+12,o,X,x_,_,o volume=-3.9" },
        };
        return p;
    }

    // 2.0 presets: generated by tools/build_presets.py into ArpPresetsV2.h, appended after the old ones
    inline const std::vector<tsyn::Preset>& presets()
    {
        static const std::vector<tsyn::Preset> all = [] { auto v = legacyPresets(); v.insert (v.end(), newPresets().begin(), newPresets().end()); return v; }();
        return all;
    }
}

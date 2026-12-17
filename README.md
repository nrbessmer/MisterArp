# Mister Arp

Arpeggiator synthesizer by **Tully EDM Vibe** — AU, VST3 and standalone app for macOS 12+ (Apple Silicon and Intel).

- 16 arp modes: Up, Down, Up/Down, Down/Up, As Played, Random, Chord, Converge, Diverge, Pinky, Thumb, and (2.0) Stairs, Hop, Weave, Roll, Cascade
- 1-4 octaves, 1/32 to 1/4 (dotted and triplet), gate up to 150%, swing, latch
- 16-step pattern: on/off, velocity, ratchet (1-4) with a shape (even, crescendo, echo, bouncing ball), chance, per-step transpose, tie, per-step gate (1/4x..4x) and per-step voicing (arp, chord, bass, top, power, octave, open); odd lengths for polymeter
- CHUNK (2.0): chunk styles (Chord Hits, Bass + Chords, Bass + Arp, Power Hits, Octave Bounce, Offbeat Skank, Open Hits), STRUM, ACCENT, HUMAN, STUTTER, OCT JUMP, EUCLID + ROTATE
- Sound shapers (2.0): PUMP (tempo-locked sidechain-style ducking), VOWEL (A-E-I-O-U formants, with scan), PRO MASTER (warmth, glue, mono bass, level-matched presets)
- Scale quantiser (11 scales, any key)
- Follows the DAW tempo and song position; free-runs with its own tempo in the standalone app
- DRAG MIDI: drag 1-8 bars of the arp straight onto a DAW track (click to save the .mid)
- Full synth engine (shared with Mister Leads)
- 316 presets in 8 families / 40 genres, with a chooser (genres, search, favourites); the first 104 are unchanged since 1.9

## Presets
Source/ArpPresets.h holds the original 104 (never reorder: songs and host program numbers use the position). The 2.0 presets are
written in tools/presets_*.py (helper: tools/mapreset.py, rules: tools/SPEC.md), checked with tools/lint_presets.py and turned into
Source/ArpPresetsV2.h by tools/build_presets.py. tools/run_levels.sh (needs the MATest build dir) bakes each new preset's volume and writes
Source/PresetLevels.h (the PRO MASTER trims) from measured renders: never edit those two by hand.

## Build
    cmake -S . -B build-release -G Xcode -DCMAKE_OSX_ARCHITECTURES="arm64;x86_64"
    cmake --build build-release --config Release

## Self-test
    cmake -S . -B build-test -DMA_TESTS=ON && cmake --build build-test --config Release --target MATest
Tests/golden_104_old_presets.csv holds the audio hashes of the 104 old presets (MAGolden); they must stay identical.
Checks every mode's note order, sample-exact timing at several block sizes, swing, ratchets, chance, ties,
scale quantising, latch, host loops, MIDI export, every preset, state save/restore and the editor.

(c)(p) 2026 Tully EDM Vibe — info@tullyedmvibe.com — www.tullyedmvibe.com

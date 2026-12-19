/*
  ==============================================================================
    Mister Arp - Arp.h
    (c)(p) 2026 Tully EDM Vibe

    Arpeggiator: 22 modes, 1-4 octaves, note values 1/32..1/4 (dotted, triplet),
    swing, gate, latch, a 16-step pattern (on/off, velocity, ratchet 1-4,
    probability, transpose, tie) and scale quantising. The same step generator
    drives live playback and the MIDI export, so the dragged MIDI matches what
    you hear (random modes and probability use a fixed seed for the export).
  ==============================================================================
*/
#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include "SynthParams.h"
#include <vector>
#include <array>
#include <algorithm>

namespace marp
{
    static constexpr int kMaxSteps = 16;

    // the first 11 are the original modes (saved songs and presets use them by name or number); new ones are appended
    enum Mode { Up = 0, Down, UpDown, DownUp, AsPlayed, Random, Chord, Converge, Diverge, PinkyUp, ThumbUp,
                Stairs, Hop, Weave, Roll, Cascade,
                Thirds, Spiral, Shuffle, Octaves, Pyramid, Trill, kNumModes };
    inline const juce::StringArray& modeNames()
    {
        static const juce::StringArray n { "Up", "Down", "Up/Down", "Down/Up", "As Played", "Random", "Chord", "Converge", "Diverge", "Pinky", "Thumb",
                                                 "Stairs", "Hop", "Weave", "Roll", "Cascade",
                                                 "Thirds", "Spiral", "Shuffle", "Octaves", "Pyramid", "Trill" };
        return n;
    }

    // arp rate choices: index into tsyn::noteValues() (1/32 .. 1/4)
    inline const std::vector<int>& rateIndices() { static const std::vector<int> r { 0, 1, 2, 3, 4, 5, 6, 7, 8 }; return r; }
    inline juce::StringArray rateNames() { juce::StringArray s; for (int i : rateIndices()) s.add (tsyn::noteValues()[(size_t) i].name); return s; }
    inline double rateBeats (int choice) { return tsyn::noteValues()[(size_t) rateIndices()[(size_t) juce::jlimit (0, (int) rateIndices().size() - 1, choice)]].beats; }

    struct Scale { const char* name; std::vector<int> steps; };
    inline const std::vector<Scale>& scales()
    {
        static const std::vector<Scale> s = {
            { "Off", {} },
            { "Major", { 0, 2, 4, 5, 7, 9, 11 } }, { "Minor", { 0, 2, 3, 5, 7, 8, 10 } },
            { "Dorian", { 0, 2, 3, 5, 7, 9, 10 } }, { "Phrygian", { 0, 1, 3, 5, 7, 8, 10 } },
            { "Lydian", { 0, 2, 4, 6, 7, 9, 11 } }, { "Mixolydian", { 0, 2, 4, 5, 7, 9, 10 } },
            { "Harmonic Minor", { 0, 2, 3, 5, 7, 8, 11 } }, { "Minor Pentatonic", { 0, 3, 5, 7, 10 } },
            { "Major Pentatonic", { 0, 2, 4, 7, 9 } }, { "Blues", { 0, 3, 5, 6, 7, 10 } } };
        return s;
    }
    inline juce::StringArray scaleNames() { juce::StringArray s; for (auto& x : scales()) s.add (x.name); return s; }
    inline juce::StringArray keyNames() { return { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" }; }

    // nearest note in the scale (ties go down)
    inline int quantise (int note, int key, int scale)
    {
        if (scale <= 0 || scale >= (int) scales().size()) return note;
        const auto& st = scales()[(size_t) scale].steps;
        for (int d = 0; d <= 6; ++d)
            for (int sgn : { -1, 1 })
            {
                const int c = note + sgn * d;
                const int pc = ((c - key) % 12 + 12) % 12;
                if (std::find (st.begin(), st.end(), pc) != st.end()) return c;
            }
        return note;
    }

    // what a step plays (CHUNK): Auto follows the CHUNK style, the rest force one voicing for that step
    enum Role { RoleAuto = 0, RoleArp, RoleChord, RoleBass, RoleTop, RolePower, RoleOctave, RoleOpen, kNumRoles };
    inline const char* roleShort (int r) { static const char* n[] = { "AUTO", "ARP", "CHORD", "BASS", "TOP", "POWER", "OCT", "OPEN" }; return n[juce::jlimit (0, 7, r)]; }
    // ratchet shapes: even, crescendo, decrescendo (echo), accelerating (bouncing ball)
    enum RollShape { RollEven = 0, RollUp, RollDown, RollAccel, kNumRolls };
    // gate multiplier per step (x the GATE knob)
    inline float gateMul (int code) { static const float m[] = { 1.0f, 0.25f, 0.5f, 0.75f, 1.5f, 2.0f, 3.0f, 4.0f }; return m[juce::jlimit (0, 7, code)]; }
    inline const char* gateName (int code) { static const char* n[] = { "1x", "1/4", "1/2", "3/4", "1.5x", "2x", "3x", "4x" }; return n[juce::jlimit (0, 7, code)]; }

    // CHUNK styles: how the pattern's steps choose their voicing when a step's ROLE is Auto
    enum Chunk { ChunkOff = 0, ChunkChords, ChunkBassChords, ChunkBassArp, ChunkPower, ChunkBounce, ChunkSkank, ChunkOpen, kNumChunk };
    inline const juce::StringArray& chunkNames()
    {
        static const juce::StringArray n { "Off", "Chord Hits", "Bass + Chords", "Bass + Arp", "Power Hits", "Octave Bounce", "Offbeat Skank", "Open Hits" };
        return n;
    }

    // 2.1: how a chord hit is voiced, how the octaves are arranged, and how often the direction flips
    enum Voicing { VoiceClose = 0, VoiceDrop2, VoiceSpread, VoiceShell, VoiceRolling, kNumVoicings };
    inline const juce::StringArray& voicingNames() { static const juce::StringArray n { "Close", "Drop 2", "Spread", "Shell", "Rolling" }; return n; }
    enum OctMode { OctStack = 0, OctPerNote, OctRotate, OctPedal, kNumOctModes };
    inline const juce::StringArray& octModeNames() { static const juce::StringArray n { "Stack", "Per Note", "Rotate", "Pedal" }; return n; }
    inline const juce::StringArray& flipNames() { static const juce::StringArray n { "Off", "1 bar", "2 bars", "4 bars" }; return n; }

    struct Step
    {
        bool  on = true;
        float vel = 0.8f;      // 0..1
        int   ratchet = 1;     // 1..4
        float prob = 1.0f;     // 0..1
        int   trans = 0;       // -12..12 semitones
        bool  tie = false;     // hold the previous note through this step
        int   gate = 0;        // 0..7 gate multiplier code (0 = the GATE knob as it is)
        int   role = RoleAuto; // 0..7
        int   roll = RollEven; // 0..3 ratchet shape
    };

    struct Settings
    {
        int    mode = Up;
        double stepBeats = 0.25;
        int    octaves = 1;
        float  gate = 0.6f;       // fraction of a step (up to 1.5 = overlapping)
        float  swing = 0.0f;      // 0..1 -> every 2nd step later by up to half a step
        int    numSteps = 16;
        int    key = 0, scale = 0;
        float  velFromKeys = 0.0f;  // 0 = step velocity only, 1 = played velocity scales it
        // 2.0 additions - all neutral at their defaults, so older presets and songs play exactly as before
        int    chunk = ChunkOff;
        float  strum = 0.0f;      // 0..1 spreads a chord over up to half a step, low to high
        float  accent = 0.0f;     // 0..1 widens the gap between loud and soft steps
        float  human = 0.0f;      // 0..1 laid-back timing and velocity wobble
        float  stutter = 0.0f;    // 0..1 chance that a step turns into a 2-4 note stutter
        float  jump = 0.0f;       // 0..1 chance that a note jumps an octave
        int    euclid = 0;        // 0 = off, 1..16 hits spread evenly over the steps
        int    rotate = 0;        // 0..15 turns the euclid pattern
        // 2.1 additions - neutral at their defaults
        int    voicing = VoiceClose;  // how a chord hit is spread
        int    octMode = OctStack;    // how the octaves are arranged
        float  mutate = 0.0f;         // 0..1 the note order slowly rearranges itself while it plays
        int    flip = 0;              // 0 off, 1..3 the direction reverses every 1 / 2 / 4 bars
        std::array<Step, kMaxSteps> steps {};
    };

    struct HeldNote { int note; float vel; int order; };
    struct OutNote  { double beat; double len; int note; float vel; };

    //==========================================================================
    // Deterministic step generator. Call generate(k) for k = 0,1,2,... in order.
    class Generator
    {
    public:
        void reset (uint32_t seed = 0x5eed) noexcept { noteIndex = 0; rng = juce::Random ((juce::int64) seed); }

        // builds the note order for the current held notes and settings
        void setNotes (const std::vector<HeldNote>& held, const Settings& s)
        {
            seq.clear(); chord.clear();
            if (held.empty()) return;
            std::vector<HeldNote> sorted = held;
            std::sort (sorted.begin(), sorted.end(), [] (auto& a, auto& b) { return a.note < b.note; });
            std::vector<HeldNote> played = held;
            std::sort (played.begin(), played.end(), [] (auto& a, auto& b) { return a.order < b.order; });
            for (auto& h : sorted) chord.push_back ({ h.note, h.vel, 0 });

            std::vector<HeldNote> asc;
            {
                const auto& base = s.mode == AsPlayed ? played : sorted;
                const int octs = juce::jlimit (1, 4, s.octaves);
                const int nb = (int) base.size();
                switch (s.octMode)
                {
                    case OctPerNote:   // every note through all its octaves before the next note
                        for (auto& h : base) for (int o = 0; o < octs; ++o) asc.push_back ({ h.note + 12 * o, h.vel, 0 });
                        break;
                    case OctRotate:    // each pass the octaves rotate between the notes: the line jumps around
                        for (int p = 0; p < octs; ++p) for (int i = 0; i < nb; ++i) asc.push_back ({ base[(size_t) i].note + 12 * ((i + p) % octs), base[(size_t) i].vel, 0 });
                        break;
                    case OctPedal:     // the lowest note between every other note
                        for (int o = 0; o < octs; ++o)
                            for (int i = 0; i < nb; ++i)
                            {
                                if (nb > 1 && o == 0 && i == 0) continue;
                                if (nb > 1) asc.push_back ({ sorted.front().note, sorted.front().vel, 0 });
                                asc.push_back ({ base[(size_t) i].note + 12 * o, base[(size_t) i].vel, 0 });
                            }
                        if (asc.empty()) asc.push_back ({ sorted.front().note, sorted.front().vel, 0 });
                        break;
                    case OctStack: default:
                        for (int o = 0; o < octs; ++o) for (auto& h : base) asc.push_back ({ h.note + 12 * o, h.vel, 0 });
                        break;
                }
            }

            const int n = (int) asc.size();
            switch (s.mode)
            {
                case Down: seq.assign (asc.rbegin(), asc.rend()); break;
                case UpDown:
                    seq = asc;
                    for (int i = n - 2; i >= 1; --i) seq.push_back (asc[(size_t) i]);
                    break;
                case DownUp:
                    seq.assign (asc.rbegin(), asc.rend());
                    for (int i = 1; i <= n - 2; ++i) seq.push_back (asc[(size_t) i]);
                    break;
                case Converge:
                    for (int lo = 0, hi = n - 1; lo <= hi; ++lo, --hi) { seq.push_back (asc[(size_t) lo]); if (hi != lo) seq.push_back (asc[(size_t) hi]); }
                    break;
                case Diverge:
                {
                    std::vector<HeldNote> c;
                    for (int lo = 0, hi = n - 1; lo <= hi; ++lo, --hi) { c.push_back (asc[(size_t) lo]); if (hi != lo) c.push_back (asc[(size_t) hi]); }
                    seq.assign (c.rbegin(), c.rend());
                    break;
                }
                case PinkyUp:
                    if (n == 1) seq = asc;
                    else for (int i = 0; i < n - 1; ++i) { seq.push_back (asc[(size_t) i]); seq.push_back (asc.back()); }
                    break;
                case ThumbUp:
                    if (n == 1) seq = asc;
                    else for (int i = 1; i < n; ++i) { seq.push_back (asc.front()); seq.push_back (asc[(size_t) i]); }
                    break;
                case Stairs:      // two steps forward, one back: 1 2 1  2 3 2  3 4 3 ...
                    if (n < 2) seq = asc;
                    else for (int i = 0; i < n - 1; ++i) { seq.push_back (asc[(size_t) i]); seq.push_back (asc[(size_t) i + 1]); seq.push_back (asc[(size_t) i]); }
                    break;
                case Hop:         // every other note up, then the ones in between
                    for (int i = 0; i < n; i += 2) seq.push_back (asc[(size_t) i]);
                    for (int i = 1; i < n; i += 2) seq.push_back (asc[(size_t) i]);
                    break;
                case Weave:       // the lower half and the upper half taken in turns
                {
                    const int h = n / 2;
                    for (int i = 0; i < n; ++i) { if (i < h) seq.push_back (asc[(size_t) i]); if (h + i < n) seq.push_back (asc[(size_t) (h + i)]); }
                    break;
                }
                case Roll:        // overlapping runs of three, climbing: 1 2 3  2 3 4  3 4 5 ...
                    if (n < 3) seq = asc;
                    else for (int i = 0; i + 2 < n; ++i) for (int j = 0; j < 3; ++j) seq.push_back (asc[(size_t) (i + j)]);
                    break;
                case Cascade:     // runs of three that fall, each one starting a step higher: 3 2 1  4 3 2  5 4 3 ...
                    if (n < 3) seq.assign (asc.rbegin(), asc.rend());
                    else for (int i = 0; i + 2 < n; ++i) for (int j = 2; j >= 0; --j) seq.push_back (asc[(size_t) (i + j)]);
                    break;
                case Thirds:      // every note, then the one two above it (wrapping): 1 3  2 4  3 1 ...
                    if (n < 3) seq = asc;
                    else for (int i = 0; i < n; ++i) { seq.push_back (asc[(size_t) i]); seq.push_back (asc[(size_t) ((i + 2) % n)]); }
                    break;
                case Spiral:      // from the middle outward, up and down in turns
                {
                    const int mid = (n - 1) / 2;
                    seq.push_back (asc[(size_t) mid]);
                    for (int d = 1; d < n; ++d) { if (mid + d < n) seq.push_back (asc[(size_t) (mid + d)]); if (mid - d >= 0) seq.push_back (asc[(size_t) (mid - d)]); }
                    break;
                }
                case Shuffle:     // a fixed scramble: the same odd order every bar (unlike Random)
                {
                    seq = asc;
                    juce::Random r ((juce::int64) (0x51ff + n * 7919));
                    for (int i = n - 1; i > 0; --i) std::swap (seq[(size_t) i], seq[(size_t) r.nextInt (i + 1)]);
                    break;
                }
                case Octaves:     // every note followed by the same note an octave up
                    for (int i = 0; i < n; ++i) { seq.push_back (asc[(size_t) i]); auto u = asc[(size_t) i]; u.note += 12; seq.push_back (u); }
                    break;
                case Pyramid:     // 1  1 2  1 2 3  1 2 3 4 ...: the run grows
                    for (int len = 1; len <= n; ++len) for (int j = 0; j < len; ++j) seq.push_back (asc[(size_t) j]);
                    break;
                case Trill:       // two neighbours alternating, climbing: 1 2 1 2  2 3 2 3 ...
                    if (n < 2) seq = asc;
                    else for (int i = 0; i < n - 1; ++i) for (int j = 0; j < 2; ++j) { seq.push_back (asc[(size_t) i]); seq.push_back (asc[(size_t) i + 1]); }
                    break;
                case Up: case AsPlayed: case Random: case Chord: default: seq = asc; break;
            }
            if (noteIndex >= (int) seq.size()) noteIndex = 0;
        }

        bool hasNotes() const noexcept { return ! seq.empty(); }

        // step k on the grid -> zero or more notes (appended to out). Returns the pattern step index.
        // Everything added in 2.0 is neutral at its default: the random numbers are drawn in the old order and
        // amount, so presets and songs from before play note for note as they did.
        int generate (juce::int64 k, const Settings& s, std::vector<OutNote>& out)
        {
            const int ns = juce::jlimit (1, kMaxSteps, s.numSteps);
            const int si = (int) (k % ns);
            const auto& st = s.steps[(size_t) si];
            if (seq.empty() || ! st.on || st.tie) return si;
            if (s.euclid > 0 && ! euclidHit (si, ns, s.euclid, s.rotate)) return si;
            if (st.prob < 0.999f && rng.nextFloat() >= st.prob) return si;

            // ties on the following steps extend this note
            int ties = 0;
            for (int j = 1; j < ns; ++j)
            {
                const auto& nx = s.steps[(size_t) ((si + j) % ns)];
                if (nx.on && nx.tie) ++ties; else break;
            }
            const double sb = s.stepBeats;
            double start = stepStart (k, s);
            if (s.human > 0.0f) start += (double) rng.nextFloat() * s.human * 0.15 * sb;   // only ever a little late: never before the step
            int r = juce::jlimit (1, 4, st.ratchet);
            int shape = st.roll;
            if (s.stutter > 0.0f && ties == 0 && rng.nextFloat() < s.stutter * 0.5f) { r = 2 + rng.nextInt (3); if (shape == RollEven) shape = RollDown; }
            // spacing of the repeats inside the step
            double pos[4] = { 0, 0, 0, 0 }, span[4] = { 1, 1, 1, 1 };
            float rv[4] = { 1, 1, 1, 1 };
            {
                if (shape == RollAccel && r > 1)
                {
                    const double q = 0.7, d0 = (1.0 - q) / (1.0 - std::pow (q, (double) r));
                    double acc = 0.0;
                    for (int j = 0; j < r; ++j) { const double d = d0 * std::pow (q, (double) j); pos[j] = acc; span[j] = d; acc += d; }
                }
                else for (int j = 0; j < r; ++j) { pos[j] = (double) j / r; span[j] = 1.0 / r; }
                for (int j = 0; j < r; ++j)
                {
                    const float t = r > 1 ? (float) j / (float) (r - 1) : 0.0f;
                    rv[j] = shape == RollUp ? 0.55f + 0.45f * t : shape == RollDown ? 1.0f - 0.55f * t : shape == RollAccel ? 0.7f + 0.3f * t : (j == 0 ? 1.0f : 0.85f);
                }
            }
            const float gm = gateMul (st.gate);
            const double sub = sb / r;
            const double len = ties > 0 ? (double) ties * sb + s.gate * gm * sb : juce::jmax (0.01, s.gate * gm * sub);

            // which voicing does this step play?
            int role = st.role;
            const bool accented = st.vel >= 0.9f;
            if (role == RoleAuto)
            {
                switch (s.chunk)
                {
                    case ChunkChords:     role = RoleChord; break;
                    case ChunkBassChords: role = accented ? RoleBass : RoleChord; break;
                    case ChunkBassArp:    role = accented ? RoleBass : RoleArp; break;
                    case ChunkPower:      role = RolePower; break;
                    case ChunkBounce:     role = RoleArp; break;
                    case ChunkSkank:      role = (si % 2 == 1) ? RoleChord : RoleBass; break;
                    case ChunkOpen:       role = RoleOpen; break;
                    default:              role = s.mode == Chord ? RoleChord : RoleArp; break;
                }
            }
            const bool bounceLow = s.chunk == ChunkBounce && role == RoleArp && (si % 2 == 0);

            auto addNote = [&] (const HeldNote& h, double at, double l, float velMul, int octShift)
            {
                int note = h.note + st.trans + octShift;
                note = quantise (note, s.key, s.scale);
                while (note > 120) note -= 12;
                while (note < 12) note += 12;
                float v = juce::jlimit (0.05f, 1.0f, st.vel * velMul * (1.0f - s.velFromKeys + s.velFromKeys * h.vel));
                if (s.accent > 0.0f) v = juce::jlimit (0.05f, 1.0f, 0.75f + (v - 0.75f) * (1.0f + 2.0f * s.accent));
                if (s.human > 0.0f) v = juce::jlimit (0.05f, 1.0f, v * (1.0f + (rng.nextFloat() - 0.5f) * 0.3f * s.human));
                out.push_back ({ at, l, note, v });
            };

            // the notes this step plays
            std::vector<HeldNote>& voicing = scratchVoicing; voicing.clear();
            const bool isChordMode = s.mode == Chord;
            const bool usesArp = role == RoleArp || role == RoleOctave;
            HeldNote arpNote { 60, 0.8f, 0 };
            if (usesArp)
            {
                const int sn = (int) seq.size();
                if (s.mutate > 0.0f && s.mode != Random && sn > 1 && rng.nextFloat() < s.mutate * 0.35f)   // the order slowly rearranges itself
                    std::swap (seq[(size_t) (noteIndex % sn)], seq[(size_t) rng.nextInt (sn)]);
                int pick = noteIndex % sn;
                if (s.flip > 0 && ((juce::int64) std::floor ((double) k * s.stepBeats / (4.0 * (double) (1 << (s.flip - 1))))) % 2 == 1) pick = sn - 1 - pick;
                arpNote = s.mode == Random ? seq[(size_t) rng.nextInt ((int) seq.size())] : seq[(size_t) pick];
                if (s.jump > 0.0f && rng.nextFloat() < s.jump * 0.5f) arpNote.note += rng.nextBool() ? 12 : -12;
            }
            switch (role)
            {
                case RoleChord:
                {
                    const int oct = (int) (counter % juce::jlimit (1, 4, s.octaves));
                    for (auto h : chord) { h.note += 12 * oct; voicing.push_back (h); }
                    shapeChord (voicing, s.voicing, counter);
                    break;
                }
                case RoleBass:   { auto h = chord.front(); h.note -= 12; voicing.push_back (h); break; }
                case RoleTop:    voicing.push_back (chord.back()); break;
                case RolePower:  { const auto h = chord.front(); voicing.push_back (h); auto f = h; f.note += 7; voicing.push_back (f); auto o = h; o.note += 12; voicing.push_back (o); break; }
                case RoleOctave: { auto lo = arpNote; lo.note -= 12; voicing.push_back (lo); voicing.push_back (arpNote); break; }
                case RoleOpen:
                {
                    voicing = chord;
                    if (voicing.size() >= 3) voicing[voicing.size() - 2].note -= 12; else voicing.front().note -= 12;
                    std::sort (voicing.begin(), voicing.end(), [] (auto& a, auto& b) { return a.note < b.note; });
                    break;
                }
                case RoleArp: default: voicing.push_back (arpNote); break;
            }
            const int nv = (int) voicing.size();
            const double strumStep = (nv > 1 && s.strum > 0.0f) ? (double) s.strum * 0.5 * sb / (double) (nv - 1) : 0.0;
            for (int j = 0; j < r; ++j)
            {
                // the original chord mode softened its repeats to 0.8, the single-note modes to 0.85
                const float vm = (shape == RollEven && j > 0) ? (isChordMode && role == RoleChord ? 0.8f : 0.85f) : rv[j];
                // evenly spaced repeats keep the exact arithmetic of the original code
                const double at = shape == RollAccel ? start + pos[j] * sb : start + j * sub;
                const double l = r > 1 ? juce::jmax (0.01, shape == RollAccel ? s.gate * gm * span[j] * sb : s.gate * gm * sub) : len;
                for (int n = 0; n < nv; ++n)
                    addNote (voicing[(size_t) n], at + strumStep * n, l, vm, bounceLow ? -12 : 0);
            }
            if (usesArp) noteIndex = (noteIndex + 1) % (int) seq.size();
            ++counter;
            return si;
        }

        // 2.1 chord voicings (a chord hit only): neutral at Close
        static void shapeChord (std::vector<HeldNote>& v, int voicing, juce::int64 counter)
        {
            const int n = (int) v.size();
            if (voicing == VoiceClose || n < 2) return;
            switch (voicing)
            {
                case VoiceDrop2:   if (n >= 3) v[(size_t) (n - 2)].note -= 12; else v.front().note -= 12; break;
                case VoiceSpread:  for (int i = 1; i < n; i += 2) v[(size_t) i].note += 12; break;
                case VoiceShell:   if (n >= 4) v.erase (v.begin() + 2, v.end() - 1); break;   // lowest, second, top: root + 3rd + 7th
                case VoiceRolling: { const int inv = (int) (counter % n); for (int i = 0; i < inv; ++i) v[(size_t) i].note += 12; break; }
                default: break;
            }
            std::sort (v.begin(), v.end(), [] (auto& a, auto& b) { return a.note < b.note; });
        }

        // Euclidean spread: `hits` evenly over `n` steps, turned by `rot`
        static bool euclidHit (int step, int n, int hits, int rot) noexcept
        {
            hits = juce::jlimit (0, n, hits);
            const int i = ((step + rot) % n + n) % n;
            return (i * hits) % n < hits;
        }

        static double stepStart (juce::int64 k, const Settings& s) noexcept
        {
            const double base = (double) k * s.stepBeats;
            return (k % 2 == 1) ? base + s.swing * 0.5 * s.stepBeats : base;
        }

    private:
        std::vector<HeldNote> seq, chord, scratchVoicing;
        int noteIndex = 0;
        juce::int64 counter = 0;
        juce::Random rng { 0x5eed };
    };

    //==========================================================================
    // Real-time arp: turns held keys into timed note on/offs in a MidiBuffer.
    class Player
    {
    public:
        // the self-test sets this so random modes and chance steps repeat exactly from run to run (0 = a different seed every time)
        static uint32_t& fixedSeed() { static uint32_t s = 0; return s; }
        void prepare (double sampleRate) { sr = sampleRate; reset(); }
        void reset()
        {
            held.clear(); latched.clear(); pending.clear(); gen.reset (fixedSeed() != 0 ? fixedSeed() : (uint32_t) juce::Time::getMillisecondCounter());
            freeBeat = 0.0; lastStep = -1; nextK = -1; orderCounter = 0; anyPhysical = false; currentStep.store (-1);
        }

        // keys in, notes out (into `out`, at sample offsets). The caller passes non-note MIDI through itself.
        void process (const juce::MidiBuffer& in, juce::MidiBuffer& out, int numSamples, const Settings& s, bool latch,
                      bool hostPlaying, double hostPpq, double bpm)
        {
            const double beatsPerSample = juce::jlimit (30.0, 300.0, bpm) / 60.0 / sr;
            double beat0;
            if (hostPlaying) { beat0 = hostPpq; if (! wasHostPlaying) { flushAll (out, 0); nextK = -1; } }
            else beat0 = freeBeat;
            if (wasHostPlaying && ! hostPlaying) { flushAll (out, 0); nextK = -1; }
            if (hostPlaying && wasHostPlaying && std::abs (beat0 - expectBeat) > 1.0e-3) { flushAll (out, 0); nextK = -1; }   // loop / jump
            wasHostPlaying = hostPlaying;

            // ---- keys
            bool changed = false;
            int firstOnAt = -1;
            for (const auto m : in)
            {
                const auto msg = m.getMessage();
                if (msg.isNoteOn())
                {
                    if (firstOnAt < 0) firstOnAt = m.samplePosition;
                    if (latch && ! anyPhysical) latched.clear();   // new chord replaces the latched one
                    anyPhysical = true;
                    removeFrom (held, msg.getNoteNumber());
                    held.push_back ({ msg.getNoteNumber(), msg.getFloatVelocity(), orderCounter++ });
                    if (latch) { removeFrom (latched, msg.getNoteNumber()); latched.push_back (held.back()); }
                    changed = true;
                }
                else if (msg.isNoteOff())
                {
                    removeFrom (held, msg.getNoteNumber());
                    anyPhysical = ! held.empty();
                    changed = true;
                }
                else if (msg.isAllNotesOff() || msg.isAllSoundOff()) { held.clear(); latched.clear(); anyPhysical = false; changed = true; }
            }
            if (! latch && ! latched.empty()) { latched.clear(); changed = true; }
            const auto& active = latch ? latched : held;
            if (changed || lastLatch != latch || lastMode != s.mode || lastOct != s.octaves || lastOctMode != s.octMode)
            {
                const bool wasEmpty = ! gen.hasNotes();
                gen.setNotes (active, s);
                if (wasEmpty && gen.hasNotes() && ! hostPlaying)   // free run: step 0 lands exactly on the key press
                { beat0 = -juce::jmax (0, firstOnAt) * beatsPerSample; freeBeat = beat0; nextK = -1; }
                lastLatch = latch; lastMode = s.mode; lastOct = s.octaves; lastOctMode = s.octMode;
            }
            if (active.empty() && gen.hasNotes()) gen.setNotes (active, s);

            const double beat1 = beat0 + numSamples * beatsPerSample;
            auto toSample = [&] (double b) { return juce::jlimit (0, numSamples - 1, (int) std::floor ((b - beat0) / beatsPerSample)); };

            // ---- note-offs due in this block
            for (auto it = pending.begin(); it != pending.end();)
            {
                if (it->beat < beat1) { out.addEvent (juce::MidiMessage::noteOff (1, it->note), toSample (it->beat)); it = pending.erase (it); }
                else ++it;
            }

            // ---- steps starting in this block
            if (gen.hasNotes())
            {
                juce::int64 k = juce::jmax ((juce::int64) 0, (juce::int64) std::floor (beat0 / s.stepBeats) - 1);
                if (nextK >= 0 && nextK > k && nextK - k < 4) k = nextK;   // continue without re-firing a step
                for (; ; ++k)
                {
                    const double st = Generator::stepStart (k, s);
                    if (st >= beat1) break;
                    if (st < beat0 - 1.0e-9) continue;
                    notes.clear();
                    const int si = gen.generate (k, s, notes);
                    currentStep.store (si);
                    for (auto& nn : notes)
                    {
                        // retrigger: end a still-sounding copy of the same note first
                        for (auto it = pending.begin(); it != pending.end();)
                            if (it->note == nn.note) { out.addEvent (juce::MidiMessage::noteOff (1, nn.note), toSample (nn.beat)); it = pending.erase (it); } else ++it;
                        out.addEvent (juce::MidiMessage::noteOn (1, nn.note, nn.vel), toSample (nn.beat));
                        if (nn.beat + nn.len < beat1) out.addEvent (juce::MidiMessage::noteOff (1, nn.note), juce::jmin (numSamples - 1, toSample (nn.beat + nn.len) + 1));
                        else pending.push_back ({ nn.beat + nn.len, 0.0, nn.note, 0.0f });
                    }
                    nextK = k + 1;
                }
            }
            else currentStep.store (-1);

            freeBeat = beat1; expectBeat = beat1;
            if (pending.size() > 64) pending.erase (pending.begin(), pending.begin() + 32);
        }

        void flushAll (juce::MidiBuffer& out, int at)
        {
            for (auto& p : pending) out.addEvent (juce::MidiMessage::noteOff (1, p.note), at);
            pending.clear();
        }

        // notes the export should use: latched/held, else the last chord played
        std::vector<HeldNote> notesForExport (bool latch) const
        {
            const auto& a = latch ? latched : held;
            if (! a.empty()) return a;
            return lastChord;
        }
        void rememberChord() { const auto& a = ! latched.empty() ? latched : held; if (! a.empty()) lastChord = a; }

        std::atomic<int> currentStep { -1 };

    private:
        static void removeFrom (std::vector<HeldNote>& v, int note)
        {
            v.erase (std::remove_if (v.begin(), v.end(), [note] (auto& h) { return h.note == note; }), v.end());
        }
        double sr = 44100.0;
        Generator gen;
        std::vector<HeldNote> held, latched, lastChord;
        std::vector<OutNote> pending, notes;
        double freeBeat = 0.0, expectBeat = 0.0;
        juce::int64 lastStep = -1, nextK = -1;
        int orderCounter = 0;
        bool anyPhysical = false, wasHostPlaying = false, lastLatch = false;
        int lastMode = -1, lastOct = -1, lastOctMode = -1;
    };

    //==========================================================================
    // Offline render of `bars` bars to a Standard MIDI File (960 ppq).
    inline juce::File exportMidi (const std::vector<HeldNote>& notes, const Settings& s, int bars, double bpm, const juce::File& file)
    {
        constexpr int tpq = 960;
        Generator g; g.reset (0x5eed); g.setNotes (notes, s);
        std::vector<OutNote> out, tmp;
        const double total = bars * 4.0;
        for (juce::int64 k = 0; ; ++k)
        {
            if (Generator::stepStart (k, s) >= total) break;
            tmp.clear(); g.generate (k, s, tmp);
            for (auto& n : tmp) if (n.beat < total) { n.len = juce::jmin (n.len, total - n.beat); out.push_back (n); }
        }
        juce::MidiMessageSequence seq;
        seq.addEvent (juce::MidiMessage::textMetaEvent (3, "Mister Arp"), 0);
        // retriggers of the same pitch: shorten the earlier note so offs never land after the next on
        std::sort (out.begin(), out.end(), [] (auto& a, auto& b) { return a.beat < b.beat; });
        for (size_t i = 0; i < out.size(); ++i)
            for (size_t j = i + 1; j < out.size(); ++j)
                if (out[j].note == out[i].note) { if (out[i].beat + out[i].len > out[j].beat) out[i].len = juce::jmax (0.01, out[j].beat - out[i].beat - 0.005); break; }
        for (auto& n : out)
        {
            const double on = std::round (n.beat * tpq), off = juce::jmax (on + 1.0, std::round ((n.beat + n.len) * tpq));
            seq.addEvent (juce::MidiMessage::noteOn (1, n.note, n.vel), on);
            seq.addEvent (juce::MidiMessage::noteOff (1, n.note), off);
        }
        seq.updateMatchedPairs();
        juce::MidiMessageSequence tempo;
        tempo.addEvent (juce::MidiMessage::tempoMetaEvent ((int) (60000000.0 / juce::jlimit (30.0, 300.0, bpm))), 0);
        tempo.addEvent (juce::MidiMessage::timeSignatureMetaEvent (4, 4), 0);
        juce::MidiFile mf; mf.setTicksPerQuarterNote (tpq);
        mf.addTrack (tempo); mf.addTrack (seq);
        file.deleteFile();
        juce::FileOutputStream os (file);
        if (os.openedOk()) { mf.writeTo (os, 1); os.flush(); }
        return file;
    }
}

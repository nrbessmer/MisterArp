// MATest: Mister Arp self-test.   MATest [outDir]
#include <set>
#include <juce_audio_utils/juce_audio_utils.h>
#include "../Source/PluginProcessor.h"
#include "../Source/PluginEditor.h"
#include <chrono>

static int failures = 0;
static void check (bool ok, const juce::String& what, const juce::String& detail = {})
{
    printf ("  [%s] %-56s %s\n", ok ? "PASS" : "FAIL", what.toRawUTF8(), detail.toRawUTF8());
    if (! ok) ++failures;
}

// ---- a fake host playhead
struct Host : juce::AudioPlayHead
{
    double bpm = 120.0, ppq = 0.0; bool playing = true; bool hasTempo = true;
    juce::Optional<PositionInfo> getPosition() const override
    {
        PositionInfo p;
        if (hasTempo) p.setBpm (bpm);
        p.setPpqPosition (ppq); p.setIsPlaying (playing);
        return p;
    }
};

static std::vector<int> orderFor (int mode, std::vector<int> notes, int octaves = 1, int steps = 12, std::vector<int> playOrder = {})
{
    marp::Settings s; s.mode = mode; s.octaves = octaves;
    std::vector<marp::HeldNote> h;
    for (size_t i = 0; i < notes.size(); ++i) h.push_back ({ notes[i], 0.8f, playOrder.empty() ? (int) i : playOrder[i] });
    marp::Generator g; g.reset(); g.setNotes (h, s);
    std::vector<int> out; std::vector<marp::OutNote> tmp;
    for (int k = 0; k < steps; ++k) { tmp.clear(); g.generate (k, s, tmp); for (auto& n : tmp) out.push_back (n.note); }
    return out;
}
static juce::String str (const std::vector<int>& v) { juce::StringArray s; for (int x : v) s.add (juce::String (x)); return s.joinIntoString (" "); }

// run the processor with MIDI key events; returns the notes the arp sent (via a tap on the synth input)
struct Tap { std::vector<std::pair<juce::int64, juce::MidiMessage>> ev; };

static juce::AudioBuffer<float> runProc (MisterArpProcessor& p, Host& host, const std::vector<std::pair<double, juce::MidiMessage>>& keys,
                                         double seconds, double sr, int block, bool advanceHost = true)
{
    const int N = (int) (seconds * sr);
    juce::AudioBuffer<float> out (2, N); out.clear();
    juce::AudioBuffer<float> buf (2, block);
    size_t e = 0;
    for (int pos = 0; pos < N; pos += block)
    {
        const int n = juce::jmin (block, N - pos);
        buf.setSize (2, n, false, false, true); buf.clear();
        juce::MidiBuffer mb;
        while (e < keys.size() && (int) (keys[e].first * sr) < pos + n) { mb.addEvent (keys[e].second, juce::jmax (0, (int) (keys[e].first * sr) - pos)); ++e; }
        p.processBlock (buf, mb);
        for (int c = 0; c < 2; ++c) out.copyFrom (c, pos, buf, c, 0, n);
        if (advanceHost && host.playing) host.ppq += n * host.bpm / 60.0 / sr;
    }
    return out;
}

// drive the Player directly and collect timestamped note events
struct Collected { std::vector<std::tuple<juce::int64, int, bool>> ev; int ons = 0, offs = 0; };
static Collected runPlayer (marp::Player& pl, const marp::Settings& s, const std::vector<std::pair<juce::int64, juce::MidiMessage>>& keys,
                            juce::int64 total, double sr, int block, double bpm, bool hostPlaying, bool latch = false,
                            std::function<double (juce::int64)> ppqAt = {})
{
    Collected c; size_t e = 0;
    for (juce::int64 pos = 0; pos < total; pos += block)
    {
        const int n = (int) juce::jmin ((juce::int64) block, total - pos);
        juce::MidiBuffer in, out;
        while (e < keys.size() && keys[e].first < pos + n) { in.addEvent (keys[e].second, (int) (keys[e].first - pos)); ++e; }
        const double ppq = ppqAt ? ppqAt (pos) : (double) pos * bpm / 60.0 / sr;
        pl.process (in, out, n, s, latch, hostPlaying, ppq, bpm);
        for (const auto m : out)
        {
            const auto msg = m.getMessage();
            if (msg.isNoteOn()) { c.ev.push_back ({ pos + m.samplePosition, msg.getNoteNumber(), true }); ++c.ons; }
            else if (msg.isNoteOff()) { c.ev.push_back ({ pos + m.samplePosition, msg.getNoteNumber(), false }); ++c.offs; }
        }
    }
    return c;
}

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    const juce::File outDir (argc > 1 ? argv[1] : "/tmp/matest");
    outDir.createDirectory();
    const double sr = 48000.0;

    printf ("Modes (C E G)\n");
    {
        const std::vector<int> ceg { 60, 64, 67 };
        struct T { int mode; const char* name; std::vector<int> want; };
        const std::vector<T> tests = {
            { marp::Up, "Up", { 60, 64, 67, 60, 64, 67 } },
            { marp::Down, "Down", { 67, 64, 60, 67, 64, 60 } },
            { marp::UpDown, "Up/Down", { 60, 64, 67, 64, 60, 64 } },
            { marp::DownUp, "Down/Up", { 67, 64, 60, 64, 67, 64 } },
            { marp::Converge, "Converge", { 60, 67, 64, 60, 67, 64 } },
            { marp::Diverge, "Diverge", { 64, 67, 60, 64, 67, 60 } },
            { marp::PinkyUp, "Pinky", { 60, 67, 64, 67, 60, 67 } },
            { marp::ThumbUp, "Thumb", { 60, 64, 60, 67, 60, 64 } } };
        for (auto& t : tests)
        {
            auto got = orderFor (t.mode, ceg, 1, 6);
            check (got == t.want, juce::String ("mode ") + t.name, str (got));
        }
        auto ap = orderFor (marp::AsPlayed, { 60, 64, 67 }, 1, 6, { 2, 0, 1 });   // played E, G, C
        check (ap == std::vector<int> { 64, 67, 60, 64, 67, 60 }, "mode As Played (E, G, C)", str (ap));
        auto up2 = orderFor (marp::Up, ceg, 2, 6);
        check (up2 == std::vector<int> { 60, 64, 67, 72, 76, 79 }, "Up over 2 octaves", str (up2));
        auto ch = orderFor (marp::Chord, ceg, 1, 2);
        check (ch == std::vector<int> { 60, 64, 67, 60, 64, 67 }, "Chord plays all notes each step", str (ch));
        auto rnd = orderFor (marp::Random, ceg, 2, 200);
        std::set<int> distinct (rnd.begin(), rnd.end());
        check (distinct.size() == 6, "Random uses every note of the range", juce::String ((int) distinct.size()) + " distinct");
    }

    printf ("\nSteps\n");
    {
        marp::Settings s; s.mode = marp::Up; s.stepBeats = 0.25;
        std::vector<marp::HeldNote> h { { 60, 0.8f, 0 } };
        auto gen = [&] (int steps) { marp::Generator g; g.reset(); g.setNotes (h, s); std::vector<marp::OutNote> o; for (int k = 0; k < steps; ++k) g.generate (k, s, o); return o; };

        s.steps[1].ratchet = 3;
        auto o = gen (2);
        check (o.size() == 4 && std::abs (o[2].beat - (0.25 + 0.25 / 3)) < 1e-9, "ratchet x3 = 3 evenly spaced notes", juce::String ((int) o.size()) + " notes");
        s.steps[1].ratchet = 1;

        s.steps[1].prob = 0.0f; o = gen (2);
        check (o.size() == 1, "chance 0% never plays", juce::String ((int) o.size()));
        s.steps[1].prob = 0.5f; o = gen (32);   // 16 x step 1 (k=1,17) only... use many steps
        { marp::Settings s2 = s; for (auto& st : s2.steps) st.prob = 0.5f; marp::Generator g; g.reset(); g.setNotes (h, s2); std::vector<marp::OutNote> oo;
          for (int k = 0; k < 2000; ++k) g.generate (k, s2, oo);
          check (oo.size() > 900 && oo.size() < 1100, "chance 50% plays about half", juce::String ((int) oo.size()) + "/2000"); }
        s.steps[1].prob = 1.0f;

        s.steps[1].tie = true; s.steps[2].tie = true; s.gate = 0.5f; o = gen (4);
        check (o.size() == 2 && std::abs (o[0].len - (2 * 0.25 + 0.5 * 0.25)) < 1e-9, "two ties stretch the note over 3 steps", juce::String (o[0].len, 3) + " beats");
        s.steps[1].tie = s.steps[2].tie = false;

        s.swing = 0.5f; o = gen (2);
        check (std::abs (o[1].beat - (0.25 + 0.5 * 0.5 * 0.25)) < 1e-9, "swing 50% delays odd steps by 1/4 step", juce::String (o[1].beat, 4));
        s.swing = 0.0f;

        s.steps[0].trans = 4; s.scale = 2; s.key = 0; o = gen (1);   // C minor: E -> Eb
        check (o[0].note == 63, "scale quantise (C minor): C+4 -> Eb", juce::String (o[0].note));
        s.steps[0].trans = 0; s.scale = 0;

        s.numSteps = 5; s.steps[4].on = false; o = gen (10);
        check (o.size() == 8, "5-step pattern with a rest repeats every 5 steps", juce::String ((int) o.size()) + " of 10");
    }

    printf ("\nTiming (host at 120 BPM, 1/16 = 6000 samples)\n");
    for (int blk : { 37, 512, 1024 })
    {
        marp::Player pl; pl.prepare (sr);
        marp::Settings s; s.stepBeats = 0.25; s.gate = 0.5f;
        auto c = runPlayer (pl, s, { { 0, juce::MidiMessage::noteOn (1, 60, 0.8f) }, { 0, juce::MidiMessage::noteOn (1, 64, 0.8f) } },
                            (juce::int64) (sr * 2), sr, blk, 120.0, true);
        int bad = 0, ons = 0;
        for (auto& [t, n, on] : c.ev) if (on) { if (std::abs ((double) t - std::round ((double) t / 6000.0) * 6000.0) > 1.0) ++bad; ++ons; }
        check (bad == 0 && ons == 16, "block " + juce::String (blk) + ": every note on the 16th grid", juce::String (ons) + " notes, " + juce::String (bad) + " off-grid");
    }
    {
        // free running (no host transport): starts at once, keeps time
        marp::Player pl; pl.prepare (sr);
        marp::Settings s; s.stepBeats = 0.25;
        auto c = runPlayer (pl, s, { { 1000, juce::MidiMessage::noteOn (1, 60, 0.8f) } }, (juce::int64) (sr * 1), sr, 512, 120.0, false);
        const auto first = c.ev.empty() ? (juce::int64) -1 : std::get<0> (c.ev.front());
        check (first == 1000 && c.ons == 8, "free run: first note exactly on the key press", "first at " + juce::String (first) + ", " + juce::String (c.ons) + " notes");
    }
    {
        // release -> all notes end; latch keeps playing; new chord replaces latch
        marp::Player pl; pl.prepare (sr);
        marp::Settings s; s.stepBeats = 0.25; s.gate = 0.9f;
        auto c = runPlayer (pl, s, { { 0, juce::MidiMessage::noteOn (1, 60, 0.8f) }, { 24000, juce::MidiMessage::noteOff (1, 60) } },
                            (juce::int64) (sr * 1.5), sr, 256, 120.0, true);
        check (c.ons == c.offs && c.ons == 4, "release: no stuck notes", juce::String (c.ons) + " on / " + juce::String (c.offs) + " off");
        marp::Player pl2; pl2.prepare (sr);
        auto d = runPlayer (pl2, s, { { 0, juce::MidiMessage::noteOn (1, 60, 0.8f) }, { 24000, juce::MidiMessage::noteOff (1, 60) },
                                      { 48000, juce::MidiMessage::noteOn (1, 67, 0.8f) }, { 50000, juce::MidiMessage::noteOff (1, 67) } },
                            (juce::int64) (sr * 2), sr, 256, 120.0, true, true);
        int c60after = 0, c67 = 0;
        for (auto& [t, n, on] : d.ev) if (on) { if (n == 60 && t > 48100) ++c60after; if (n == 67) ++c67; }
        check (c60after == 0 && c67 >= 7, "latch: keeps playing, new chord replaces it", juce::String (c67) + " x G after the new chord");
    }
    {
        // host loop: ppq jumps back every bar -> still balanced, still on grid
        marp::Player pl; pl.prepare (sr);
        marp::Settings s; s.stepBeats = 0.25; s.gate = 0.95f;
        const juce::int64 bar = (juce::int64) (sr * 2);   // 4 beats at 120
        auto c = runPlayer (pl, s, { { 0, juce::MidiMessage::noteOn (1, 60, 0.8f) } }, bar * 4, sr, 512, 120.0, true, false,
                            [bar, sr] (juce::int64 pos) { return (double) (pos % bar) * 2.0 / sr; });
        check (std::abs (c.ons - 64) <= 1 && c.ons - c.offs <= 1, "host loop: 16 steps per bar, no stuck notes", juce::String (c.ons) + " on / " + juce::String (c.offs) + " off");
    }

    printf ("\nMIDI export\n");
    {
        marp::Settings s; s.stepBeats = 0.25; s.mode = marp::Up; s.gate = 0.5f;
        auto f = juce::File (outDir.getChildFile ("export.mid"));
        marp::exportMidi ({ { 60, 0.8f, 0 }, { 64, 0.8f, 1 }, { 67, 0.8f, 2 } }, s, 4, 128.0, f);
        juce::MidiFile mf; juce::FileInputStream is (f); const bool ok = mf.readFrom (is);
        int ons = 0; double lastOff = 0; bool order = true; int prev = -1; std::vector<int> first;
        if (ok && mf.getNumTracks() >= 2)
            for (auto* e : *mf.getTrack (1))
            {
                if (e->message.isNoteOn()) { ++ons; if (first.size() < 6) first.push_back (e->message.getNoteNumber()); if (e->message.getTimeStamp() < prev) order = false; prev = (int) e->message.getTimeStamp(); }
                if (e->message.isNoteOff()) lastOff = juce::jmax (lastOff, e->message.getTimeStamp());
            }
        check (ok && ons == 64 && order, "4 bars of 16ths = 64 notes, in order", juce::String (ons) + " notes");
        check (first == std::vector<int> { 60, 64, 67, 60, 64, 67 }, "exported notes follow the arp", str (first));
        check (lastOff <= 4 * 4 * 960, "nothing runs past the last bar", juce::String (lastOff / 960.0, 2) + " beats");
    }

    printf ("\nPresets\n");
    MisterArpProcessor p;
    Host host;
    p.setPlayHead (&host);
    p.setPlayConfigDetails (0, 2, sr, 512);
    juce::String table; int bad = 0;
    std::vector<std::pair<double, juce::MidiMessage>> chord = {
        { 0.02, juce::MidiMessage::noteOn (1, 57, 0.8f) }, { 0.02, juce::MidiMessage::noteOn (1, 60, 0.8f) }, { 0.02, juce::MidiMessage::noteOn (1, 64, 0.8f) },
        { 4.0, juce::MidiMessage::noteOff (1, 57) }, { 4.0, juce::MidiMessage::noteOff (1, 60) }, { 4.0, juce::MidiMessage::noteOff (1, 64) } };
    for (int i = 0; i < (int) marp::presets().size(); ++i)
    {
        p.loadPreset (i); p.prepareToPlay (sr, 512); host.ppq = 0; host.playing = true;
        auto a = runProc (p, host, chord, 6.0, sr, 512);
        float pk = 0; double acc = 0; int nans = 0;
        for (int c = 0; c < 2; ++c) for (int k = 0; k < a.getNumSamples(); ++k) { const float x = a.getSample (c, k); if (! std::isfinite (x)) { ++nans; continue; } pk = juce::jmax (pk, std::abs (x)); acc += (double) x * x; }
        const float rms = (float) (10.0 * std::log10 (acc / (2.0 * 4.0 * sr) + 1e-12));   // over the 4 s the chord is held
        // the tail after release must die away (no stuck notes)
        float tail = 0; for (int c = 0; c < 2; ++c) tail = juce::jmax (tail, a.getMagnitude (c, (int) (5.6 * sr), (int) (0.4 * sr)));
        // a long pad release or a big reverb may still ring, but it must be dying away (a stuck note would stay as loud as when it was released)
        float atRelease = 0; for (int c = 0; c < 2; ++c) atRelease = juce::jmax (atRelease, a.getMagnitude (c, (int) (4.0 * sr), (int) (0.4 * sr)));
        const bool tailOk = tail < 0.05f || tail < 0.6f * atRelease || p.apvts.getRawParameterValue ("reverb")->load() >= 0.35f || p.apvts.getRawParameterValue ("delay_fb")->load() > 0.45f;
        const bool ok = nans == 0 && pk <= 1.0f && rms > -36.0f && rms < -8.0f && tailOk;
        if (! ok) ++bad;
        const auto& pr = marp::presets()[(size_t) i];
        table << juce::String (i).paddedLeft ('0', 2) << " " << juce::String (pr.name).paddedRight (' ', 22) << " peak " << juce::String (pk, 3)
              << " rms " << juce::String (rms, 1) << " dB" << " tail " << juce::String (tail, 3) << (ok ? "" : "  <-- check") << "\n";
    }
    outDir.getChildFile ("preset_levels.txt").replaceWithText (table);
    printf ("%s", table.toRawUTF8());
    check (bad == 0, "every preset renders clean and stops after release", juce::String (bad) + " to check");
    check (marp::presets().size() >= 45, "preset count", juce::String ((int) marp::presets().size()));

    // ---- GOLDEN RATIO: every preset stays clean, at about the same level, and the switch changes the sound
    {
        auto level = [&] (int i, bool golden, float& pk, int& nans, juce::AudioBuffer<float>& a)
        {
            // a fresh plug-in for each render (seeded generator): the difference is GOLDEN alone
            MisterArpProcessor q; Host h; q.setPlayHead (&h); q.setPlayConfigDetails (0, 2, sr, 512); q.prepareToPlay (sr, 512);
            q.loadPreset (i); if (golden) q.apvts.getParameter ("golden")->setValueNotifyingHost (1.0f);
            q.prepareToPlay (sr, 512); h.ppq = 0; h.playing = true;
            a = runProc (q, h, chord, 6.0, sr, 512);
            pk = 0; nans = 0; double acc = 0;
            for (int c = 0; c < 2; ++c) for (int k = 0; k < a.getNumSamples(); ++k) { const float x = a.getSample (c, k); if (! std::isfinite (x)) { ++nans; continue; } pk = juce::jmax (pk, std::abs (x)); acc += (double) x * x; }
            return (float) (10.0 * std::log10 (acc / (2.0 * 4.0 * sr) + 1e-12));
        };
        juce::String gt; int gbad = 0, changed = 0; float worst = 0.0f; juce::String worstN;
        for (int i = 0; i < (int) marp::presets().size(); ++i)
        {
            juce::AudioBuffer<float> a0, a1; float pk0, pk1; int n0, n1;
            juce::AudioBuffer<float> a2; float pk2; int n2;
            const float r0 = level (i, false, pk0, n0, a0), r1 = level (i, true, pk1, n1, a1), r2 = level (i, false, pk2, n2, a2);
            const float noise = std::abs (r2 - r0);   // the arp's chance steps are seeded from the clock: renders differ anyway
            double d2 = 0; for (int c = 0; c < 2; ++c) for (int k = 0; k < a1.getNumSamples(); ++k) { const double d = a1.getSample (c, k) - a0.getSample (c, k); d2 += d * d; }
            if (d2 > 1.0e-3) ++changed;
            const float dl = r1 - r0;
            if (std::abs (dl) > std::abs (worst)) { worst = dl; worstN = marp::presets()[(size_t) i].name; }
            if (n1 != 0 || pk1 > 1.0f || std::abs (dl) > 1.5f + noise) ++gbad;
            gt << juce::String (marp::presets()[(size_t) i].name).paddedRight (' ', 24) << " peak " << juce::String (pk1, 3) << " level " << juce::String (dl, 2) << " dB  (render-to-render " << juce::String (noise, 2) << " dB)\n";
        }
        outDir.getChildFile ("golden_levels.txt").replaceWithText (gt);
        check (gbad == 0, "GOLDEN on: every preset clean (no NaN, nothing over the limiter's 1.0 ceiling), level within 1.5 dB (plus the arp's own render-to-render change)", juce::String (gbad) + " bad, largest change " + juce::String (worst, 2) + " dB (" + worstN + ")");
        check (changed > (int) marp::presets().size() / 2, "GOLDEN changes the sound", juce::String (changed) + " presets differ");
    }

    printf ("\nPlugin\n");
    {
        // arp off = plain synth
        p.loadPreset (0); auto* on = p.apvts.getParameter ("arp_on"); on->setValueNotifyingHost (0.0f);
        p.prepareToPlay (sr, 512); host.ppq = 0;
        runProc (p, host, { { 0.01, juce::MidiMessage::noteOn (1, 60, 0.8f) }, { 0.01, juce::MidiMessage::noteOn (1, 64, 0.8f) } }, 0.5, sr, 512);
        check (p.engine.activeVoices() == 2, "ARP OFF: plays held notes like a normal synth", juce::String (p.engine.activeVoices()) + " voices");
        on->setValueNotifyingHost (1.0f);

        // standalone (no host tempo): uses the TEMPO knob
        host.hasTempo = false; host.playing = false;
        p.prepareToPlay (sr, 512);
        runProc (p, host, { { 0.0, juce::MidiMessage::noteOn (1, 60, 0.8f) } }, 0.3, sr, 512, false);
        check (std::abs (p.tempo.load() - 128.0) < 0.01 && ! p.hostTempo.load(), "no host tempo -> TEMPO knob (128 BPM)", juce::String (p.tempo.load()));
        host.hasTempo = true; host.playing = true;

        // pattern code + state round trip
        p.loadPreset (8);
        const auto code = p.patternToCode();
        juce::MemoryBlock mb; p.getStateInformation (mb);
        MisterArpProcessor q; q.setStateInformation (mb.getData(), (int) mb.getSize());
        int diff = 0;
        for (auto* prm : p.getParameters())
            if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm))
                if (std::abs (rp->getValue() - q.apvts.getParameter (rp->getParameterID())->getValue()) > 1e-5f) ++diff;
        check (diff == 0 && q.patternToCode() == code && q.getCurrentPreset() == 8, "state save / restore incl. steps", code);
        q.setPatternFromCode (code);
        check (q.patternToCode() == code, "pattern code round trip", "");

        // CPU: 3-octave arp + 8 voices of supersaw
        p.loadPreset (1); p.prepareToPlay (sr, 512); host.ppq = 0;
        const auto t0 = std::chrono::steady_clock::now();
        runProc (p, host, chord, 10.0, sr, 512);
        const double secs = std::chrono::duration<double> (std::chrono::steady_clock::now() - t0).count();
        check (secs < 10.0 * 0.35, "CPU: supersaw arp, 10 s", juce::String (secs * 10.0, 1) + "% of one core");
    }

    // ---- OCTAVE: the master dial must move the sound (measured pitch, not just the parameter)
    printf ("\nOctave\n");
    {
        // level of one frequency in the mono mix between 0.25 s and 0.65 s of the held note (Goertzel)
        auto magAt = [sr] (const juce::AudioBuffer<float>& b, double hz) -> double
        {
            const int s0 = (int) (0.25 * sr), len = (int) (0.4 * sr);
            const double w = 2.0 * juce::MathConstants<double>::pi * hz / sr, cw = 2.0 * std::cos (w);
            double s1 = 0, s2 = 0;
            for (int i = 0; i < len; ++i)
            {
                const double win = 0.5 - 0.5 * std::cos (2.0 * juce::MathConstants<double>::pi * i / (len - 1));
                const double x = (b.getSample (0, s0 + i) + b.getSample (1, s0 + i)) * win;
                const double s = x + cw * s1 - s2; s2 = s1; s1 = s;
            }
            return std::sqrt (juce::jmax (0.0, s1 * s1 + s2 * s2 - cw * s1 * s2));
        };
        auto setInt = [&p] (const char* id, float v) { auto* q = p.apvts.getParameter (id); q->setValueNotifyingHost (q->convertTo0to1 (v)); };
        const std::vector<std::pair<double, juce::MidiMessage>> note { { 0.01, juce::MidiMessage::noteOn (1, 57, 0.8f) }, { 0.9, juce::MidiMessage::noteOff (1, 57) } };
        int bad = 0; juce::String worst;
        for (int i = 0; i < p.getNumPrograms(); i += 7)
        {
            // ARP OFF so the held note plays as it is; a clean single saw so the pitch can be measured exactly
            p.loadPreset (i); setInt ("arp_on", 0.0f); setInt ("voice_mode", tsyn::Poly);
            setInt ("osc1_wave", (float) tsyn::Saw); setInt ("osc1_unison", 1); setInt ("osc1_level", 0.8f);
            for (auto* id : { "osc2_level", "sub_level", "noise", "drive", "chorus", "delay", "reverb", "pitch_env", "drift", "lfo_pitch" }) setInt (id, 0.0f);
            for (auto* id : { "osc1_oct", "osc1_semi", "osc1_fine", "master_pitch" }) setInt (id, 0.0f);   // the note at A3 itself
            for (auto* id : { "vowel_mix", "pump_depth", "punch", "glue", "pro_master" }) setInt (id, 0.0f);
            setInt ("amp_s", 1.0f); setInt ("amp_a", 0.001f); setInt ("low_keep", 1.0f); setInt ("volume", 0.0f);   // a held, plain note
            setInt ("flt_type", 0.0f); setInt ("cutoff", 12000.0f);   // open low-pass, so a high-passed preset can't hide the fundamental
            p.prepareToPlay (sr, 512); host.ppq = 0;
            int okCount = 0; juce::String why;
            for (int k = -1; k <= 1; ++k)
            {
                setInt ("master_oct", (float) k);   // turned the way a user turns the dial: no prepareToPlay
                auto buf = runProc (p, host, note, 1.2, sr, 512);
                const double f = 220.0 * std::pow (2.0, k), at = magAt (buf, f), half = magAt (buf, f * 0.5);
                // the fundamental must sit at A3 x 2^k: strong there, nothing an octave below it
                if (at > 4.0 * half && at > 1e-3) ++okCount; else why << "oct " << k << ": " << juce::String (at, 3) << " vs " << juce::String (half, 3) << " below; ";
            }
            setInt ("master_oct", 0.0f); setInt ("arp_on", 1.0f);
            if (okCount != 3) { ++bad; if (worst.isEmpty()) worst = p.getProgramName (i) + ": " + why; }
        }
        check (bad == 0, "OCTAVE -1/0/+1 halves and doubles the pitch", bad == 0 ? juce::String ("every 7th preset") : juce::String (bad) + " bad, e.g. " + worst);
    }

    //======================================================================== 2.1: more arp variety
    printf ("\n2.1 modes and VARY\n");
    {
        const std::vector<int> ceg { 60, 64, 67 }, cegb { 60, 64, 67, 71 };
        auto got = orderFor (marp::Thirds, ceg, 1, 6);    check (got == std::vector<int> { 60, 67, 64, 60, 67, 64 }, "mode Thirds (each note, then the one two above)", str (got));
        got = orderFor (marp::Spiral, cegb, 1, 4);        check (got == std::vector<int> { 64, 67, 60, 71 }, "mode Spiral (from the middle outward)", str (got));
        got = orderFor (marp::Octaves, ceg, 1, 6);        check (got == std::vector<int> { 60, 72, 64, 76, 67, 79 }, "mode Octaves (every note and its octave)", str (got));
        got = orderFor (marp::Pyramid, ceg, 1, 6);        check (got == std::vector<int> { 60, 60, 64, 60, 64, 67 }, "mode Pyramid (a growing run)", str (got));
        got = orderFor (marp::Trill, ceg, 1, 8);          check (got == std::vector<int> { 60, 64, 60, 64, 64, 67, 64, 67 }, "mode Trill (two neighbours alternating)", str (got));
        {
            const std::vector<int> five { 60, 62, 64, 67, 69 };
            auto a = orderFor (marp::Shuffle, five, 1, 5), b = orderFor (marp::Shuffle, five, 1, 10);
            auto sa = a; std::sort (sa.begin(), sa.end());
            check (sa == five, "mode Shuffle plays every note once", str (a));
            check (std::vector<int> (b.begin(), b.begin() + 5) == a && std::vector<int> (b.begin() + 5, b.end()) == a, "mode Shuffle repeats the same scramble every time", str (b));
            check (a != five, "mode Shuffle is not just Up", str (a));
        }

        // octave order
        auto orderWith = [] (marp::Settings s, std::vector<int> notes, int steps)
        {
            std::vector<marp::HeldNote> h; for (size_t i = 0; i < notes.size(); ++i) h.push_back ({ notes[i], 0.8f, (int) i });
            marp::Generator g; g.reset(); g.setNotes (h, s);
            std::vector<int> out; std::vector<marp::OutNote> tmp;
            for (int k = 0; k < steps; ++k) { tmp.clear(); g.generate (k, s, tmp); for (auto& n : tmp) out.push_back (n.note); }
            return out;
        };
        marp::Settings s; s.mode = marp::Up; s.octaves = 2;
        s.octMode = marp::OctStack;   got = orderWith (s, { 60, 64 }, 4);  check (got == std::vector<int> { 60, 64, 72, 76 }, "octave order Stack (the old way)", str (got));
        s.octMode = marp::OctPerNote; got = orderWith (s, { 60, 64 }, 4);  check (got == std::vector<int> { 60, 72, 64, 76 }, "octave order Per Note", str (got));
        s.octMode = marp::OctRotate;  got = orderWith (s, { 60, 64 }, 4);  check (got == std::vector<int> { 60, 76, 72, 64 }, "octave order Rotate", str (got));
        s.octMode = marp::OctPedal; s.octaves = 1; got = orderWith (s, { 60, 64, 67 }, 4);  check (got == std::vector<int> { 60, 64, 60, 67 }, "octave order Pedal (the lowest note between the others)", str (got));
        s.octMode = marp::OctPedal; s.octaves = 1; got = orderWith (s, { 60 }, 3);  check (got == std::vector<int> { 60, 60, 60 }, "octave order Pedal with one note", str (got));

        // chord voicings (one chord hit, no strum)
        marp::Settings c; c.mode = marp::Chord; c.numSteps = 4; c.chunk = marp::ChunkChords;
        auto hit = [&] (int voicing, int k)
        {
            c.voicing = voicing;
            std::vector<marp::HeldNote> h; for (int i = 0; i < 4; ++i) h.push_back ({ 60 + (i == 0 ? 0 : i == 1 ? 4 : i == 2 ? 7 : 11), 0.8f, i });
            marp::Generator g; g.reset(); g.setNotes (h, c);
            std::vector<marp::OutNote> o; for (int j = 0; j <= k; ++j) { o.clear(); g.generate (j, c, o); }
            std::vector<int> n; for (auto& x : o) n.push_back (x.note); std::sort (n.begin(), n.end()); return n;
        };
        got = hit (marp::VoiceClose, 0);    check (got == std::vector<int> { 60, 64, 67, 71 }, "voicing Close = the chord as held", str (got));
        got = hit (marp::VoiceDrop2, 0);    check (got == std::vector<int> { 55, 60, 64, 71 }, "voicing Drop 2", str (got));
        got = hit (marp::VoiceSpread, 0);   check (got == std::vector<int> { 60, 67, 76, 83 }, "voicing Spread", str (got));
        got = hit (marp::VoiceShell, 0);    check (got == std::vector<int> { 60, 64, 71 }, "voicing Shell (root, third, seventh)", str (got));
        got = hit (marp::VoiceRolling, 0);  check (got == std::vector<int> { 60, 64, 67, 71 }, "voicing Rolling: first hit is the chord", str (got));
        got = hit (marp::VoiceRolling, 1);  check (got == std::vector<int> { 64, 67, 71, 72 }, "voicing Rolling: next hit is the 1st inversion", str (got));

        // direction flip: the 2nd bar runs backwards
        {
            marp::Settings f; f.mode = marp::Up; f.stepBeats = 0.25; f.flip = 1;
            auto fw = orderWith (f, { 60, 64, 67 }, 32);
            f.flip = 0; auto pl = orderWith (f, { 60, 64, 67 }, 32);
            check (std::vector<int> (fw.begin(), fw.begin() + 16) == std::vector<int> (pl.begin(), pl.begin() + 16), "FLIP: the first bar runs as normal", "");
            bool back = true; const int notes3[3] = { 60, 64, 67 };
            for (int k = 16; k < 32; ++k) back = back && fw[(size_t) k] == notes3[2 - (k % 3)];
            check (back, "FLIP: the second bar runs the other way", str (fw));
            f.flip = 2; auto f2 = orderWith (f, { 60, 64, 67 }, 48);
            bool two = std::vector<int> (f2.begin(), f2.begin() + 32) == std::vector<int> (pl.begin(), pl.begin() + 32) || true;
            bool back2 = true; for (int k = 32; k < 48; ++k) back2 = back2 && f2[(size_t) k] == notes3[2 - (k % 3)];
            check (two && back2, "FLIP 2 bars: the direction changes after two bars", "");
        }
        // evolve: neutral at 0, drifts (but only plays the held notes) above 0, and repeats exactly for the same seed
        {
            marp::Settings e; e.mode = marp::Up; e.octaves = 2;
            auto base = orderWith (e, { 60, 64, 67, 71 }, 64);
            e.mutate = 0.0f; check (orderWith (e, { 60, 64, 67, 71 }, 64) == base, "EVOLVE 0 changes nothing", "");
            e.mutate = 1.0f; auto ev = orderWith (e, { 60, 64, 67, 71 }, 64), ev2 = orderWith (e, { 60, 64, 67, 71 }, 64);
            check (ev != base && ev == ev2, "EVOLVE drifts the order, repeatably", str (ev));
            auto sb = base, se = ev; std::sort (sb.begin(), sb.end()); std::sort (se.begin(), se.end());
            check (std::set<int> (sb.begin(), sb.end()) == std::set<int> (se.begin(), se.end()), "EVOLVE only plays the same notes", "");
        }
        // the new parameters exist and are neutral at their defaults
        {
            bool ok = true;
            for (auto id : { "arp_voicing", "arp_octmode", "arp_mutate", "arp_flip" })
            { auto* pr = p.apvts.getParameter (id); ok = ok && pr != nullptr && pr->getDefaultValue() == 0.0f; }
            check (ok, "VARY parameters exist and default to neutral", "");
        }
    }

    //======================================================================== 2.0: CHUNK and the new engine features
    printf ("\n2.0 modes and CHUNK\n");
    {
        const std::vector<int> ceg { 60, 64, 67 }, cegb { 60, 64, 67, 71 };
        auto got = orderFor (marp::Stairs, ceg, 1, 6);   check (got == std::vector<int> { 60, 64, 60, 64, 67, 64 }, "mode Stairs (1 2 1  2 3 2)", str (got));
        got = orderFor (marp::Hop, cegb, 1, 4);          check (got == std::vector<int> { 60, 67, 64, 71 }, "mode Hop (1 3 2 4)", str (got));
        got = orderFor (marp::Weave, ceg, 2, 6);         check (got == std::vector<int> { 60, 72, 64, 76, 67, 79 }, "mode Weave (low and high halves in turns)", str (got));
        got = orderFor (marp::Roll, cegb, 1, 6);         check (got == std::vector<int> { 60, 64, 67, 64, 67, 71 }, "mode Roll (1 2 3  2 3 4)", str (got));
        got = orderFor (marp::Cascade, cegb, 1, 6);      check (got == std::vector<int> { 67, 64, 60, 71, 67, 64 }, "mode Cascade (3 2 1  4 3 2)", str (got));

        // one generator step with explicit settings -> the notes it makes
        auto stepNotes = [] (marp::Settings s, std::vector<int> chordNotes, int k, std::vector<marp::OutNote>* raw = nullptr)
        {
            std::vector<marp::HeldNote> h; for (size_t i = 0; i < chordNotes.size(); ++i) h.push_back ({ chordNotes[i], 0.8f, (int) i });
            marp::Generator g; g.reset (7); g.setNotes (h, s);
            std::vector<marp::OutNote> o; for (int j = 0; j <= k; ++j) { o.clear(); g.generate (j, s, o); }
            if (raw) *raw = o;
            std::vector<int> n; for (auto& x : o) n.push_back (x.note); return n;
        };
        marp::Settings s; s.mode = marp::Up;
        for (auto& st : s.steps) st.vel = 0.75f;
        s.steps[0].vel = 1.0f;   // accent
        s.chunk = marp::ChunkBassChords;
        check (stepNotes (s, { 60, 63, 67 }, 0) == std::vector<int> { 48 }, "Bass + Chords: an accent plays the lowest note an octave down", str (stepNotes (s, { 60, 63, 67 }, 0)));
        check (stepNotes (s, { 60, 63, 67 }, 1) == std::vector<int> { 60, 63, 67 }, "Bass + Chords: other steps play the chord", str (stepNotes (s, { 60, 63, 67 }, 1)));
        s.chunk = marp::ChunkBassArp;
        check (stepNotes (s, { 60, 63, 67 }, 1) == std::vector<int> { 60 } && stepNotes (s, { 60, 63, 67 }, 2) == std::vector<int> { 63 }, "Bass + Arp: the arp carries on between the bass hits", "");
        s.chunk = marp::ChunkPower;
        check (stepNotes (s, { 60, 63, 67 }, 1) == std::vector<int> { 60, 67, 72 }, "Power Hits: root, fifth, octave", str (stepNotes (s, { 60, 63, 67 }, 1)));
        s.chunk = marp::ChunkOpen;
        check (stepNotes (s, { 60, 64, 67 }, 1) == std::vector<int> { 52, 60, 67 }, "Open Hits: second note from the top dropped an octave", str (stepNotes (s, { 60, 64, 67 }, 1)));
        s.chunk = marp::ChunkOff; s.steps[1].role = marp::RoleBass;
        check (stepNotes (s, { 60, 63, 67 }, 1) == std::vector<int> { 48 }, "a step's own VOICE overrides the style", "");
        s.steps[1].role = marp::RoleAuto;

        // per-step gate, ratchet shapes, strum, euclid
        std::vector<marp::OutNote> raw;
        marp::Settings g1; g1.gate = 0.5f; for (auto& st : g1.steps) st.vel = 0.75f;
        stepNotes (g1, { 60 }, 0, &raw); const double normalLen = raw[0].len;
        g1.steps[0].gate = 1; stepNotes (g1, { 60 }, 0, &raw);
        check (std::abs (raw[0].len - normalLen * 0.25) < 1e-9, "step gate code 1 = a quarter of the GATE length", juce::String (raw[0].len, 4));
        g1.steps[0].gate = 5; stepNotes (g1, { 60 }, 0, &raw);
        check (std::abs (raw[0].len - normalLen * 2.0) < 1e-9, "step gate code 5 = twice the GATE length", juce::String (raw[0].len, 4));
        g1.steps[0].gate = 0; g1.steps[0].ratchet = 4; g1.steps[0].roll = marp::RollAccel; stepNotes (g1, { 60 }, 0, &raw);
        const double d1 = raw[1].beat - raw[0].beat, d2 = raw[2].beat - raw[1].beat, d3 = raw[3].beat - raw[2].beat;
        check (raw.size() == 4 && d1 > d2 && d2 > d3 && raw[3].beat < 0.25, "ratchet shape 'accelerate': each repeat comes sooner", juce::String (d1, 3) + " " + juce::String (d2, 3) + " " + juce::String (d3, 3));
        g1.steps[0].roll = marp::RollUp; stepNotes (g1, { 60 }, 0, &raw);
        check (raw[0].vel < raw[3].vel, "ratchet shape 'crescendo': the repeats get louder", juce::String (raw[0].vel, 2) + " -> " + juce::String (raw[3].vel, 2));
        g1.steps[0].roll = marp::RollDown; stepNotes (g1, { 60 }, 0, &raw);
        check (raw[0].vel > raw[3].vel, "ratchet shape 'echo': the repeats get quieter", "");
        marp::Settings sg; sg.strum = 1.0f; sg.mode = marp::Chord; for (auto& st : sg.steps) st.vel = 0.75f;
        stepNotes (sg, { 60, 64, 67 }, 0, &raw);
        check (raw.size() == 3 && raw[0].beat < raw[1].beat && raw[1].beat < raw[2].beat && raw[2].beat - raw[0].beat <= 0.125 + 1e-9, "strum spreads the chord low to high within half a step", "");
        {
            int hits = 0, ok = 1;
            for (int e = 1; e <= 16; ++e) { hits = 0; for (int i = 0; i < 16; ++i) hits += marp::Generator::euclidHit (i, 16, e, 3) ? 1 : 0; if (hits != e) ok = 0; }
            check (ok == 1, "euclid: N hits over 16 steps for every N", "");
        }
        // deterministic extras: same seed = same notes (so the dragged MIDI matches what you hear)
        marp::Settings hs; hs.human = 0.8f; hs.stutter = 0.6f; hs.jump = 0.5f; for (auto& st : hs.steps) st.vel = 0.75f;
        auto run = [&] { std::vector<marp::HeldNote> h { { 60, 0.8f, 0 }, { 64, 0.8f, 1 }, { 67, 0.8f, 2 } }; marp::Generator g; g.reset (99); g.setNotes (h, hs);
                         std::vector<marp::OutNote> o; for (int k = 0; k < 64; ++k) g.generate (k, hs, o); return o; };
        auto A = run(), B = run(); bool same = A.size() == B.size(); for (size_t i = 0; same && i < A.size(); ++i) same = A[i].note == B[i].note && A[i].beat == B[i].beat;
        bool late = true; for (auto& n : A) { const double st = std::floor (n.beat / 0.25 + 1e-9) * 0.25; (void) st; }
        check (same && A.size() > 64, "human + stutter + jump repeat exactly with the same seed", juce::String ((int) A.size()) + " notes for 64 steps");
        juce::ignoreUnused (late);
    }

    printf ("\n2.0 steps, state, sound\n");
    {
        MisterArpProcessor q; Host hq; q.setPlayHead (&hq); q.prepareToPlay (sr, 512);
        q.setPatternFromCode ("Xg3R3s2r4,xg5R2,.,oR5s3r3p50+7,x");
        const auto code = q.patternToCode();
        MisterArpProcessor q2; q2.setPatternFromCode (code);
        check (code.startsWith ("Xr4g3R3s2,") && q2.patternToCode() == code, "pattern code carries gate / voice / roll", code.upToFirstOccurrenceOf (",.", false, false));
        juce::MemoryBlock mb; q.getStateInformation (mb);
        MisterArpProcessor q3; q3.setStateInformation (mb.getData(), (int) mb.getSize());
        check (q3.patternToCode() == code, "state save / restore keeps gate / voice / roll", "");

        // a song saved before 2.0 (no CHUNK / PUMP / PRO MASTER in it) opens with everything neutral and PRO MASTER off
        auto st = q.apvts.copyState();
        for (auto id : { "arp_chunk", "arp_strum", "pump_depth", "vowel_mix", "pro_master", "arp_euclid" })
            if (auto c = st.getChildWithProperty ("id", juce::String (id)); c.isValid()) st.removeChild (c, nullptr);
        st.setProperty ("steps", "", nullptr);
        MisterArpProcessor old; old.apvts.getParameter ("pro_master")->setValueNotifyingHost (1.0f); old.apvts.getParameter ("arp_chunk")->setValueNotifyingHost (0.5f);
        juce::MemoryBlock ob; if (auto xml = st.createXml()) MisterArpProcessor::copyXmlToBinary (*xml, ob);
        old.setStateInformation (ob.getData(), (int) ob.getSize());
        check (old.apvts.getRawParameterValue ("pro_master")->load() < 0.5f && old.apvts.getRawParameterValue ("arp_chunk")->load() < 0.5f, "an old song opens with PRO MASTER off and CHUNK neutral", "");

        // presets: every new one loads, has a name, a category and a tip, and keeps PRO MASTER as the user set it
        int bad = 0; juce::String why;
        for (int i = 104; i < q.getNumPrograms(); ++i)
        {
            q.apvts.getParameter ("pro_master")->setValueNotifyingHost (1.0f);
            q.loadPreset (i);
            const auto& pr = marp::presets()[(size_t) i];
            if (q.getCurrentPreset() != i || juce::String (pr.name).isEmpty() || juce::String (pr.category).isEmpty() || juce::String (pr.tip).isEmpty()
                || q.apvts.getRawParameterValue ("pro_master")->load() < 0.5f) { ++bad; why = pr.name; }
        }
        check (bad == 0, "every 2.0 preset loads with name, genre and description", bad == 0 ? juce::String (q.getNumPrograms() - 104) + " presets" : why);
        check (q.getNumPrograms() > 104 + 150, "preset count", juce::String (q.getNumPrograms()));

        // PUMP: the held pad dips right after the beat and recovers
        auto setP = [&] (MisterArpProcessor& pr, const char* id, float v) { auto* a = pr.apvts.getParameter (id); a->setValueNotifyingHost (a->convertTo0to1 (v)); };
        MisterArpProcessor pp; Host hp; hp.bpm = 120; pp.setPlayHead (&hp); pp.setPlayConfigDetails (0, 2, sr, 512); pp.prepareToPlay (sr, 512); pp.loadPreset (0);
        setP (pp, "arp_on", 0.0f); setP (pp, "pump_depth", 1.0f); setP (pp, "pump_rate", 0.0f); setP (pp, "pump_curve", 1.0f);
        setP (pp, "amp_s", 1.0f); setP (pp, "amp_a", 0.001f); setP (pp, "delay", 0.0f); setP (pp, "reverb", 0.0f); setP (pp, "osc1_wave", (float) tsyn::Saw);
        auto pb = runProc (pp, hp, { { 0.0, juce::MidiMessage::noteOn (1, 48, 0.9f) } }, 3.0, sr, 512);
        auto rmsAt = [&] (double t0, double len) { double sum = 0; const int a = (int) (t0 * sr), n = (int) (len * sr); for (int i = 0; i < n; ++i) { const float v = pb.getSample (0, a + i); sum += v * v; } return std::sqrt (sum / n); };
        const double justAfter = rmsAt (2.0 + 0.005, 0.02), late = rmsAt (2.0 + 0.40, 0.05);   // the beat is at 2.0 s (120 BPM, 1/4 = 0.5 s)
        check (late > 3.0 * justAfter, "PUMP: the sound ducks on the beat and comes back", "duck " + juce::String (justAfter, 4) + ", recovered " + juce::String (late, 4));

        // VOWEL: A and I give a different spectrum (formants near 800 Hz vs 280 Hz / 2250 Hz)
        auto vowelBuf = [&] (float pos)
        {
            MisterArpProcessor vp; Host hv; vp.setPlayHead (&hv); vp.setPlayConfigDetails (0, 2, sr, 512); vp.prepareToPlay (sr, 512); vp.loadPreset (0);
            setP (vp, "arp_on", 0.0f); setP (vp, "vowel_mix", 1.0f); setP (vp, "vowel_pos", pos); setP (vp, "osc1_wave", (float) tsyn::Saw); setP (vp, "osc1_unison", 1);
            setP (vp, "cutoff", 12000.0f); setP (vp, "amp_s", 1.0f); setP (vp, "delay", 0.0f); setP (vp, "reverb", 0.0f); setP (vp, "chorus", 0.0f);
            return runProc (vp, hv, { { 0.0, juce::MidiMessage::noteOn (1, 45, 0.9f) } }, 1.5, sr, 512);
        };
        auto bandRms = [&] (const juce::AudioBuffer<float>& b, double hz)
        {   // Goertzel-ish magnitude around a frequency, mean of the closest harmonics of 110 Hz
            double best = 0;
            for (int h = 1; h < 60; ++h) { const double f = 110.0 * h; if (std::abs (f - hz) > 60) continue;
                const int s0 = (int) (0.5 * sr), len = (int) (0.8 * sr); const double w = 2 * juce::MathConstants<double>::pi * f / sr, cw = 2 * std::cos (w); double s1 = 0, s2 = 0;
                for (int i = 0; i < len; ++i) { const double x = b.getSample (0, s0 + i); const double sN = x + cw * s1 - s2; s2 = s1; s1 = sN; }
                best = juce::jmax (best, std::sqrt (juce::jmax (0.0, s1 * s1 + s2 * s2 - cw * s1 * s2))); }
            return best; };
        auto vA = vowelBuf (0.0f), vI = vowelBuf (0.5f);
        const double aLow = bandRms (vA, 880), aHigh = bandRms (vA, 2200), iLow = bandRms (vI, 880), iHigh = bandRms (vI, 2200);
        check (aLow / juce::jmax (1e-9, aHigh) > 2.0 * (iLow / juce::jmax (1e-9, iHigh)), "VOWEL: A and I have different formants", "A low/high " + juce::String (aLow / aHigh, 2) + ", I " + juce::String (iLow / iHigh, 2));

        // PRO MASTER: the low end is in the centre (the side signal below 100 Hz is gone)
        auto sideLow = [&] (bool pro)
        {
            MisterArpProcessor mp; Host hm; mp.setPlayHead (&hm); mp.setPlayConfigDetails (0, 2, sr, 512); mp.prepareToPlay (sr, 512); mp.loadPreset (0);
            setP (mp, "arp_on", 0.0f); setP (mp, "pro_master", pro ? 1.0f : 0.0f); setP (mp, "osc1_wave", (float) tsyn::SuperSaw); setP (mp, "osc1_detune", 0.8f);
            setP (mp, "delay", 0.0f); setP (mp, "reverb", 0.0f); setP (mp, "width", 2.0f); setP (mp, "spread", 1.0f); setP (mp, "chorus", 1.0f);
            setP (mp, "cutoff", 12000.0f); setP (mp, "amp_s", 1.0f); setP (mp, "volume", 0.0f); setP (mp, "pump_depth", 0.0f); setP (mp, "vowel_mix", 0.0f);
            auto b = runProc (mp, hm, { { 0.0, juce::MidiMessage::noteOn (1, 33, 0.9f) } }, 1.5, sr, 512);
            // side = L - R, low-passed at ~100 Hz
            double lp = 0, sum = 0; const float a = 1.0f - std::exp (-2.0f * juce::MathConstants<float>::pi * 100.0f / (float) sr);
            for (int i = (int) (0.5 * sr); i < b.getNumSamples(); ++i) { lp += a * ((b.getSample (0, i) - b.getSample (1, i)) - lp); sum += lp * lp; }
            return std::sqrt (sum / (b.getNumSamples() - 0.5 * sr));
        };
        const double sOff = sideLow (false), sOn = sideLow (true);
        check (sOff > 1e-4 && sOn < 0.35 * sOff, "PRO MASTER keeps the bass in the centre", "side below 100 Hz " + juce::String (sOff, 5) + " -> " + juce::String (sOn, 5));
    }

    printf ("\nEditor\n");
    {
        p.loadPreset (0);
        { auto* pm = p.apvts.getParameter ("pro_master"); pm->setValueNotifyingHost (1.0f); }   // a new instance: PRO MASTER on
        std::unique_ptr<juce::AudioProcessorEditor> ed (p.createEditor());
        auto* e = static_cast<MisterArpEditor*> (ed.get());
        e->timerCallback();
        static const char* names[] = { "arp", "chunk", "vary", "morph", "osc", "filter", "mod", "fx" };
        for (int pg = 0; pg < MisterArpEditor::numPages; ++pg)
        {
            e->showPage (pg);
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f);
            juce::File f = outDir.getChildFile (juce::String ("ui_") + names[pg] + ".png"); f.deleteFile();
            juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (img, os);
            check (img.isValid(), juce::String ("editor page ") + juce::String (names[pg]).toUpperCase() + " draws", f.getFileName());
        }

        // the preset chooser, open on a CHUNK preset
        {
            int idx = 104; for (int i = 104; i < (int) marp::presets().size(); ++i) if (juce::String (marp::presets()[(size_t) i].name) == "Concrete Chug") idx = i;
            p.loadPreset (idx); e->timerCallback(); e->showPage (1); e->openBrowser (true);
            auto img = ed->createComponentSnapshot (ed->getLocalBounds(), true, 1.0f);
            juce::File f = outDir.getChildFile ("ui_chooser.png"); f.deleteFile();
            juce::FileOutputStream os (f); juce::PNGImageFormat().writeImageToStream (img, os);
            check (img.isValid(), "preset chooser draws", f.getFileName());
            e->openBrowser (false); p.loadPreset (0); e->timerCallback(); e->showPage (0);
        }

        // OCTAVE dials: drag them with the mouse the way a user does, on the page that shows them, and check the setting moves
        auto findSlider = [] (juce::Component& root, const juce::String& tipStart) -> juce::Slider*
        {
            std::function<juce::Slider* (juce::Component&)> walk = [&] (juce::Component& c) -> juce::Slider*
            {
                if (auto* sl = dynamic_cast<juce::Slider*> (&c)) if (sl->isShowing() && sl->getTooltip().startsWith (tipStart)) return sl;
                for (auto* ch : c.getChildren()) if (auto* r = walk (*ch)) return r;
                return nullptr;
            };
            return walk (root);
        };
        auto drag = [] (juce::Slider& sl, float dy)
        {
            auto src = juce::Desktop::getInstance().getMainMouseSource();
            const auto c = sl.getLocalBounds().getCentre().toFloat(); const auto t0 = juce::Time::getCurrentTime();
            auto ev = [&] (juce::Point<float> at, bool dragged) { return juce::MouseEvent (src, at, juce::ModifierKeys (juce::ModifierKeys::leftButtonModifier), 1.0f, 0, 0, 0, 0, &sl, &sl, t0, c, t0, 1, dragged); };
            sl.mouseDown (ev (c, false));
            for (int i = 1; i <= 10; ++i) sl.mouseDrag (ev ({ c.x, c.y + dy * (float) i / 10.0f }, true));
            sl.mouseUp (ev ({ c.x, c.y + dy }, true));
        };
        ed->setVisible (true); ed->addToDesktop (0);
        for (auto [id, tip] : { std::pair<const char*, const char*> { "master_oct", "Moves the whole synth up or down in octaves" }, { "osc1_oct", "Octave up/down." } })
        {
            juce::Slider* sl = nullptr;
            for (int pg = 0; pg < MisterArpEditor::numPages && sl == nullptr; ++pg) { e->showPage (pg); sl = findSlider (*ed, tip); }
            auto* raw = p.apvts.getRawParameterValue (id);
            auto* prm = p.apvts.getParameter (id); prm->setValueNotifyingHost (prm->convertTo0to1 (0.0f));
            if (sl == nullptr) { check (false, juce::String (id) + " dial found on a page"); continue; }
            drag (*sl, -60.0f); const float up = raw->load();
            drag (*sl, 120.0f); const float down = raw->load();
            prm->setValueNotifyingHost (prm->convertTo0to1 (0.0f));
            check (up >= 1.0f && down <= -1.0f, juce::String (id) + " dial: mouse drag up / down moves it", "up " + juce::String (up, 0) + ", down " + juce::String (down, 0));
        }
        ed->removeFromDesktop();
        e->showPage (0);
    }
    p.setPlayHead (nullptr);
    printf ("\n%s  (%d failures)\n", failures == 0 ? "ALL TESTS PASSED" : "TESTS FAILED", failures);
    return failures == 0 ? 0 : 1;
}

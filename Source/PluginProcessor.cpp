/*
  ==============================================================================
    Mister Arp - PluginProcessor.cpp
    (c)(p) 2026 Tully EDM Vibe
  ==============================================================================
*/
#include "PluginProcessor.h"
#include "TullyLicence.h"
#include "PluginEditor.h"
#include "PresetLevels.h"

namespace
{
    // step <-> 32-bit word: on 1 | tie 1 | ratchet-1 2 | trans+12 5 | vel 7 | prob 7 | gate 3 | role 3 | roll 2
    // (the last three are new in 2.0: songs saved before have zeros there = the old behaviour)
    uint32_t pack (const marp::Step& s)
    {
        const uint32_t v = (uint32_t) juce::jlimit (0, 127, juce::roundToInt (s.vel * 127.0f));
        const uint32_t p = (uint32_t) juce::jlimit (0, 127, juce::roundToInt (s.prob * 127.0f));
        return (s.on ? 1u : 0u) | (s.tie ? 2u : 0u) | ((uint32_t) (juce::jlimit (1, 4, s.ratchet) - 1) << 2)
             | ((uint32_t) (juce::jlimit (-12, 12, s.trans) + 12) << 4) | (v << 9) | (p << 16)
             | ((uint32_t) juce::jlimit (0, 7, s.gate) << 23) | ((uint32_t) juce::jlimit (0, 7, s.role) << 26) | ((uint32_t) juce::jlimit (0, 3, s.roll) << 29);
    }
    marp::Step unpack (uint32_t w)
    {
        marp::Step s;
        s.on = (w & 1u) != 0; s.tie = (w & 2u) != 0; s.ratchet = (int) ((w >> 2) & 3u) + 1;
        s.trans = (int) ((w >> 4) & 31u) - 12; s.vel = (float) ((w >> 9) & 127u) / 127.0f; s.prob = (float) ((w >> 16) & 127u) / 127.0f;
        s.gate = (int) ((w >> 23) & 7u); s.role = (int) ((w >> 26) & 7u); s.roll = (int) ((w >> 29) & 3u);
        return s;
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout MisterArpProcessor::createLayout()
{
    using namespace juce;
    AudioProcessorValueTreeState::ParameterLayout l;
    tsyn::addSynthParameters (l);
    auto pct = AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return String (roundToInt (v * 100.0f)) + "%"; });
    l.add (std::make_unique<AudioParameterBool> (ParameterID { "arp_on", 1 }, "Arp On", true));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_mode", 1 }, "Arp Mode", marp::modeNames(), 0));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_rate", 1 }, "Arp Rate", marp::rateNames(), 2));
    l.add (std::make_unique<AudioParameterInt> (ParameterID { "arp_oct", 1 }, "Arp Octaves", 1, 4, 1));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_gate", 1 }, "Arp Gate", NormalisableRange<float> (0.05f, 1.5f), 0.6f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_swing", 1 }, "Arp Swing", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterInt> (ParameterID { "arp_steps", 1 }, "Arp Steps", 1, 16, 16));
    l.add (std::make_unique<AudioParameterBool> (ParameterID { "arp_latch", 1 }, "Arp Latch", false));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_key", 1 }, "Arp Key", marp::keyNames(), 0));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_scale", 1 }, "Arp Scale", marp::scaleNames(), 0));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_velkeys", 1 }, "Arp Key Velocity", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_bpm", 1 }, "Arp Tempo", NormalisableRange<float> (60.0f, 200.0f, 1.0f), 128.0f,
                                                  AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return String (roundToInt (v)) + " BPM"; })));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_bars", 1 }, "MIDI Bars", StringArray { "1 bar", "2 bars", "4 bars", "8 bars" }, 2));
    // 1.4 MORPH: the whole sound drifts between two states over 1-16 bars, locked to the song (the SQ presets)
    auto bip = AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { return (v > 0 ? "+" : "") + String (roundToInt (v * 100.0f)) + "%"; });
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "morph_bars", 2 }, "Morph Cycle", StringArray { "Off", "1 bar", "2 bars", "4 bars", "8 bars", "16 bars" }, 0));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "morph_curve", 2 }, "Morph Curve", StringArray { "Sweep", "Ramp", "Steps", "Random" }, 0));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "morph_cut", 2 }, "Morph Filter", NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bip));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "morph_reso", 2 }, "Morph Resonance", NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bip));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "morph_shape", 2 }, "Morph Shape", NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bip));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "morph_env", 2 }, "Morph Envelope", NormalisableRange<float> (-1.0f, 1.0f), 0.0f, bip));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "morph_drive", 2 }, "Morph Drive", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "morph_fx", 2 }, "Morph Space", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    // 2.0 CHUNK: every one of these is neutral at its default, so presets and songs from before play as they did
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_chunk", 3 }, "Chunk Style", marp::chunkNames(), 0));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_strum", 3 }, "Chunk Strum", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_accent", 3 }, "Chunk Accent", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_human", 3 }, "Chunk Human", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_stutter", 3 }, "Chunk Stutter", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_jump", 3 }, "Chunk Octave Jump", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterInt> (ParameterID { "arp_euclid", 3 }, "Euclid Hits", 0, 16, 0, AudioParameterIntAttributes().withStringFromValueFunction ([] (int v, int) { return v == 0 ? String ("Off") : String (v); })));
    l.add (std::make_unique<AudioParameterInt> (ParameterID { "arp_rotate", 3 }, "Euclid Rotate", 0, 15, 0));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "pump_depth", 3 }, "Pump Depth", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "pump_rate", 3 }, "Pump Rate", StringArray { "1/4", "1/8", "1/16" }, 0));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "pump_curve", 3 }, "Pump Curve", StringArray { "Snap", "Pump", "Breathe" }, 1));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "vowel_mix", 3 }, "Vowel Mix", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "vowel_pos", 3 }, "Vowel", NormalisableRange<float> (0.0f, 1.0f), 0.0f,
                                                  AudioParameterFloatAttributes().withStringFromValueFunction ([] (float v, int) { static const char* n[] = { "A", "E", "I", "O", "U" }; return String (n[juce::jlimit (0, 4, roundToInt (v * 4.0f))]) + "  " + String (roundToInt (v * 100.0f)) + "%"; })));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "vowel_scan", 3 }, "Vowel Scan", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    // 2.1 VARY: neutral at their defaults, so presets and songs from before play as they did
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_voicing", 4 }, "Chord Voicing", marp::voicingNames(), 0));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_octmode", 4 }, "Octave Order", marp::octModeNames(), 0));
    l.add (std::make_unique<AudioParameterFloat> (ParameterID { "arp_mutate", 4 }, "Evolve", NormalisableRange<float> (0.0f, 1.0f), 0.0f, pct));
    l.add (std::make_unique<AudioParameterChoice> (ParameterID { "arp_flip", 4 }, "Direction Flip", marp::flipNames(), 0));
    // PRO MASTER: warmth in the lows, glue and a level-matched preset (on in a new instance; songs saved before 2.0 load with it off)
    l.add (std::make_unique<AudioParameterBool> (ParameterID { "pro_master", 3 }, "Pro Master", true));
    return l;
}

MisterArpProcessor::MisterArpProcessor()
    : AudioProcessor (BusesProperties().withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMS", createLayout())
{
    tully::licence ("Mister Arp");   // purchase activation (TullyLicence.h)

    reader.attach (apvts);
    pMorphBars = apvts.getRawParameterValue ("morph_bars"); pMorphCurve = apvts.getRawParameterValue ("morph_curve");
    pMorphCut = apvts.getRawParameterValue ("morph_cut"); pMorphReso = apvts.getRawParameterValue ("morph_reso");
    pMorphShape = apvts.getRawParameterValue ("morph_shape"); pMorphEnv = apvts.getRawParameterValue ("morph_env");
    pMorphDrive = apvts.getRawParameterValue ("morph_drive"); pMorphFx = apvts.getRawParameterValue ("morph_fx");
    pOn = apvts.getRawParameterValue ("arp_on"); pMode = apvts.getRawParameterValue ("arp_mode"); pRate = apvts.getRawParameterValue ("arp_rate");
    pOct = apvts.getRawParameterValue ("arp_oct"); pGate = apvts.getRawParameterValue ("arp_gate"); pSwing = apvts.getRawParameterValue ("arp_swing");
    pSteps = apvts.getRawParameterValue ("arp_steps"); pLatch = apvts.getRawParameterValue ("arp_latch"); pKey = apvts.getRawParameterValue ("arp_key");
    pScale = apvts.getRawParameterValue ("arp_scale"); pVelKeys = apvts.getRawParameterValue ("arp_velkeys"); pBpm = apvts.getRawParameterValue ("arp_bpm");
    pChunk = apvts.getRawParameterValue ("arp_chunk"); pStrum = apvts.getRawParameterValue ("arp_strum"); pAccent = apvts.getRawParameterValue ("arp_accent");
    pHuman = apvts.getRawParameterValue ("arp_human"); pStutter = apvts.getRawParameterValue ("arp_stutter"); pJump = apvts.getRawParameterValue ("arp_jump");
    pEuclid = apvts.getRawParameterValue ("arp_euclid"); pRotate = apvts.getRawParameterValue ("arp_rotate");
    pVoicing = apvts.getRawParameterValue ("arp_voicing"); pOctMode = apvts.getRawParameterValue ("arp_octmode");
    pMutate = apvts.getRawParameterValue ("arp_mutate"); pFlip = apvts.getRawParameterValue ("arp_flip");
    pPumpDepth = apvts.getRawParameterValue ("pump_depth"); pPumpRate = apvts.getRawParameterValue ("pump_rate"); pPumpCurve = apvts.getRawParameterValue ("pump_curve");
    pVowelMix = apvts.getRawParameterValue ("vowel_mix"); pVowelPos = apvts.getRawParameterValue ("vowel_pos"); pVowelScan = apvts.getRawParameterValue ("vowel_scan");
    pPro = apvts.getRawParameterValue ("pro_master");
    for (auto& s : steps) s.store (pack (marp::Step {}));
    loadPreset (0);
}

bool MisterArpProcessor::isBusesLayoutSupported (const BusesLayout& l) const
{
    const auto out = l.getMainOutputChannelSet();
    return out == juce::AudioChannelSet::stereo() || out == juce::AudioChannelSet::mono();
}

void MisterArpProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    monoScratchBuf.assign ((size_t) juce::jmax (1, samplesPerBlock) * 2, 0.0f);
    engine.prepare (sampleRate, juce::jmax (1, samplesPerBlock));
    arp.prepare (sampleRate);
    keyboardState.reset();
    keysIn.ensureSize (2048); arpOut.ensureSize (2048); synthMidi.ensureSize (4096);
}

marp::Step MisterArpProcessor::getStep (int i) const noexcept { return unpack (steps[(size_t) juce::jlimit (0, marp::kMaxSteps - 1, i)].load()); }
void MisterArpProcessor::setStep (int i, const marp::Step& s) noexcept { steps[(size_t) juce::jlimit (0, marp::kMaxSteps - 1, i)].store (pack (s)); }

marp::Settings MisterArpProcessor::currentSettings() const
{
    marp::Settings s;
    s.mode = (int) pMode->load(); s.stepBeats = marp::rateBeats ((int) pRate->load()); s.octaves = (int) pOct->load();
    s.gate = pGate->load(); s.swing = pSwing->load(); s.numSteps = (int) pSteps->load();
    s.key = (int) pKey->load(); s.scale = (int) pScale->load(); s.velFromKeys = pVelKeys->load();
    s.chunk = (int) pChunk->load(); s.strum = pStrum->load(); s.accent = pAccent->load(); s.human = pHuman->load();
    s.stutter = pStutter->load(); s.jump = pJump->load(); s.euclid = (int) pEuclid->load(); s.rotate = (int) pRotate->load();
    s.voicing = (int) pVoicing->load(); s.octMode = (int) pOctMode->load(); s.mutate = pMutate->load(); s.flip = (int) pFlip->load();
    for (int i = 0; i < marp::kMaxSteps; ++i) s.steps[(size_t) i] = getStep (i);
    return s;
}

// MORPH: 0..1 along the cycle (song-locked while playing), then the sound is pushed towards its second state
void MisterArpProcessor::applyMorph (tsyn::Params& p, tsyn::FxParams& f, bool playing, double ppq, double bpm, int n)
{
    static const double barsOf[] = { 0, 1, 2, 4, 8, 16 };
    const int mb = juce::jlimit (0, 5, (int) pMorphBars->load());
    if (mb == 0) { morphNow.store (-1.0f); return; }
    const double cyc = barsOf[mb] * 4.0;   // beats
    double beat;
    if (playing) beat = ppq;
    else { morphFreeBeats += (double) n / getSampleRate() * bpm / 60.0; beat = morphFreeBeats; }
    const double ph = std::fmod (juce::jmax (0.0, beat), cyc) / cyc;
    float m = 0.0f;
    switch ((int) pMorphCurve->load())
    {
        case 1:  m = (float) ph; break;                                                               // ramp up, then back
        case 2:  m = (float) std::floor (ph * 4.0) / 3.0f; break;                                     // 4 steps per cycle
        case 3:  { const uint32_t k = (uint32_t) (int64_t) std::floor (beat / 4.0) * 2654435761u;     // a new state every bar
                   m = (float) ((k >> 8) & 0xffff) / 65535.0f; break; }
        default: m = (float) (0.5 - 0.5 * std::cos (ph * juce::MathConstants<double>::twoPi)); break; // sweep there and back
    }
    morphSm += 0.25f * (m - morphSm);   // a step lands over a few blocks, not as a click
    m = morphSm;
    p.cutoff = juce::jlimit (30.0f, 20000.0f, p.cutoff * std::pow (2.0f, m * pMorphCut->load() * 4.0f));
    p.reso = juce::jlimit (0.0f, 0.95f, p.reso + m * pMorphReso->load() * 0.6f);
    for (auto& sh : p.shape) sh = juce::jlimit (0.0f, 1.0f, sh + m * pMorphShape->load());
    p.fltEnv = juce::jlimit (-1.0f, 1.0f, p.fltEnv + m * pMorphEnv->load());
    const float dr = m * pMorphDrive->load();
    if (dr > 0.0f) { if (f.driveType == tsyn::DOff) f.driveType = tsyn::DSoft; f.drive = juce::jlimit (0.0f, 1.0f, f.drive + dr); }
    const float sp = m * pMorphFx->load();
    f.delayMix = juce::jlimit (0.0f, 1.0f, f.delayMix + 0.35f * sp); f.reverbMix = juce::jlimit (0.0f, 1.0f, f.reverbMix + 0.3f * sp);
    morphNow.store (m);
}

void MisterArpProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midi)
{
    if (! tully::licence().ok()) { buffer.clear(); midi.clear(); return; }   // not activated yet: silent

    juce::ScopedNoDenormals nd;
    const int n = buffer.getNumSamples();
    const int nch = buffer.getNumChannels();
    if (n == 0 || nch == 0) return;

    double bpm = pBpm->load(), ppq = 0.0; bool playing = false, hasTempo = false;
    if (auto* ph = getPlayHead())
        if (auto pos = ph->getPosition())
        {
            if (auto b = pos->getBpm()) { bpm = *b; hasTempo = true; }
            if (auto p = pos->getPpqPosition()) ppq = *p; else hasTempo = hasTempo && false;
            playing = pos->getIsPlaying() && pos->getPpqPosition().hasValue();
        }
    tempo.store (bpm); hostTempo.store (hasTempo);

    tsyn::Params p; tsyn::FxParams f;
    const double lfoBeats = reader.read (p, f, bpm);
    applyMorph (p, f, playing, ppq, bpm, n);

    // song position for the tempo-locked extras (PUMP, VOWEL scan): the DAW's, or our own clock when it is stopped
    const double beatsPerSample = juce::jlimit (30.0, 300.0, bpm) / 60.0 / getSampleRate();
    double beat0;
    if (playing) { beat0 = ppq; pumpFreeBeat = ppq; }
    else beat0 = pumpFreeBeat;
    pumpFreeBeat = beat0 + n * beatsPerSample;

    const bool pro = pPro->load() > 0.5f;
    f.pro = pro;
    f.vowelMix = pVowelMix->load();
    f.vowelPos = pVowelPos->load();
    if (f.vowelMix > 0.0f && pVowelScan->load() > 0.0f)   // the vowel travels A-E-I-O-U-... over two bars
        f.vowelPos = juce::jlimit (0.0f, 1.0f, f.vowelPos + pVowelScan->load() * (float) (0.5 - 0.5 * std::cos (juce::MathConstants<double>::twoPi * beat0 / 8.0)));
    if (pro && currentPreset >= 0) p.volume *= juce::Decibels::decibelsToGain (MALevels::trimDb (currentPreset));   // every preset lands at the same loudness
    engine.setParams (p, f);
    engine.setLfoSync (lfoBeats > 0.0 && playing, ppq, lfoBeats);

    keyboardState.processNextMidiBuffer (midi, 0, n, true);

    const bool on = pOn->load() > 0.5f;
    synthMidi.clear();
    if (on)
    {
        keysIn.clear(); arpOut.clear();
        for (const auto m : midi)
        {
            const auto msg = m.getMessage();
            if (msg.isNoteOnOrOff() || msg.isAllNotesOff() || msg.isAllSoundOff()) keysIn.addEvent (msg, m.samplePosition);
            else synthMidi.addEvent (msg, m.samplePosition);
        }
        arp.process (keysIn, arpOut, n, currentSettings(), pLatch->load() > 0.5f, playing, ppq, bpm);
        synthMidi.addEvents (arpOut, 0, n, 0);
        const juce::SpinLock::ScopedTryLockType lock (chordLock);
        if (lock.isLocked()) { arp.rememberChord(); exportChord = arp.notesForExport (pLatch->load() > 0.5f); }
    }
    else
    {
        if (wasOn) { arpOut.clear(); arp.flushAll (arpOut, 0); synthMidi.addEvents (arpOut, 0, n, 0); arp.reset(); }
        synthMidi.addEvents (midi, 0, n, 0);
    }
    wasOn = on;

    float* L = buffer.getWritePointer (0);
    float* R = nch > 1 ? buffer.getWritePointer (1) : nullptr;
    if (R == nullptr) { R = monoScratch (n); std::fill (R, R + n, 0.0f); }   // preallocated: no audio-thread malloc
    int pos = 0;
    for (const auto meta : synthMidi)
    {
        const int at = juce::jlimit (0, n, meta.samplePosition);
        if (at > pos) { engine.render (L + pos, R + pos, at - pos); pos = at; }
        engine.handleMidi (meta.getMessage());
    }
    if (pos < n) engine.render (L + pos, R + pos, n - pos);
    // PUMP: a tempo-locked dip after every beat, like a sidechained compressor
    if (pPumpDepth->load() > 0.001f)
    {
        static const double rates[] = { 1.0, 0.5, 0.25 };
        static const float powers[] = { 4.0f, 2.2f, 1.0f };
        const double period = rates[juce::jlimit (0, 2, (int) pPumpRate->load())];
        const float depth = pPumpDepth->load(), pw = powers[juce::jlimit (0, 2, (int) pPumpCurve->load())];
        const float att = 1.0f - std::exp (-1.0f / (0.0015f * (float) getSampleRate()));
        for (int i = 0; i < n; ++i)
        {
            const double b = (beat0 + i * beatsPerSample) / period;
            const float ph = (float) (b - std::floor (b));
            const float target = 1.0f - depth * std::pow (1.0f - ph, pw);
            pumpGain += (target > pumpGain ? 1.0f : att) * (target - pumpGain);   // dips within 1.5 ms, recovers on the curve
            L[i] *= pumpGain; R[i] *= pumpGain;
        }
    }
    else pumpGain = 1.0f;
    if (nch == 1) for (int i = 0; i < n; ++i) L[i] = 0.5f * (L[i] + R[i]);
    for (int c = 2; c < nch; ++c) buffer.clear (c, 0, n);
    scope.push (L, nch > 1 ? R : L, n);
    midi.clear();
}

juce::File MisterArpProcessor::exportMidi (int bars, const juce::File& file, bool& usedDefault)
{
    std::vector<marp::HeldNote> notes;
    { const juce::SpinLock::ScopedLockType lock (chordLock); notes = exportChord; }
    usedDefault = notes.empty();
    if (usedDefault) notes = { { 48, 0.8f, 0 }, { 51, 0.8f, 1 }, { 55, 0.8f, 2 } };   // C minor
    return marp::exportMidi (notes, currentSettings(), bars, tempo.load(), file);
}

// ---- pattern code: steps separated by ','  e.g. "X,x,o,.,x_,_,xr2,x+12p50"
//      x = on (vel .75)  X = accent (1.0)  o = soft (.5)  . = rest  _ = tie
//      rN = ratchet N   pNN = probability %   +N / -N = transpose
void MisterArpProcessor::setPatternFromCode (const juce::String& code)
{
    auto toks = juce::StringArray::fromTokens (code, ",", "");
    for (int i = 0; i < marp::kMaxSteps; ++i)
    {
        marp::Step s;
        const juce::String t = i < toks.size() ? toks[i].trim() : juce::String ("x");
        if (t.isEmpty()) { setStep (i, s); continue; }
        const auto c = t[0];
        s.on = c != '.'; s.tie = c == '_';
        s.vel = c == 'X' ? 1.0f : c == 'o' ? 0.5f : 0.75f;
        for (int k = 1; k < t.length(); ++k)
        {
            const auto m = t[k];
            if (m == 'r') s.ratchet = juce::jlimit (1, 4, t.substring (k + 1).getIntValue());
            else if (m == 'p') s.prob = juce::jlimit (0.0f, 1.0f, (float) t.substring (k + 1).getIntValue() / 100.0f);
            else if (m == '+') s.trans = juce::jlimit (-12, 12, t.substring (k + 1).getIntValue());
            else if (m == '-') s.trans = juce::jlimit (-12, 12, -t.substring (k + 1).getIntValue());
            else if (m == '_') s.tie = true;
            else if (m == 'v') s.vel = juce::jlimit (0.05f, 1.0f, (float) t.substring (k + 1).getIntValue() / 100.0f);
            else if (m == 'g') s.gate = juce::jlimit (0, 7, t.substring (k + 1).getIntValue());     // gate multiplier code
            else if (m == 'R') s.role = juce::jlimit (0, 7, t.substring (k + 1).getIntValue());     // voicing: 1 arp 2 chord 3 bass 4 top 5 power 6 octave 7 open
            else if (m == 's') s.roll = juce::jlimit (0, 3, t.substring (k + 1).getIntValue());     // ratchet shape: 1 up 2 down 3 accelerate
        }
        setStep (i, s);
    }
}

juce::String MisterArpProcessor::patternToCode() const
{
    juce::StringArray out;
    for (int i = 0; i < marp::kMaxSteps; ++i)
    {
        const auto s = getStep (i);
        juce::String t = ! s.on ? "." : s.tie ? "_" : s.vel > 0.9f ? "X" : s.vel < 0.6f ? "o" : "x";
        if (s.on && ! s.tie && std::abs (s.vel - 0.75f) > 0.02f && std::abs (s.vel - 1.0f) > 0.02f && std::abs (s.vel - 0.5f) > 0.02f)
            t << "v" << juce::roundToInt (s.vel * 100.0f);
        if (s.ratchet > 1) t << "r" << s.ratchet;
        if (s.prob < 0.99f) t << "p" << juce::roundToInt (s.prob * 100.0f);
        if (s.trans > 0) t << "+" << s.trans; else if (s.trans < 0) t << s.trans;
        if (s.gate > 0) t << "g" << s.gate;
        if (s.role > 0) t << "R" << s.role;
        if (s.roll > 0) t << "s" << s.roll;
        out.add (t);
    }
    return out.joinIntoString (",");
}

void MisterArpProcessor::loadPreset (int index)
{
    if (! juce::isPositiveAndBelow (index, (int) marp::presets().size())) return;
    auto extra = tsyn::applyPreset (apvts, marp::presets()[(size_t) index], { "arp_bpm", "arp_bars", "arp_on", "arp_latch", "pro_master" });
    setPatternFromCode (extra.containsKey ("steps") ? extra["steps"] : juce::String());
    currentPreset = index;
}

void MisterArpProcessor::getStateInformation (juce::MemoryBlock& dest)
{
    auto st = apvts.copyState();
    st.setProperty ("preset", currentPreset, nullptr);
    juce::StringArray words; for (auto& s : steps) words.add (juce::String ((juce::int64) s.load()));
    st.setProperty ("steps", words.joinIntoString (" "), nullptr);
    if (auto xml = st.createXml()) copyXmlToBinary (*xml, dest);
}

void MisterArpProcessor::setStateInformation (const void* data, int size)
{
    if (auto xml = getXmlFromBinary (data, size))
        if (xml->hasTagName (apvts.state.getType()))
        {
            auto st = juce::ValueTree::fromXml (*xml);
            currentPreset = juce::jlimit (0, getNumPrograms() - 1, (int) st.getProperty ("preset", 0));
            auto words = juce::StringArray::fromTokens (st.getProperty ("steps").toString(), " ", "");
            for (int i = 0; i < marp::kMaxSteps && i < words.size(); ++i) steps[(size_t) i].store ((uint32_t) words[i].getLargeIntValue());
            apvts.replaceState (st);
            // anything this song never saved (saved before 2.0) goes back to neutral, and PRO MASTER to off: old songs sound as they did
            juce::StringArray saved;
            for (auto* c : xml->getChildIterator()) saved.add (c->getStringAttribute ("id"));
            for (auto* prm : getParameters())
                if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm); rp != nullptr && ! saved.contains (rp->getParameterID()))
                    rp->setValueNotifyingHost (rp->getParameterID() == "pro_master" ? 0.0f : rp->getDefaultValue());
        }
}

juce::AudioProcessorEditor* MisterArpProcessor::createEditor() { return new MisterArpEditor (*this); }
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new MisterArpProcessor(); }

// MAGolden: renders every preset with a fixed seed and writes name, peak, rms (dB) and a hash of the audio.
//   MAGolden out.csv [--pro]      (used to prove old presets sound exactly as before, and to level-match the new ones)
#include <juce_audio_utils/juce_audio_utils.h>
#include "../Source/PluginProcessor.h"

struct Host : juce::AudioPlayHead
{
    double bpm = 128.0, ppq = 0.0;
    juce::Optional<PositionInfo> getPosition() const override { PositionInfo p; p.setBpm (bpm); p.setPpqPosition (ppq); p.setIsPlaying (true); return p; }
};

int main (int argc, char** argv)
{
    juce::ScopedJuceInitialiser_GUI init;
    if (argc > 1 && juce::String (argv[1]) == "--dump-params")   // for tools/lint_presets.py: every parameter id, its kind, choices and range
    {
        MisterArpProcessor p;
        for (auto* prm : p.getParameters())
            if (auto* rp = dynamic_cast<juce::RangedAudioParameter*> (prm))
            {
                juce::String line = rp->getParameterID() + "|";
                if (auto* c = dynamic_cast<juce::AudioParameterChoice*> (rp)) line << "choice|" << c->choices.joinIntoString (";");
                else if (dynamic_cast<juce::AudioParameterBool*> (rp)) line << "bool|";
                else { const auto r = rp->getNormalisableRange(); line << "float|" << r.start << ";" << r.end << ";" << (dynamic_cast<juce::AudioParameterInt*> (rp) ? "int" : "float"); }
                printf ("%s\n", line.toRawUTF8());
            }
        return 0;
    }
    if (argc > 3 && juce::String (argv[1]) == "--wav")   // MAGolden --wav "Preset name" out.wav [--pro]: one preset as a 16-bit stereo WAV (and where its peak is)
    {
        MisterArpProcessor p; Host host; p.setPlayHead (&host); const double sr0 = 48000.0; const int blk = 512;
        p.setPlayConfigDetails (0, 2, sr0, blk); p.prepareToPlay (sr0, blk);
        int idx = -1; for (int i = 0; i < (int) marp::presets().size(); ++i) if (juce::String (marp::presets()[(size_t) i].name) == argv[2]) idx = i;
        if (idx < 0) { printf ("no such preset\n"); return 1; }
        bool pr = false; for (int a = 4; a < argc; ++a) if (juce::String (argv[a]) == "--pro") pr = true;
        p.apvts.getParameter ("pro_master")->setValueNotifyingHost (pr ? 1.0f : 0.0f);
        p.loadPreset (idx); marp::Player::fixedSeed() = 12345; p.arp.reset();
        const int total = (int) (8.0 * sr0), held = (int) (6.0 * sr0);
        juce::AudioBuffer<float> all (2, total); double pk = 0; int pkAt = 0;
        juce::AudioBuffer<float> buf (2, blk);
        for (int pos = 0; pos < total; pos += blk)
        {
            juce::MidiBuffer mb;
            if (pos == 0) for (int nn : { 48, 51, 55, 58 }) mb.addEvent (juce::MidiMessage::noteOn (1, nn, 0.8f), 0);
            if (pos <= held && held < pos + blk) for (int nn : { 48, 51, 55, 58 }) mb.addEvent (juce::MidiMessage::noteOff (1, nn), held - pos);
            buf.clear(); p.processBlock (buf, mb); host.ppq += blk * host.bpm / 60.0 / sr0;
            for (int c = 0; c < 2; ++c) all.copyFrom (c, pos, buf, c, 0, juce::jmin (blk, total - pos));
            for (int k = 0; k < juce::jmin (blk, total - pos); ++k) { const double v = std::abs (buf.getSample (0, k)); if (v > pk) { pk = v; pkAt = pos + k; } }
        }
        juce::File f (argv[3]); f.deleteFile(); juce::WavAudioFormat wav; std::unique_ptr<juce::AudioFormatWriter> w (wav.createWriterFor (new juce::FileOutputStream (f), sr0, 2, 16, {}, 0));
        if (w) w->writeFromAudioSampleBuffer (all, 0, total);
        printf ("%s: peak %.2f dB at %.3f s (%.2f beats)\n", argv[2], juce::Decibels::gainToDecibels ((float) pk), pkAt / sr0, pkAt / sr0 * 128.0 / 60.0);
        return 0;
    }
    const juce::File out (argc > 1 ? argv[1] : "/tmp/golden.csv");
    const double sr = 48000.0; const int block = 512;
    bool pro = false; for (int a = 2; a < argc; ++a) if (juce::String (argv[a]) == "--pro") pro = true;
    marp::Player::fixedSeed() = 12345;
    juce::String csv = "index,name,category,peak_db,rms_db,hash,play_db\n";
    const int n = (int) marp::presets().size();
    for (int i = 0; i < n; ++i)
    {
        MisterArpProcessor p; Host host; p.setPlayHead (&host);
        p.setPlayConfigDetails (0, 2, sr, block); p.prepareToPlay (sr, block);
        p.apvts.getParameter ("pro_master")->setValueNotifyingHost (pro ? 1.0f : 0.0f);
        p.loadPreset (i);
        marp::Player::fixedSeed() = 12345; p.arp.reset();
        const int total = (int) (6.0 * sr), held = (int) (4.0 * sr);
        juce::AudioBuffer<float> buf (2, block);
        double sum = 0, pk = 0; juce::uint64 h = 1469598103934665603ull; size_t cnt = 0;
        std::vector<double> frames; double frameSum = 0; int frameN = 0;   // 20 ms frames, to find the playing parts
        for (int pos = 0; pos < total; pos += block)
        {
            juce::MidiBuffer mb;
            if (pos == 0) for (int nn : { 48, 51, 55, 58 }) mb.addEvent (juce::MidiMessage::noteOn (1, nn, 0.8f), 0);
            if (pos <= held && held < pos + block) for (int nn : { 48, 51, 55, 58 }) mb.addEvent (juce::MidiMessage::noteOff (1, nn), held - pos);
            buf.clear(); p.processBlock (buf, mb);
            host.ppq += block * host.bpm / 60.0 / sr;
            for (int c = 0; c < 2; ++c)
                for (int k = 0; k < block; ++k)
                {
                    const float v = buf.getSample (c, k);
                    pk = juce::jmax (pk, (double) std::abs (v)); sum += (double) v * v; ++cnt;
                    frameSum += (double) v * v; if (++frameN == 960 * 2) { frames.push_back (frameSum / frameN); frameSum = 0; frameN = 0; }
                    const int q = (int) std::lround (v * 20000.0f);
                    h ^= (juce::uint64) (juce::uint32) q; h *= 1099511628211ull;
                }
        }
        csv << i << ",\"" << p.getProgramName (i) << "\",\"" << marp::presets()[(size_t) i].category << "\","
            << juce::String (juce::Decibels::gainToDecibels ((float) pk, -120.0f), 2) << "," << juce::String (10.0 * std::log10 (sum / (double) cnt + 1e-12), 2) << ","
            << juce::String::toHexString ((juce::int64) h) << ",";
        {   // loudness of the playing parts: mean power of the frames within 18 dB of the loudest one
            double mx = 0; for (double f : frames) mx = juce::jmax (mx, f);
            double acc = 0; int c2 = 0; for (double f : frames) if (f > mx * 0.0158) { acc += f; ++c2; }
            csv << juce::String (10.0 * std::log10 (acc / juce::jmax (1, c2) + 1e-12), 2) << "\n";
        }
    }
    out.replaceWithText (csv);
    printf ("wrote %d presets to %s\n", n, out.getFullPathName().toRawUTF8());
    return 0;
}

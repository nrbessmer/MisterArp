/*
  ==============================================================================
    Tully EDM Vibe - TullyUI.h
    (c)(p) 2026 Tully EDM Vibe

    Shared look: colours, knobs, combo boxes, preset bar, scope, the header with
    the Tully EDM Vibe logo + info@tullyedmvibe.com footer, and the full synth
    panel used by Mister Leads and the SOUND page of Mister Arp.
  ==============================================================================
*/
#pragma once

#include <juce_gui_extra/juce_gui_extra.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include "SynthParams.h"
#include "TullyNeon.h"

namespace tui
{
    namespace Col   // the shared neon palette (TullyNeon.h)
    {
        const juce::Colour bg      = neon::Pal::night0;
        const juce::Colour panel   = neon::Pal::glass;
        const juce::Colour panelHi = neon::Pal::glassHi;
        const juce::Colour line    = neon::Pal::edge;
        const juce::Colour text    = neon::Pal::text;
        const juce::Colour dim     = neon::Pal::dim;
        const juce::Colour cyan    = neon::Pal::cyan;
        const juce::Colour pink    = neon::Pal::pink;
        const juce::Colour amber   = neon::Pal::amber;
        const juce::Colour violet  = neon::Pal::violet;
        const juce::Colour green   = neon::Pal::green;
    }

    using APVTS = juce::AudioProcessorValueTreeState;

    //==========================================================================
    class LnF : public neon::LookAndFeel
    {
    public:
        explicit LnF (juce::Colour accentColour = Col::cyan) : neon::LookAndFeel (accentColour) {}
    };

    //==========================================================================
    class Knob : public juce::Component
    {
    public:
        Knob (APVTS& s, const juce::String& id, const juce::String& cap, juce::Colour c, const juce::String& tip)
            : caption (cap)
        {
            slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
            slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 70, 13);
            slider.setColour (juce::Slider::rotarySliderFillColourId, c);
            slider.setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
            slider.setMouseDragSensitivity (170);
            slider.setTooltip (tip + "  (double-click: default, shift-drag: fine)");
            auto* prm = s.getParameter (id);
            jassert (prm != nullptr);
            slider.setDoubleClickReturnValue (true, (double) s.getParameterRange (id).convertFrom0to1 (prm->getDefaultValue()));
            slider.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
            slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
            slider.setColour (juce::Slider::textBoxTextColourId, Col::text);
            addAndMakeVisible (slider);
            att = std::make_unique<APVTS::SliderAttachment> (s, id, slider);
        }
        void resized() override { auto b = getLocalBounds(); b.removeFromTop (13); slider.setBounds (b); }
        void paint (juce::Graphics& g) override
        {
            g.setColour (slider.isMouseOverOrDragging() ? Col::text : Col::dim);
            g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
            g.drawFittedText (caption, getLocalBounds().removeFromTop (13), juce::Justification::centred, 1, 0.8f);
        }
        juce::Slider slider;
    private:
        juce::String caption;
        std::unique_ptr<APVTS::SliderAttachment> att;
    };

    class Choice : public juce::ComboBox
    {
    public:
        Choice (APVTS& s, const juce::String& id, const juce::String& tip)
        {
            if (auto* c = dynamic_cast<juce::AudioParameterChoice*> (s.getParameter (id))) addItemList (c->choices, 1);
            setTooltip (tip);
            att = std::make_unique<APVTS::ComboBoxAttachment> (s, id, *this);
        }
    private:
        std::unique_ptr<APVTS::ComboBoxAttachment> att;
    };

    class Toggle : public juce::TextButton
    {
    public:
        Toggle (APVTS& s, const juce::String& id, const juce::String& text, juce::Colour on, const juce::String& tip)
            : juce::TextButton (text)
        {
            setClickingTogglesState (true);
            setColour (juce::TextButton::buttonOnColourId, on);
            setTooltip (tip);
            att = std::make_unique<APVTS::ButtonAttachment> (s, id, *this);
        }
    private:
        std::unique_ptr<APVTS::ButtonAttachment> att;
    };

    //==========================================================================
    inline void paintSection (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& t, juce::Colour c)
    {
        neon::glassPanel (g, r.toFloat(), c, t, 9.0f, 0.78f);
    }

    // Header: logo, product name, TULLY EDM VIBE, subtitle + version. Footer: (c) + email.
    // (slate look, Nov 2026: the wordmark header shared with every plug-in; width = the editor's width,
    //  textRight = where the header text must stop, e.g. the preset bar)
    inline void paintHeader (juce::Graphics& g, const juce::Image& logo, const juce::String& title, const juce::String& subtitle, juce::Colour accent,
                             int width = 0, int textRight = 0, int height = 70)
    {
        const int w = width > 0 ? width : g.getClipBounds().getRight();
        neon::paintHeader (g, { 0, 0, w, height }, logo, title, subtitle + "   v" + juce::String (JucePlugin_VersionString), accent, textRight);
    }
    inline void paintFooter (juce::Graphics& g, juce::Rectangle<int> area)
    {
        g.setColour (Col::dim.withAlpha (0.75f)); g.setFont (juce::FontOptions (10.5f));
        g.drawText ("(c)(p) 2026 Tully EDM Vibe  |  info@tullyedmvibe.com  |  www.tullyedmvibe.com", area, juce::Justification::centredRight);
    }

    //==========================================================================
    // Bass Professor style branding (VocalPunch, King Master):
    // product logo as a faint full-window watermark + header thumbnail, and the
    // Tully EDM Vibe logo next to the (c) line with clickable email + website.
    inline void paintWatermark (juce::Graphics& g, const juce::Image& img, juce::Rectangle<int> area, float alpha)
    {
        if (! img.isValid()) return;
        g.setOpacity (alpha);
        g.drawImage (img, area.toFloat(), juce::RectanglePlacement::centred | juce::RectanglePlacement::fillDestination);
        g.setOpacity (1.0f);
    }

    inline void paintBrandHeader (juce::Graphics& g, int width, int h, const juce::Image& productLogo, const juce::Image& tullyLogo,
                                  const juce::String& title, const juce::String& subtitle, juce::Colour accent, int textRight = 0)
    {
        neon::paintHeader (g, { 0, 0, width, h }, productLogo, title, "v" + juce::String (JucePlugin_VersionString) + "   " + subtitle, accent, textRight);
        // right: Tully logo + (c)
        const int bw = 200, lh = h - 12;
        if (tullyLogo.isValid())
            g.drawImageWithin (tullyLogo, width - 10 - bw - 6 - lh, 6, lh, lh, juce::RectanglePlacement::centred, false);
        g.setColour (Col::dim); g.setFont (juce::FontOptions (11.0f));
        g.drawText (juce::String::fromUTF8 ("\xc2\xa9\xe2\x84\x97 2026 Tully EDM Vibe"), width - 10 - bw, 8, bw, 16, juce::Justification::right);
    }

    // email + website links, placed under the (c) line by the editor
    class BrandLinks : public juce::Component
    {
    public:
        BrandLinks()
        {
            for (auto* b : { &email, &site })
            {
                b->setFont (juce::FontOptions (11.5f), false, juce::Justification::centredRight);
                b->setColour (juce::HyperlinkButton::textColourId, Col::cyan);
                addAndMakeVisible (b);
            }
            email.setTooltip ("Questions or feedback? Email us.");
            site.setTooltip ("More plugins, manuals and updates.");
        }
        void resized() override { auto b = getLocalBounds(); email.setBounds (b.removeFromTop (b.getHeight() / 2)); site.setBounds (b); }
    private:
        juce::HyperlinkButton email { "info@tullyedmvibe.com", juce::URL ("mailto:info@tullyedmvibe.com") };
        juce::HyperlinkButton site { "www.tullyedmvibe.com", juce::URL ("https://www.tullyedmvibe.com") };
    };

    // translucent section so the watermark shows through (like Bass Professor)
    inline void paintGlassSection (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& t, juce::Colour c)
    {
        neon::glassPanel (g, r.toFloat(), c, t, 9.0f, 0.62f);
    }

    // vertical level meter (dB) with peak value text
    class LevelMeter : public juce::Component, public juce::SettableTooltipClient
    {
    public:
        LevelMeter (juce::String cap, juce::Colour c, float lo = -48.0f, float hi = 0.0f, bool fromTop = false)
            : caption (std::move (cap)), colour (c), minDb (lo), maxDb (hi), reduction (fromTop) {}
        void setValue (float db) { if (std::abs (db - value) > 0.05f) { value = db; repaint(); } }
        void paint (juce::Graphics& g) override
        {
            auto b = getLocalBounds().toFloat();
            auto cap = b.removeFromBottom (14);
            auto txt = b.removeFromBottom (14);
            auto bar = b.reduced (b.getWidth() * 0.28f, 2);
            g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillRoundedRectangle (bar.expanded (2.0f), 4.0f);
            const float v = juce::jlimit (0.0f, 1.0f, (value - minDb) / (maxDb - minDb));
            const float lit = reduction ? 1.0f - v : v;
            // LED segments: lit ones glow (accent -> brand pink at the top), unlit ones ghost
            const int segs = juce::jmax (6, (int) (bar.getHeight() / 5.0f));
            const float sh = bar.getHeight() / (float) segs;
            for (int i = 0; i < segs; ++i)
            {
                const float f = (float) (i + 0.5f) / (float) segs;          // 0 = bottom
                const bool on = reduction ? (1.0f - f) < lit : f < lit;
                auto seg = juce::Rectangle<float> (bar.getX(), bar.getBottom() - (float) (i + 1) * sh, bar.getWidth(), sh).reduced (0.0f, 0.8f);
                const auto col = reduction ? colour : colour.interpolatedWith (Col::pink, juce::jlimit (0.0f, 1.0f, (f - 0.55f) / 0.45f));
                if (on) { g.setColour (col.withAlpha (0.25f)); g.fillRoundedRectangle (seg.expanded (2.0f, 0.5f), 2.0f); }
                g.setColour (on ? col : col.withAlpha (0.10f)); g.fillRoundedRectangle (seg, 1.5f);
            }
            g.setColour (Col::text); g.setFont (juce::FontOptions (10.0f));
            g.drawText (value <= minDb + 0.1f ? juce::String ("-inf") : juce::String (value, 1), txt, juce::Justification::centred);
            g.setColour (Col::dim); g.setFont (juce::FontOptions (9.5f, juce::Font::bold));
            g.drawText (caption, cap, juce::Justification::centred);
        }
    private:
        juce::String caption; juce::Colour colour; float minDb, maxDb, value = -100.0f; bool reduction;
    };

    //==========================================================================
    // Preset bar: < [combo] >  + one-line description
    class PresetBar : public juce::Component
    {
    public:
        std::function<int()> getCurrent;
        std::function<void (int)> load;

        PresetBar (const std::vector<tsyn::Preset>& list) : presets (list)
        {
            juce::String last; int id = 1;
            for (auto& p : presets)
            {
                if (last != p.category) { last = p.category; box.addSectionHeading (last); }
                box.addItem (p.name, id++);
            }
            box.onChange = [this] { const int i = box.getSelectedId() - 1; if (i >= 0 && load) { load (i); tip.setText (presets[(size_t) i].tip, juce::dontSendNotification); } };
            box.setTooltip ("Presets. Everything stays adjustable after loading one.");
            prev.setTooltip ("Previous preset"); next.setTooltip ("Next preset");
            prev.onClick = [this] { step (-1); }; next.onClick = [this] { step (1); };
            tip.setFont (juce::FontOptions (11.5f)); tip.setColour (juce::Label::textColourId, Col::dim);
            for (auto* c : std::initializer_list<juce::Component*> { &prev, &box, &next, &tip }) addAndMakeVisible (c);
        }
        void sync()
        {
            if (! getCurrent) return;
            const int c = getCurrent();
            if (box.getSelectedId() != c + 1)
            {
                box.setSelectedId (c + 1, juce::dontSendNotification);
                if (juce::isPositiveAndBelow (c, (int) presets.size())) tip.setText (presets[(size_t) c].tip, juce::dontSendNotification);
            }
        }
        void resized() override
        {
            auto b = getLocalBounds();
            auto row = b.removeFromTop (26);
            prev.setBounds (row.removeFromLeft (26)); row.removeFromLeft (4);
            next.setBounds (row.removeFromRight (26)); row.removeFromRight (4);
            box.setBounds (row);
            tip.setBounds (b.withTrimmedTop (2));
        }
        void step (int d)
        {
            const int n = (int) presets.size();
            const int c = getCurrent ? getCurrent() : 0;
            box.setSelectedId ((c + d + n) % n + 1, juce::sendNotificationSync);
        }
        juce::ComboBox box;
    private:
        const std::vector<tsyn::Preset>& presets;
        juce::TextButton prev { "<" }, next { ">" };
        juce::Label tip;
    };

    //==========================================================================
    // Lock-free scope buffer written by the audio thread
    struct ScopeBuffer
    {
        static constexpr int kSize = 2048;
        std::array<float, kSize> data {};
        std::atomic<int> writePos { 0 };
        void push (const float* L, const float* R, int n) noexcept
        {
            int w = writePos.load (std::memory_order_relaxed);
            for (int i = 0; i < n; ++i) { data[(size_t) w] = 0.5f * (L[i] + R[i]); w = (w + 1) & (kSize - 1); }
            writePos.store (w, std::memory_order_release);
        }
    };

    class Scope : public juce::Component, public juce::SettableTooltipClient
    {
    public:
        explicit Scope (ScopeBuffer& b, juce::Colour c) : buf (b), colour (c) { setTooltip ("Output waveform"); }
        void refresh() { repaint(); }
        void paint (juce::Graphics& g) override
        {
            auto r = getLocalBounds().toFloat();
            g.setColour (juce::Colours::black.withAlpha (0.6f)); g.fillRoundedRectangle (r, 6.0f);
            g.setColour (colour.withAlpha (0.06f));
            for (int k = 1; k < 8; ++k) g.drawVerticalLine ((int) (r.getX() + r.getWidth() * (float) k / 8.0f), r.getY() + 2, r.getBottom() - 2);
            g.setColour (Col::line.withAlpha (0.6f)); g.drawHorizontalLine ((int) r.getCentreY(), r.getX(), r.getRight());
            // trigger on a rising zero crossing so the wave stands still
            const int w = buf.writePos.load (std::memory_order_acquire);
            const int N = 512;
            int start = (w - N - 600 + ScopeBuffer::kSize) & (ScopeBuffer::kSize - 1);
            for (int k = 0; k < 600; ++k)
            {
                const int i0 = (start + k) & (ScopeBuffer::kSize - 1), i1 = (i0 + 1) & (ScopeBuffer::kSize - 1);
                if (buf.data[(size_t) i0] <= 0.0f && buf.data[(size_t) i1] > 0.0f) { start = i1; break; }
            }
            float peak = 0.05f;
            for (int k = 0; k < N; ++k) peak = juce::jmax (peak, std::abs (buf.data[(size_t) ((start + k) & (ScopeBuffer::kSize - 1))]));
            juce::Path p;
            for (int k = 0; k < N; ++k)
            {
                const float v = buf.data[(size_t) ((start + k) & (ScopeBuffer::kSize - 1))] / peak;
                const float x = r.getX() + r.getWidth() * (float) k / (float) (N - 1);
                const float y = r.getCentreY() - v * r.getHeight() * 0.42f;
                if (k == 0) p.startNewSubPath (x, y); else p.lineTo (x, y);
            }
            neon::strokeGlow (g, p, colour, 1.4f);
            g.setColour (Col::line); g.drawRoundedRectangle (r.reduced (0.5f), 6.0f, 1.0f);
        }
    private:
        ScopeBuffer& buf;
        juce::Colour colour;
    };

    //==========================================================================
    // Every synth control, in three rows of sections.
    // Every synth control, on tabbed pages so only a few big dials show at a time:
    //   MAIN (optional): the dials you reach for most  |  OSC  |  FILTER + ENV  |  MOD + PITCH  |  FX + CHARACTER
    // ownTabs = false: the editor draws the tabs itself (Mister Arp's single tab row) and calls setPage().
    class SynthPanel : public juce::Component
    {
    public:
        explicit SynthPanel (APVTS& s, bool ownTabs = true, bool withMain = false, juce::Colour accent = Col::pink)
            : state (s), hasMain (withMain),
              wave1 (s, "osc1_wave", "Oscillator 1 waveform. SuperSaw = 7 detuned saws (trance/EDM), FM = bell/metallic, Fold = wavefolded sine."),
              wave2 (s, "osc2_wave", "Oscillator 2 waveform."),
              fmRatio (s, "fm_ratio", "FM modulator ratio (for FM waveforms). 2:1 = bright, 3:1 = hollow, 7:1 = bell."),
              subWave (s, "sub_wave", "Sub oscillator shape (one octave below)."),
              fltType (s, "flt_type", "Filter: LP 24 = classic fat ladder, LP 12 = softer, Band = thin/nasal, High = removes lows."),
              lfoShape (s, "lfo_shape", "LFO waveform. S&H = random steps."),
              lfoSync (s, "lfo_sync", "Free = use the RATE knob. A note value locks the LFO to the song tempo."),
              mode (s, "voice_mode", "Poly = chords. Mono = one note, retriggers. Legato = one note, glides between overlapping notes without retriggering (classic lead)."),
              driveType (s, "drive_type", "Distortion after the voices (2x oversampled): Soft (warm), Hard (aggressive), Fold (metallic), Crush (bit-crusher), Tube (asymmetric, thick), Rectify (adds the octave up, raw), Fuzz (near-square, wall of grit)."),
              delayTime (s, "delay_time", "Delay time as a note value at the song tempo (D = dotted, T = triplet)."),
              golden (s, "golden", "GOLDEN RATIO", Col::amber,
                      "Sweetens the sound with the golden ratio (phi = 1.618, the Fibonacci ratio): each unison copy sits 1/phi as far "
                      "out as the next, so the stack shimmers instead of swooshing in a regular phasing cycle; the outer copies are "
                      "tapered; and a gentle EQ softens the harsh band at 2.6 kHz and adds a little air at 11 kHz.")
        {
            auto k = [&s, this] (const char* id, const char* cap, juce::Colour c, const char* tip)
            { knobs.push_back (std::make_unique<Knob> (s, id, cap, c, tip)); addChildComponent (*knobs.back()); return knobs.back().get(); };

            for (int o = 1; o <= 2; ++o)
            {
                const juce::String p = "osc" + juce::String (o) + "_";
                const auto c = o == 1 ? Col::pink : Col::violet;
                auto& row = o == 1 ? osc1.ks : osc2.ks;
                row.push_back (k ((p + "oct").toRawUTF8(), "OCT", c, "Octave up/down."));
                row.push_back (k ((p + "semi").toRawUTF8(), "SEMI", c, "Transpose in semitones (+7 = a fifth, +12 = an octave)."));
                row.push_back (k ((p + "fine").toRawUTF8(), "FINE", c, "Fine tune in cents. A few cents against the other oscillator = thick and wide."));
                row.push_back (k ((p + "shape").toRawUTF8(), "SHAPE", c, "Pulse: width. SuperSaw: side saws vs centre. FM: brightness (index). Fold: fold amount."));
                row.push_back (k ((p + "unison").toRawUTF8(), "UNISON", c, "Stacked copies per note (1-7). SuperSaw always uses 7."));
                row.push_back (k ((p + "detune").toRawUTF8(), "DETUNE", c, "How far the unison copies are spread in pitch."));
                row.push_back (k ((p + "level").toRawUTF8(), "LEVEL", c, "Oscillator volume."));
            }
            extra.ks.push_back (k ("sub_level", "SUB", Col::cyan, "Sub oscillator one octave down: weight under the lead."));
            extra.ks.push_back (k ("noise", "NOISE", Col::cyan, "White noise: breath and air."));
            extra.ks.push_back (k ("spread", "SPREAD", Col::cyan, "Stereo width of the unison copies."));

            filter.ks.push_back (k ("cutoff", "CUTOFF", Col::amber, "Filter cutoff frequency."));
            filter.ks.push_back (k ("reso", "RESO", Col::amber, "Resonance: emphasis at the cutoff. High = squelchy/acid."));
            filter.ks.push_back (k ("flt_env", "ENV AMT", Col::amber, "How much the filter envelope opens (+) or closes (-) the filter."));
            filter.ks.push_back (k ("flt_key", "KEY", Col::amber, "Key tracking: higher notes open the filter more."));
            filter.ks.push_back (k ("flt_drive", "DRIVE", Col::amber, "Overdrives the filter input (warm to gritty)."));
            fenv.ks.push_back (k ("flt_a", "A", Col::amber, "Filter envelope attack."));
            fenv.ks.push_back (k ("flt_d", "D", Col::amber, "Filter envelope decay. Short = plucky, long = sweeping."));
            fenv.ks.push_back (k ("flt_s", "S", Col::amber, "Filter envelope sustain level."));
            fenv.ks.push_back (k ("flt_r", "R", Col::amber, "Filter envelope release."));
            aenv.ks.push_back (k ("amp_a", "A", Col::green, "Volume attack. Short = punchy, long = swelling."));
            aenv.ks.push_back (k ("amp_d", "D", Col::green, "Volume decay."));
            aenv.ks.push_back (k ("amp_s", "S", Col::green, "Volume sustain level while the key is held."));
            aenv.ks.push_back (k ("amp_r", "R", Col::green, "Volume release after the key is let go."));

            lfo.ks.push_back (k ("lfo_rate", "RATE", Col::cyan, "LFO speed (when SYNC is Free)."));
            lfo.ks.push_back (k ("lfo_pitch", "VIBRATO", Col::cyan, "LFO to pitch (up to a semitone). The mod wheel adds vibrato too."));
            lfo.ks.push_back (k ("lfo_cutoff", "> FILTER", Col::cyan, "LFO to filter cutoff: wobble and sweeps."));
            lfo.ks.push_back (k ("lfo_amp", "> VOLUME", Col::cyan, "LFO to volume: tremolo / gating."));
            lfo.ks.push_back (k ("lfo_shapemod", "> SHAPE", Col::cyan, "LFO to oscillator SHAPE: PWM, moving supersaws, evolving FM."));
            lfo.ks.push_back (k ("lfo_delay", "DELAY", Col::cyan, "Time before the LFO fades in on each new note: vibrato that arrives late, like a singer."));
            voice.ks.push_back (k ("glide", "GLIDE", Col::pink, "Portamento time between notes."));
            voice.ks.push_back (k ("bend_range", "BEND", Col::pink, "Pitch-bend range in semitones."));
            voice.ks.push_back (k ("vel_sens", "VELOCITY", Col::pink, "How much key velocity changes the volume."));
            fx.ks.push_back (k ("drive", "DRIVE", Col::violet, "Distortion amount (choose the type above)."));
            fx.ks.push_back (k ("chorus", "CHORUS", Col::violet, "Chorus: wider, shimmering."));
            fx.ks.push_back (k ("delay", "DELAY", Col::violet, "Ping-pong delay level."));
            fx.ks.push_back (k ("delay_fb", "FEEDBACK", Col::violet, "Delay repeats."));
            fx.ks.push_back (k ("reverb", "REVERB", Col::violet, "Reverb level."));
            fx.ks.push_back (k ("reverb_size", "SIZE", Col::violet, "Reverb room size."));
            fx.ks.push_back (k ("width", "WIDTH", Col::violet, "Stereo width: 0 = mono, 100% = normal, 200% = extra wide."));
            fx.ks.push_back (k ("volume", "VOLUME", Col::text, "Output volume."));

            pmod.ks.push_back (k ("master_oct", "OCTAVE", Col::green, "Moves the whole synth up or down in octaves (both oscillators and the sub): play a lead as a bass, or a bass up high."));
            pmod.ks.push_back (k ("master_pitch", "PITCH", Col::green, "Transposes the whole synth in semitones: put a preset in the key of your track without moving your notes."));
            pmod.ks.push_back (k ("pitch_env", "PITCH ENV", Col::green, "Pitch jump at the start of each note, falling back to the note: +12..+36 = a zap or laser, -12 = a dive, +24 with a short decay = a kick-like thump."));
            pmod.ks.push_back (k ("pitch_decay", "P DECAY", Col::green, "How fast the pitch envelope falls back. Short = a click of impact, long = a sweep."));
            pmod.ks.push_back (k ("drift", "DRIFT", Col::green, "Analog drift: each note is tuned and filtered a little differently and the pitch wanders slowly, like an old poly synth."));
            pmod.ks.push_back (k ("flt_vel", "VEL>FLT", Col::green, "How much key velocity opens the filter envelope: hit harder for brighter notes."));
            chr.ks.push_back (k ("low_keep", "LOW KEEP", Col::amber, "Keeps the bass below about 150 Hz out of the drive: all the grit on top, a deep clean low end under it."));
            chr.ks.push_back (k ("tone", "TONE", Col::amber, "Tilt after the drive: left = darker and heavier, right = brighter and more cutting."));
            chr.ks.push_back (k ("eq_low", "LOW", Col::amber, "Low shelf at 100 Hz (+-12 dB): weight and depth."));
            chr.ks.push_back (k ("eq_high", "HIGH", Col::amber, "High shelf at 6 kHz (+-12 dB): air and bite."));
            chr.ks.push_back (k ("glue", "GLUE", Col::amber, "Bus compressor with make-up gain: denser, louder, more solid; high settings pump."));
            chr.ks.push_back (k ("punch", "PUNCH", Col::amber, "Transient shaper: lifts the start of every note for more impact (up to +12 dB)."));

            if (hasMain)
            {   // the same parameters as on the other pages, gathered on one page
                mainSound.ks.push_back (k ("cutoff", "CUTOFF", Col::amber, "Filter cutoff: darker or brighter."));
                mainSound.ks.push_back (k ("reso", "RESO", Col::amber, "Resonance: emphasis at the cutoff. High = squelchy/acid."));
                mainSound.ks.push_back (k ("flt_env", "ENV AMT", Col::amber, "How much the filter envelope opens (+) or closes (-) the filter."));
                mainSound.ks.push_back (k ("amp_a", "ATTACK", Col::green, "Volume attack. Short = punchy, long = swelling."));
                mainSound.ks.push_back (k ("amp_r", "RELEASE", Col::green, "Volume release after the key is let go."));
                mainSound.ks.push_back (k ("glide", "GLIDE", Col::pink, "Portamento time between notes."));
                mainOut.ks.push_back (k ("drive", "DRIVE", Col::violet, "Distortion amount (the type is on the FX + CHARACTER page)."));
                mainOut.ks.push_back (k ("chorus", "CHORUS", Col::violet, "Chorus: wider, shimmering."));
                mainOut.ks.push_back (k ("delay", "DELAY", Col::violet, "Ping-pong delay level."));
                mainOut.ks.push_back (k ("reverb", "REVERB", Col::violet, "Reverb level."));
                mainOut.ks.push_back (k ("width", "WIDTH", Col::violet, "Stereo width: 0 = mono, 100% = normal, 200% = extra wide."));
                mainOut.ks.push_back (k ("volume", "VOLUME", Col::text, "Output volume."));
            }

            osc1.combos = { { &wave1, 110 } };
            osc2.combos = { { &wave2, 110 }, { &fmRatio, 64 } };
            extra.combos = { { &subWave, 78 } };
            filter.combos = { { &fltType, 82 } };
            lfo.combos = { { &lfoSync, 70 }, { &lfoShape, 82 } };
            voice.combos = { { &mode, 76 } };
            fx.combos = { { &delayTime, 64 }, { &driveType, 76 } };
            for (juce::Component* c : std::initializer_list<juce::Component*> { &wave1, &wave2, &fmRatio, &subWave, &fltType, &lfoShape, &lfoSync, &mode, &driveType, &delayTime })
                addChildComponent (c);
            addChildComponent (golden);

            if (ownTabs)
            {
                for (int i = 0; i < numPages(); ++i)
                {
                    auto* t = tabs.add (new juce::TextButton (pageName (i)));
                    t->setClickingTogglesState (false);
                    t->setColour (juce::TextButton::buttonOnColourId, accent);
                    t->onClick = [this, i] { setPage (i); };
                    addAndMakeVisible (t);
                }
            }
            setPage ((int) state.state.getProperty ("ui_page", 0));
        }

        int numPages() const { return hasMain ? 5 : 4; }
        juce::String pageName (int i) const
        {
            static const char* n[] = { "MAIN", "OSC", "FILTER + ENV", "MOD + PITCH", "FX + CHARACTER" };
            return n[juce::jlimit (0, 4, hasMain ? i : i + 1)];
        }
        int getPage() const { return page; }
        void setPage (int p)
        {
            page = juce::jlimit (0, numPages() - 1, p);
            state.state.setProperty ("ui_page", page, nullptr);   // the editor opens on the page you left it on
            for (int i = 0; i < tabs.size(); ++i) tabs[i]->setToggleState (i == page, juce::dontSendNotification);
            for (auto& kn : knobs) kn->setVisible (false);
            for (juce::Component* c : std::initializer_list<juce::Component*> { &wave1, &wave2, &fmRatio, &subWave, &fltType, &lfoShape, &lfoSync, &mode, &driveType, &delayTime })
                c->setVisible (false);
            for (auto* sec : sectionsOn (page))
            {
                for (auto* kn : sec->ks) kn->setVisible (true);
                for (auto& cb : sec->combos) cb.first->setVisible (true);
            }
            golden.setVisible (goldenSection() != nullptr);
            resized();
            repaint();
        }

        void paint (juce::Graphics& g) override
        {
            for (auto* sec : sectionsOn (page)) paintSection (g, sec->r, sec->title, sec->colour);
        }

        void resized() override
        {
            auto b = getLocalBounds();
            if (! tabs.isEmpty())
            {
                auto row = b.removeFromTop (28);
                for (auto* t : tabs) { t->setBounds (row.removeFromLeft (juce::jmax (96, t->getBestWidthForHeight (28) + 24))); row.removeFromLeft (6); }
                b.removeFromTop (8);
            }
            const int gap = 8;
            const int rowH = (b.getHeight() - gap) / 2;
            auto r1 = b.removeFromTop (rowH); b.removeFromTop (gap);
            auto r2 = b;
            // two rows per page; the numbers share a row out by weight
            auto split = [gap] (juce::Rectangle<int> row, std::initializer_list<std::pair<Section*, int>> parts)
            {
                int total = 0; for (auto& p : parts) total += p.second;
                const int avail = row.getWidth() - gap * ((int) parts.size() - 1);
                int i = 0;
                for (auto& p : parts)
                {
                    const bool last = ++i == (int) parts.size();
                    p.first->r = last ? row : row.removeFromLeft (avail * p.second / total);
                    if (! last) row.removeFromLeft (gap);
                }
            };
            const int pg = hasMain ? page : page + 1;
            switch (pg)
            {
                case 0:  split (r1, { { &mainSound, 1 } }); split (r2, { { &mainOut, 1 } }); break;
                case 1:  split (r1, { { &osc1, 1 } }); split (r2, { { &osc2, 7 }, { &extra, 3 } }); break;
                case 2:  split (r1, { { &filter, 1 } }); split (r2, { { &fenv, 1 }, { &aenv, 1 } }); break;
                case 3:  split (r1, { { &lfo, 6 }, { &voice, 3 } }); split (r2, { { &pmod, 1 } }); break;
                default: split (r1, { { &fx, 1 } }); split (r2, { { &chr, 1 } }); break;
            }
            for (auto* sec : sectionsOn (page))
            {
                int fromRight = 0;
                for (auto& cb : sec->combos)
                {
                    cb.first->setBounds (sec->r.getRight() - 8 - fromRight - cb.second, sec->r.getY() + 5, cb.second, 20);
                    fromRight += cb.second + 6;
                }
                if (sec == goldenSection())
                    golden.setBounds (sec->r.getRight() - 8 - fromRight - 118, sec->r.getY() + 5, 118, 20);
                // big dials, evenly spaced and centred in their section
                auto a = sec->r.reduced (8, 6); a.removeFromTop (24);
                const int n = juce::jmax (1, (int) sec->ks.size());
                const int slot = juce::jmin (a.getWidth() / n, 132);
                auto row = a.withSizeKeepingCentre (slot * n, a.getHeight());
                for (auto* kn : sec->ks)
                    kn->setBounds (row.removeFromLeft (slot).withSizeKeepingCentre (juce::jmin (slot - 6, 104), juce::jmin (a.getHeight(), 128)));
            }
        }

    private:
        struct Section
        {
            juce::String title; juce::Colour colour;
            std::vector<Knob*> ks;
            std::vector<std::pair<juce::ComboBox*, int>> combos;
            juce::Rectangle<int> r;
        };
        // the GOLDEN RATIO switch sits in the CHARACTER header (and on MAIN, in the output header)
        Section* goldenSection()
        {
            for (auto* sec : sectionsOn (page)) if (sec == &chr || sec == &mainOut) return sec;
            return nullptr;
        }
        std::vector<Section*> sectionsOn (int p)
        {
            switch (hasMain ? p : p + 1)
            {
                case 0:  return { &mainSound, &mainOut };
                case 1:  return { &osc1, &osc2, &extra };
                case 2:  return { &filter, &fenv, &aenv };
                case 3:  return { &lfo, &voice, &pmod };
                default: return { &fx, &chr };
            }
        }

        APVTS& state;
        const bool hasMain;
        int page = 0;
        std::vector<std::unique_ptr<Knob>> knobs;
        Section osc1 { "OSC 1", Col::pink }, osc2 { "OSC 2", Col::violet }, extra { "SUB / NOISE", Col::cyan },
                filter { "FILTER", Col::amber }, fenv { "FILTER ENV", Col::amber }, aenv { "AMP ENV", Col::green },
                lfo { "LFO", Col::cyan }, voice { "VOICE", Col::pink }, fx { "FX", Col::violet },
                pmod { "PITCH / ANALOG", Col::green }, chr { "CHARACTER", Col::amber },
                mainSound { "SOUND", Col::amber }, mainOut { "DRIVE, SPACE + OUTPUT", Col::violet };
        Choice wave1, wave2, fmRatio, subWave, fltType, lfoShape, lfoSync, mode, driveType, delayTime;
        Toggle golden;
        juce::OwnedArray<juce::TextButton> tabs;
    };
}

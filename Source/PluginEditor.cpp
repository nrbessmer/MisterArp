/*
  ==============================================================================
    Mister Arp - PluginEditor.cpp
    (c)(p) 2026 Tully EDM Vibe
  ==============================================================================
*/
#include "PluginEditor.h"
#include "TullyLicence.h"
#include "BinaryData.h"

using namespace marpui;
namespace Col = tui::Col;

//============================================================================== StepGrid
namespace
{
    // fixed heights of the rows (the velocity row takes whatever is left)
    constexpr int kRowH[marpui::StepGrid::kRows] = { 26, 0, 20, 20, 22, 20, 30, 22, 18 };
    const char* kRoleShort[8] = { "-", "ARP", "CHD", "BAS", "TOP", "PWR", "OCT", "OPN" };
}

juce::Rectangle<int> StepGrid::cell (int col, int row) const
{
    const int w = (getWidth() - kLabelW) / marp::kMaxSteps;
    int fixed = 0; for (int h : kRowH) fixed += h;
    const int velH = juce::jmax (30, getHeight() - fixed - (kRows - 1) * 4);
    int y = 0;
    for (int r = 0; r < row; ++r) y += (r == RVel ? velH : kRowH[r]) + 4;
    const int h = row == RVel ? velH : kRowH[row];
    return { kLabelW + col * w + 2, y, w - 4, h };
}

int StepGrid::colAt (int x) const
{
    const int w = (getWidth() - kLabelW) / marp::kMaxSteps;
    return juce::jlimit (0, marp::kMaxSteps - 1, (x - kLabelW) / juce::jmax (1, w));
}

int StepGrid::rowAt (int y) const
{
    for (int r = 0; r < kRows; ++r) { auto c = cell (0, r); if (y >= c.getY() - 2 && y < c.getBottom() + 2) return r; }
    return -1;
}

void StepGrid::paint (juce::Graphics& g)
{
    const int used = (int) proc.apvts.getRawParameterValue ("arp_steps")->load();
    const char* labels[kRows] = { "STEP", "VELOCITY", "GATE", "VOICE", "RATCHET", "ROLL", "CHANCE", "NOTE", "TIE" };
    g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
    for (int r = 0; r < kRows; ++r)
    {
        auto c = cell (0, r);
        g.setColour (Col::dim); g.drawText (labels[r], 0, c.getY(), kLabelW - 8, c.getHeight(), juce::Justification::centredRight);
    }
    for (int i = 0; i < marp::kMaxSteps; ++i)
    {
        const auto s = proc.getStep (i);
        const bool inUse = i < used;
        const float alpha = inUse ? 1.0f : 0.28f;
        const bool hot = i == playing && inUse;
        const bool beat = i % 4 == 0;

        // step on/off
        auto c = cell (i, RStep).toFloat();
        g.setColour ((s.on ? (s.tie ? Col::amber : Col::pink) : Col::panelHi).withAlpha (alpha));
        g.fillRoundedRectangle (c, 4.0f);
        if (hot) { g.setColour (Col::cyan); g.drawRoundedRectangle (c.reduced (0.5f), 4.0f, 2.0f); }
        g.setColour ((s.on ? Col::bg : (beat ? Col::text : Col::dim)).withAlpha (alpha));
        g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
        g.drawText (juce::String (i + 1), c, juce::Justification::centred);

        // velocity bar (accents, 90% and up, are drawn brighter: they are the BASS hits of the chunk styles)
        c = cell (i, RVel).toFloat();
        g.setColour (Col::panelHi.withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        if (s.on && ! s.tie)
        {
            auto bar = c.withTrimmedTop (c.getHeight() * (1.0f - s.vel));
            const auto col = s.vel >= 0.9f ? Col::amber : Col::pink;
            g.setGradientFill (juce::ColourGradient (col.withAlpha (alpha), 0, bar.getY(), col.withAlpha (0.35f * alpha), 0, c.getBottom(), false));
            g.fillRoundedRectangle (bar, 3.0f);
        }
        if (hot) { g.setColour (Col::cyan.withAlpha (0.25f)); g.fillRoundedRectangle (c, 3.0f); }

        // gate multiplier
        c = cell (i, RGate).toFloat();
        g.setColour ((s.gate > 0 ? Col::amber.withAlpha (0.22f) : Col::panelHi).withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        g.setColour ((s.gate > 0 ? Col::amber : Col::dim.withAlpha (0.55f)).withAlpha (alpha)); g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
        g.drawText (marp::gateName (s.gate), c, juce::Justification::centred);

        // voicing
        c = cell (i, RRole).toFloat();
        g.setColour ((s.role > 0 ? Col::cyan.withAlpha (0.22f) : Col::panelHi).withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        g.setColour ((s.role > 0 ? Col::cyan : Col::dim.withAlpha (0.55f)).withAlpha (alpha)); g.setFont (juce::FontOptions (10.0f, juce::Font::bold));
        g.drawText (kRoleShort[juce::jlimit (0, 7, s.role)], c, juce::Justification::centred);

        // ratchet
        c = cell (i, RRatchet).toFloat();
        g.setColour (Col::panelHi.withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        g.setColour ((s.ratchet > 1 ? Col::cyan : Col::dim).withAlpha (alpha));
        const float dw = (c.getWidth() - 6) / 4.0f;
        for (int k = 0; k < s.ratchet; ++k) g.fillRoundedRectangle (c.getX() + 3 + k * dw + 1, c.getY() + 5, dw - 2, c.getHeight() - 10, 1.5f);

        // roll (the shape of the ratchet)
        c = cell (i, RRoll).toFloat();
        g.setColour (Col::panelHi.withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        {
            g.setColour ((s.roll > 0 ? Col::violet : Col::dim.withAlpha (0.5f)).withAlpha (alpha));
            const float bw = (c.getWidth() - 10.0f) / 4.0f, base = c.getBottom() - 4.0f, hh = c.getHeight() - 8.0f;
            float x = c.getX() + 5.0f;
            for (int k = 0; k < 4; ++k)
            {
                const float t = (float) k / 3.0f;
                const float amp = s.roll == marp::RollUp ? 0.3f + 0.7f * t : s.roll == marp::RollDown ? 1.0f - 0.7f * t : s.roll == marp::RollAccel ? 0.6f + 0.4f * t : 0.55f;
                const float w2 = s.roll == marp::RollAccel ? bw * (1.0f - 0.55f * t) : bw;
                g.fillRoundedRectangle (x + 0.5f, base - hh * amp, juce::jmax (1.5f, w2 - 1.5f), hh * amp, 1.0f);
                x += s.roll == marp::RollAccel ? bw * (1.0f - 0.5f * t) : bw;
            }
        }

        // probability
        c = cell (i, RProb).toFloat();
        g.setColour (Col::panelHi.withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        g.setColour (Col::violet.withAlpha (alpha * (s.prob < 0.99f ? 1.0f : 0.45f)));
        g.fillRoundedRectangle (c.withTrimmedTop (c.getHeight() * (1.0f - s.prob)), 3.0f);
        g.setColour (Col::text.withAlpha (alpha)); g.setFont (juce::FontOptions (9.5f));
        g.drawText (juce::String (juce::roundToInt (s.prob * 100.0f)), c, juce::Justification::centred);

        // transpose
        c = cell (i, RNote).toFloat();
        g.setColour ((s.trans != 0 ? Col::amber.withAlpha (0.25f) : Col::panelHi).withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        g.setColour ((s.trans != 0 ? Col::amber : Col::dim).withAlpha (alpha)); g.setFont (juce::FontOptions (11.0f, juce::Font::bold));
        g.drawText (s.trans == 0 ? juce::String ("0") : (s.trans > 0 ? "+" : "") + juce::String (s.trans), c, juce::Justification::centred);

        // tie
        c = cell (i, RTie).toFloat();
        g.setColour ((s.tie ? Col::amber : Col::panelHi).withAlpha (alpha)); g.fillRoundedRectangle (c, 3.0f);
        if (s.tie) { g.setColour (Col::bg); g.setFont (juce::FontOptions (10.0f, juce::Font::bold)); g.drawText ("TIE", c, juce::Justification::centred); }
    }
}

void StepGrid::apply (int col, int row, const juce::MouseEvent& e, bool first)
{
    auto s = proc.getStep (col);
    auto c = cell (col, row);
    const float frac = juce::jlimit (0.0f, 1.0f, 1.0f - (float) (e.y - c.getY()) / (float) juce::jmax (1, c.getHeight()));
    const int dir = e.mods.isRightButtonDown() ? -1 : 1;
    switch (row)
    {
        case RStep:   if (first) paintOn = ! s.on; s.on = paintOn; if (s.on) s.tie = false; break;
        case RVel:    s.vel = juce::jmax (0.05f, frac); if (! s.on) { s.on = true; s.tie = false; } break;
        case RGate:   if (first) s.gate = (s.gate + dir + 8) % 8; break;
        case RRole:   if (first) s.role = (s.role + dir + 8) % 8; break;
        case RRatchet: if (first) s.ratchet = e.mods.isRightButtonDown() ? (s.ratchet + 2) % 4 + 1 : s.ratchet % 4 + 1; break;
        case RRoll:   if (first) s.roll = (s.roll + dir + 4) % 4; break;
        case RProb:   s.prob = std::round (frac * 20.0f) / 20.0f; break;
        case RNote:
            if (first) { dragStartTrans = s.trans; dragStartY = e.y; }
            s.trans = juce::jlimit (-12, 12, dragStartTrans + (dragStartY - e.y) / 6);
            break;
        case RTie:    if (first) paintOn = ! s.tie; s.tie = paintOn; if (s.tie) s.on = true; break;
        default: return;
    }
    proc.setStep (col, s);
    repaint();
}

void StepGrid::mouseDown (const juce::MouseEvent& e)
{
    if (e.x < kLabelW) return;
    dragRow = rowAt (e.y);
    if (dragRow >= 0) apply (colAt (e.x), dragRow, e, true);
}

void StepGrid::mouseDrag (const juce::MouseEvent& e)
{
    if (dragRow < 0 || dragRow == RRatchet || dragRow == RGate || dragRow == RRole || dragRow == RRoll) return;
    if (dragRow == RNote) { apply (colAt (e.getMouseDownX()), dragRow, e, false); return; }
    auto row = dragRow;
    apply (colAt (e.x), row, e.withNewPosition (juce::Point<int> (e.x, juce::jlimit (cell (0, row).getY(), cell (0, row).getBottom(), e.y))), false);
}

void StepGrid::mouseDoubleClick (const juce::MouseEvent& e)
{
    const int row = rowAt (e.y); if (row < 0 || e.x < kLabelW) return;
    const int col = colAt (e.x);
    auto s = proc.getStep (col);
    if (row == RNote) s.trans = 0; else if (row == RProb) s.prob = 1.0f; else if (row == RVel) s.vel = 0.75f;
    else if (row == RGate) s.gate = 0; else if (row == RRole) s.role = 0; else if (row == RRoll) s.roll = 0; else return;
    proc.setStep (col, s); repaint();
}

void StepGrid::mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& w)
{
    const int row = rowAt (e.y); if (row != RNote || e.x < kLabelW) return;
    const int col = colAt (e.x);
    auto s = proc.getStep (col);
    s.trans = juce::jlimit (-12, 12, s.trans + (w.deltaY > 0 ? 1 : -1));
    proc.setStep (col, s); repaint();
}

juce::String StepGrid::getTooltip()
{
    const auto m = getMouseXYRelative();
    switch (rowAt (m.y))
    {
        case RStep:    return "Click to switch steps on/off (drag across to paint). The cyan outline shows the step playing.";
        case RVel:     return "Velocity: drag up/down (drag across steps to draw a curve). Double-click resets. 90% and up (gold) counts as an ACCENT: in the CHUNK styles an accent plays the bass.";
        case RGate:    return "Note length for this step, as a multiple of the GATE knob: 1/4 = a tick, 2x-4x = long. Click for the next value, right-click goes back, double-click resets.";
        case RRole:    return "What this step plays: - follows the CHUNK style, ARP = the arp note, CHD = the whole chord, BAS = the lowest note an octave down, TOP = the top note, PWR = power chord, OCT = note + octave below, OPN = open-voiced chord.";
        case RRoll:    return "Shape of the ratchet: even, rising (crescendo), falling (echo) or speeding up (bouncing ball). Needs a RATCHET above 1.";
        case RRatchet: return "Ratchet: click to repeat the note 1-4 times inside the step (right-click goes back).";
        case RProb:    return "Chance the step plays (drag). Lower values make the pattern vary every time. Double-click = 100%.";
        case RNote:    return "Transpose this step: drag up/down or scroll (-12..+12 semitones; with a SCALE it snaps to the scale). Double-click = 0.";
        case RTie:     return "Tie: hold the previous note through this step instead of playing a new one.";
        default:       return {};
    }
}

//============================================================================== PresetHeader
PresetHeader::PresetHeader()
{
    nameButton.setClickingTogglesState (false);
    nameButton.setColour (juce::TextButton::buttonColourId, Col::panelHi);
    nameButton.setColour (juce::TextButton::textColourOffId, Col::text);
    nameButton.setTooltip ("Click to browse the presets by genre, with search and favourites.");
    nameButton.onClick = [this] { if (openBrowser) openBrowser(); };
    browse.setTooltip ("Browse the presets by genre, with search and favourites.");
    browse.setColour (juce::TextButton::buttonColourId, Col::panelHi);
    browse.onClick = [this] { if (openBrowser) openBrowser(); };
    prev.setTooltip ("Previous preset (in the list the chooser is showing)"); next.setTooltip ("Next preset (in the list the chooser is showing)");
    prev.onClick = [this] { step (-1); }; next.onClick = [this] { step (1); };
    star.setTooltip ("Mark this preset as a favourite. Favourites have their own list in the chooser.");
    star.onClick = [this]
    {
        const int c = getCurrent ? getCurrent() : -1;
        if (c >= 0) { MACatalog::Favourites::toggle (MACatalog::entryFor (c).name); shown = -2; sync(); }
    };
    tip.setFont (juce::FontOptions (11.5f)); tip.setColour (juce::Label::textColourId, Col::dim);
    tip.setMinimumHorizontalScale (0.9f);
    for (auto* c : std::initializer_list<juce::Component*> { &prev, &nameButton, &next, &star, &browse, &tip }) addAndMakeVisible (c);
}

void PresetHeader::sync()
{
    if (! getCurrent) return;
    const int c = getCurrent();
    const bool fav = MACatalog::Favourites::isFavourite (MACatalog::entryFor (c).name);
    if (c == shown && fav == shownFav) return;
    shown = c; shownFav = fav;
    const auto& e = MACatalog::entryFor (c);
    nameButton.setButtonText (e.name);
    tip.setText (e.category + "  -  " + e.description, juce::dontSendNotification);
    star.setToggleState (fav, juce::dontSendNotification); star.repaint();
}

void PresetHeader::resized()
{
    auto b = getLocalBounds();
    auto row = b.removeFromTop (26);
    prev.setBounds (row.removeFromLeft (28)); row.removeFromLeft (4);
    browse.setBounds (row.removeFromRight (72)); row.removeFromRight (4);
    star.setBounds (row.removeFromRight (28)); row.removeFromRight (4);
    next.setBounds (row.removeFromRight (28)); row.removeFromRight (4);
    nameButton.setBounds (row);
    tip.setBounds (b.withTrimmedTop (2));
}

void PresetHeader::paint (juce::Graphics&) {}

void PresetHeader::step (int d)
{
    const auto list = MACatalog::filter (MACatalog::lastScope());
    const int cur = getCurrent ? getCurrent() : 0;
    if (list.empty() || ! load) return;
    int at = -1;
    for (size_t i = 0; i < list.size(); ++i) if (list[i] == cur) { at = (int) i; break; }
    int n = (int) list.size();
    int target;
    if (at < 0) target = d > 0 ? list.front() : list.back();   // the loaded preset is not in the list: start at its end
    else target = list[(size_t) ((at + d + n) % n)];
    load (target);
    sync();
}

//============================================================================== DragMidi
void DragMidi::paint (juce::Graphics& g)
{
    auto r = getLocalBounds().toFloat().reduced (1.0f);
    const bool over = isMouseOver();
    g.setColour (over ? Col::cyan.withAlpha (0.25f) : Col::panelHi); g.fillRoundedRectangle (r, 5.0f);
    g.setColour (over ? Col::cyan : Col::line); g.drawRoundedRectangle (r, 5.0f, 1.0f);
    g.setColour (Col::cyan); g.setFont (juce::FontOptions (12.0f, juce::Font::bold));
    g.drawText (juce::String (juce::CharPointer_UTF8 ("\xe2\x87\xa2 DRAG MIDI")), r, juce::Justification::centred);
}

juce::File DragMidi::make (const juce::File& dir)
{
    dir.createDirectory();
    const int bars = 1 << juce::jlimit (0, 3, (int) proc.apvts.getRawParameterValue ("arp_bars")->load());
    juce::String name = "Mister Arp - " + juce::String (marp::presets()[(size_t) juce::jlimit (0, (int) marp::presets().size() - 1, proc.getCurrentPreset())].name)
                      + " - " + juce::String (bars) + (bars == 1 ? " bar" : " bars");
    auto f = dir.getNonexistentChildFile (juce::File::createLegalFileName (name), ".mid", false);
    bool usedDefault = false;
    proc.exportMidi (bars, f, usedDefault);
    if (onStatus) onStatus (usedDefault ? "No chord held yet: exported with C minor. Hold a chord first to use yours."
                                        : "MIDI ready: " + juce::String (bars) + (bars == 1 ? " bar" : " bars") + " of the arp.");
    return f;
}

void DragMidi::mouseDrag (const juce::MouseEvent& e)
{
    if (dragged || e.getDistanceFromDragStart() < 5) return;
    dragged = true;
    auto f = make (juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("MisterArp"));
    juce::DragAndDropContainer::performExternalDragDropOfFiles ({ f.getFullPathName() }, false, this);
}

void DragMidi::mouseUp (const juce::MouseEvent&)
{
    if (dragged) return;
    auto f = make (juce::File::getSpecialLocation (juce::File::userMusicDirectory).getChildFile ("Mister Arp"));
    f.revealToUser();
    if (onStatus) onStatus ("Saved " + f.getFileName() + " in Music/Mister Arp.");
}

//============================================================================== Editor
MisterArpEditor::MisterArpEditor (MisterArpProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      scope (p.scope, Col::cyan),
      arpOn (p.apvts, "arp_on", "ARP ON", Col::cyan, "Arpeggiator on/off. Off = Mister Arp plays like a normal synth."),
      latch (p.apvts, "arp_latch", "LATCH", Col::amber, "Latch: the arp keeps playing after you let go. Play a new chord to replace it."),
      proMaster (p.apvts, "pro_master", "PRO MASTER", Col::green, "PRO MASTER: warmth in the lows, glue and the bass kept in the centre, and every preset at the same loudness. On in a new instance; songs saved before 2.0 open with it off, so they sound as they did."),
      mode (p.apvts, "arp_mode", "Order of the notes: Up, Down, Up/Down, As Played, Random, Chord (all at once), Converge/Diverge, Pinky, Thumb, and the new Stairs (2 forward 1 back), Hop (every other note), Weave (low and high in turns), Roll (overlapping runs of three), Cascade (falling runs), and in 2.1 Thirds, Spiral (from the middle outward), Shuffle (a fixed scramble), Octaves, Pyramid (growing runs), Trill."),
      rate (p.apvts, "arp_rate", "Step length: 1/16 = sixteenth notes, T = triplets, D = dotted."),
      key (p.apvts, "arp_key", "Key for the SCALE quantiser."),
      scale (p.apvts, "arp_scale", "Snaps every note (including per-step transposes) to a scale. Off = no snapping."),
      bars (p.apvts, "arp_bars", "How many bars DRAG MIDI exports."),
      morphBars (p.apvts, "morph_bars", "MORPH: how long one morph takes, locked to the song. Off = the sound stays as set."),
      morphCurve (p.apvts, "morph_curve", "Sweep: there and back. Ramp: builds, then snaps back. Steps: four states per cycle. Random: a new state every bar."),
      chunkStyle (p.apvts, "arp_chunk", "CHUNK style: how the steps are voiced. Chord Hits = the whole chord every step. Bass + Chords / Bass + Arp = accent steps (gold velocity bars, 90% and up) play the bass, the others the chord or the arp. Power Hits, Octave Bounce, Offbeat Skank, Open Hits. A step's VOICE row overrides it."),
      voicing (p.apvts, "arp_voicing", "How a chord hit is spread: Close (as played), Drop 2 (second note from the top an octave down), Spread (every other note an octave up), Shell (root, third, seventh only) or Rolling (a different inversion on every hit). Works on chord hits."),
      octOrder (p.apvts, "arp_octmode", "How the octaves are arranged when OCTAVES is 2 or more: Stack (one octave after another), Per Note (each note through its octaves), Rotate (the octave shifts from note to note) or Pedal (the lowest note between all the others)."),
      flipDir (p.apvts, "arp_flip", "Reverses the direction of the arp every 1, 2 or 4 bars, so a run climbs for a while and then falls."),
      pumpRate (p.apvts, "pump_rate", "How often the PUMP ducks the sound: every beat (1/4), 8th or 16th."),
      pumpCurve (p.apvts, "pump_curve", "How fast the sound comes back after each duck: Snap (quick), Pump, Breathe (slow, big)."),
      grid (p), dragMidi (p), panel (p.apvts, false),
      keyboard (p.keyboardState, juce::MidiKeyboardComponent::horizontalKeyboard)
{
    lnf.setAccent (Col::cyan);
    setLookAndFeel (&lnf);
    logo = juce::ImageCache::getFromMemory (BinaryData::TullyLogo_png, BinaryData::TullyLogo_pngSize);

    presetBar.getCurrent = [this] { return proc.getCurrentPreset(); };
    presetBar.load = [this] (int i) { proc.loadPreset (i); grid.repaint(); };
    presetBar.openBrowser = [this] { openBrowser (true); };
    presetBar.sync();

    browser.currentPreset = [this] { return proc.getCurrentPreset(); };
    browser.onPick = [this] (int i) { proc.loadPreset (i); grid.repaint(); presetBar.sync(); };
    browser.onClose = [this] { openBrowser (false); };
    browser.onScopeChanged = [this] { presetBar.sync(); };

    auto k = [this] (const char* id, const char* cap, juce::Colour c, const char* tip)
    { knobs.push_back (std::make_unique<tui::Knob> (proc.apvts, id, cap, c, tip)); addAndMakeVisible (*knobs.back()); return knobs.back().get(); };
    oct = k ("arp_oct", "OCTAVES", Col::cyan, "How many octaves the arp climbs (1-4).");
    gate = k ("arp_gate", "GATE", Col::cyan, "Note length as a share of a step. Over 100% overlaps notes (slides in Legato mode). Short = chunky.");
    swing = k ("arp_swing", "SWING", Col::cyan, "Pushes every second step later for a shuffle groove.");
    numSteps = k ("arp_steps", "STEPS", Col::cyan, "Pattern length (1-16). Odd lengths drift against the bar (polymeter).");
    velKeys = k ("arp_velkeys", "KEY VEL", Col::amber, "0% = step velocities only. 100% = how hard you play scales them too.");
    bpm = k ("arp_bpm", "TEMPO", Col::amber, "Tempo used when there is no host tempo (standalone app). In a DAW the arp follows the song.");
    quick.push_back (k ("cutoff", "CUTOFF", Col::pink, "Filter cutoff."));
    quick.push_back (k ("reso", "RESO", Col::pink, "Filter resonance."));
    quick.push_back (k ("flt_env", "ENV AMT", Col::pink, "Filter envelope amount: how plucky the notes are."));
    quick.push_back (k ("amp_d", "DECAY", Col::pink, "Note decay."));
    quick.push_back (k ("amp_r", "RELEASE", Col::pink, "Note release."));
    quick.push_back (k ("delay", "DELAY", Col::violet, "Ping-pong delay."));
    quick.push_back (k ("reverb", "REVERB", Col::violet, "Reverb."));
    quick.push_back (k ("volume", "VOLUME", Col::text, "Output volume."));
    morphKnobs.push_back (k ("morph_cut", "FILTER", Col::amber, "How far MORPH moves the filter: right opens it (up to 4 octaves), left closes it."));
    morphKnobs.push_back (k ("morph_reso", "RESO", Col::amber, "How far MORPH moves the resonance."));
    morphKnobs.push_back (k ("morph_shape", "SHAPE", Col::amber, "How far MORPH moves the oscillator shape (pulse width, FM index, fold)."));
    morphKnobs.push_back (k ("morph_env", "ENV", Col::amber, "How far MORPH moves the filter envelope: pluckier or smoother notes."));
    morphKnobs.push_back (k ("morph_drive", "DRIVE", Col::amber, "Drive added at the top of the morph."));
    morphKnobs.push_back (k ("morph_fx", "SPACE", Col::amber, "Delay and reverb added at the top of the morph."));
    chunkKnobs.push_back (k ("arp_strum", "STRUM", Col::cyan, "Spreads each chord hit from the lowest note to the highest over up to half a step: a guitar-style strum."));
    chunkKnobs.push_back (k ("arp_accent", "ACCENT", Col::cyan, "Widens the gap between loud and soft steps: more bite on the accents, ghost notes stay ghostly."));
    chunkKnobs.push_back (k ("arp_human", "HUMAN", Col::cyan, "A little laid-back timing and velocity wobble, so it feels played, not programmed."));
    chunkKnobs.push_back (k ("arp_stutter", "STUTTER", Col::pink, "Chance that a step turns into a 2-4 note echo-stutter. Random every time."));
    chunkKnobs.push_back (k ("arp_jump", "OCT JUMP", Col::pink, "Chance that a note jumps an octave up or down: bubbling, restless lines."));
    chunkKnobs.push_back (k ("arp_euclid", "EUCLID", Col::pink, "Spreads this many hits evenly over the pattern (thins out the steps). Off = the pattern as drawn."));
    chunkKnobs.push_back (k ("arp_rotate", "ROTATE", Col::pink, "Turns the EUCLID rhythm: the same hits, starting from another step."));
    pumpKnobs.push_back (k ("pump_depth", "PUMP", Col::amber, "A tempo-locked dip after every beat, like sidechain compression: the sound breathes with the kick."));
    pumpKnobs.push_back (k ("vowel_mix", "VOWEL", Col::violet, "Formant filter that makes the sound talk (A E I O U). 0 = off."));
    pumpKnobs.push_back (k ("vowel_pos", "A-E-I-O-U", Col::violet, "Which vowel: left A, then E, I, O, right U."));
    pumpKnobs.push_back (k ("vowel_scan", "SCAN", Col::violet, "Moves the vowel back and forth over two bars of the song."));
    varyKnobs.push_back (k ("arp_mutate", "EVOLVE", Col::pink, "The note order slowly rearranges itself while it plays: the line drifts away from where it began. Play a new chord to start over."));
    addAndMakeVisible (morphBars); addAndMakeVisible (morphCurve);

    {   // one row of tabs: the arp, the chunk, the morph, then the synth's pages
        static const char* names[numPages] = { "ARP", "CHUNK", "VARY", "MORPH", "OSC", "FILTER", "MOD", "FX" };
        static const char* tips[numPages] = { "Arpeggiator: pattern, steps, scale, quick sound and drag-out MIDI.",
                                              "CHUNK: bass + chord patterns, strum, accents, stutter, euclid, pump and vowel.",
                                              "VARY: chord voicings, octave order, direction flip and an arp that evolves.",
                                              "MORPH: the sound drifts over the bars, locked to the song.",
                                              "Oscillators 1 and 2, sub and noise.",
                                              "Filter, filter envelope and volume envelope.",
                                              "LFO, voice, pitch envelope and analog drift.",
                                              "Drive, chorus, delay, reverb, output and character (low keep, tone, EQ, glue, punch)." };
        for (int i = 0; i < numPages; ++i)
        {
            auto* t = pageTabs.add (new juce::TextButton (names[i]));
            t->setClickingTogglesState (false);
            t->setColour (juce::TextButton::buttonOnColourId, i == 1 ? Col::amber : i == 2 ? Col::cyan : Col::pink);
            t->setTooltip (tips[i]);
            t->onClick = [this, i] { showPage (i); };
            addAndMakeVisible (t);
        }
    }

    status.setJustificationType (juce::Justification::centredRight);
    status.setFont (juce::FontOptions (11.5f)); status.setColour (juce::Label::textColourId, Col::dim);
    status.setText ("Hold a chord to start the arp. Drag MIDI exports it to your DAW.", juce::dontSendNotification);
    dragMidi.onStatus = [this] (const juce::String& s) { status.setText (s, juce::dontSendNotification); };
    tempoLabel.setFont (juce::FontOptions (11.0f, juce::Font::bold)); tempoLabel.setColour (juce::Label::textColourId, Col::amber);
    tempoLabel.setJustificationType (juce::Justification::centredRight);

    keyboard.setAvailableRange (24, 108); keyboard.setLowestVisibleKey (24); keyboard.setScrollButtonsVisible (false);
    keyboard.setColour (juce::MidiKeyboardComponent::whiteNoteColourId, juce::Colour (0xffd9e1ea));
    keyboard.setColour (juce::MidiKeyboardComponent::blackNoteColourId, juce::Colour (0xff13171d));
    keyboard.setColour (juce::MidiKeyboardComponent::keySeparatorLineColourId, juce::Colour (0xff2a323d));
    keyboard.setColour (juce::MidiKeyboardComponent::keyDownOverlayColourId, Col::cyan);
    keyboard.setColour (juce::MidiKeyboardComponent::mouseOverKeyOverlayColourId, Col::pink.withAlpha (0.35f));
    keyboard.setColour (juce::MidiKeyboardComponent::shadowColourId, juce::Colours::transparentBlack);

    for (juce::Component* c : std::initializer_list<juce::Component*> { &presetBar, &scope, &arpOn, &latch, &proMaster, &mode, &rate, &key, &scale,
                                                                          &bars, &chunkStyle, &pumpRate, &pumpCurve, &voicing, &octOrder, &flipDir, &grid, &dragMidi, &status, &tempoLabel, &panel, &keyboard })
        addAndMakeVisible (c);
    addChildComponent (browser);

    setSize (1160, 800);
    showPage (juce::jlimit (0, numPages - 1, (int) proc.apvts.state.getProperty ("ui_arp_page", 0)));
    startTimerHz (30);

    tully::addActivation (*this);   // activation screen until this Mac is licensed
}

MisterArpEditor::~MisterArpEditor() { stopTimer(); setLookAndFeel (nullptr); }

void MisterArpEditor::openBrowser (bool open)
{
    if (open) { browser.setBounds (getLocalBounds()); browser.open(); }
    else { browser.setVisible (false); presetBar.sync(); }
}

void MisterArpEditor::showPage (int p)
{
    page = juce::jlimit (0, numPages - 1, p);
    proc.apvts.state.setProperty ("ui_arp_page", page, nullptr);   // the editor opens on the page you left it on
    for (int i = 0; i < pageTabs.size(); ++i) pageTabs[i]->setToggleState (i == page, juce::dontSendNotification);
    const bool a = page == 0, c = page == 1, v = page == 2, m = page == 3;
    for (juce::Component* w : std::initializer_list<juce::Component*> { &mode, &rate, &key, &scale }) w->setVisible (a);
    for (juce::Component* w : std::initializer_list<juce::Component*> { &morphBars, &morphCurve }) w->setVisible (m);
    for (juce::Component* w : std::initializer_list<juce::Component*> { &chunkStyle, &pumpRate, &pumpCurve }) w->setVisible (c);
    for (juce::Component* w : std::initializer_list<juce::Component*> { &voicing, &octOrder, &flipDir }) w->setVisible (v);
    for (auto& kn : knobs)
    {
        const bool isMorph = std::find (morphKnobs.begin(), morphKnobs.end(), kn.get()) != morphKnobs.end();
        const bool isChunk = std::find (chunkKnobs.begin(), chunkKnobs.end(), kn.get()) != chunkKnobs.end()
                          || std::find (pumpKnobs.begin(), pumpKnobs.end(), kn.get()) != pumpKnobs.end();
        const bool isVary = std::find (varyKnobs.begin(), varyKnobs.end(), kn.get()) != varyKnobs.end();
        kn->setVisible (isMorph ? m : isChunk ? c : isVary ? v : a);
    }
    grid.setVisible (a || c || v || m); status.setVisible (a || c || v || m);
    panel.setVisible (page >= 4);
    if (page >= 4) panel.setPage (page - 4);
    resized();
    repaint();
}

void MisterArpEditor::timerCallback()
{
    if (page == 3 && std::abs (proc.morphNow.load() - shownMorph) > 0.005f) { shownMorph = proc.morphNow.load(); repaint (rMorphBar.expanded (4, 20)); }
    scope.refresh();
    presetBar.sync();
    const bool on = proc.apvts.getRawParameterValue ("arp_on")->load() > 0.5f;
    grid.setPlayingStep (on ? proc.arp.currentStep.load() : -1);
    const juce::String t = juce::String (juce::roundToInt (proc.tempo.load())) + " BPM" + (proc.hostTempo.load() ? "  (from your DAW)" : "  (TEMPO knob)");
    if (tempoLabel.getText() != t) tempoLabel.setText (t, juce::dontSendNotification);
    if (page <= 3) grid.repaint();
}

void MisterArpEditor::paint (juce::Graphics& g)
{
    neon::paintBackdrop (g, getLocalBounds(), Col::cyan, backdrop);
    tui::paintHeader (g, logo, "MISTER ARP", "chunky arpeggiator synth + drag-out MIDI", Col::cyan, getWidth(), presetBar.getX() - 10);
    if (page == 0)
    {
        tui::paintSection (g, rPattern, "PATTERN", Col::cyan);
        tui::paintSection (g, rScale, "SCALE + TEMPO", Col::amber);
        tui::paintSection (g, rQuick, "QUICK SOUND", Col::pink);
        tui::paintSection (g, rGrid, "STEPS", Col::pink);
    }
    else if (page == 1)
    {
        tui::paintSection (g, rStyle, "CHUNK STYLE", Col::cyan);
        tui::paintSection (g, rGen, "GENERATE", Col::pink);
        tui::paintSection (g, rPump, "PUMP + VOWEL", Col::amber);
        tui::paintSection (g, rGrid, "STEPS", Col::pink);
        g.setColour (Col::dim); g.setFont (neon::font (10.5f, "Demi Bold"));
        g.drawText ("RATE", pumpRate.getX(), pumpRate.getY() - 13, pumpRate.getWidth(), 12, juce::Justification::centredLeft);
        g.drawText ("CURVE", pumpCurve.getX(), pumpCurve.getY() - 13, pumpCurve.getWidth(), 12, juce::Justification::centredLeft);
        g.drawText ("STYLE", chunkStyle.getX(), chunkStyle.getY() - 13, chunkStyle.getWidth(), 12, juce::Justification::centredLeft);
    }
    else if (page == 2)
    {
        tui::paintSection (g, rVoice, "VOICING + OCTAVES", Col::cyan);
        tui::paintSection (g, rEvolve, "EVOLVE + FLIP", Col::pink);
        tui::paintSection (g, rVaryInfo, "MORE VARIETY", Col::amber);
        tui::paintSection (g, rGrid, "STEPS", Col::pink);
        g.setColour (Col::dim); g.setFont (neon::font (10.5f, "Demi Bold"));
        g.drawText ("CHORD VOICING", voicing.getX(), voicing.getY() - 13, voicing.getWidth(), 12, juce::Justification::centredLeft);
        g.drawText ("OCTAVE ORDER", octOrder.getX(), octOrder.getY() - 13, octOrder.getWidth(), 12, juce::Justification::centredLeft);
        g.drawText ("DIRECTION FLIP", flipDir.getX(), flipDir.getY() - 13, flipDir.getWidth(), 12, juce::Justification::centredLeft);
        g.setColour (Col::text.withAlpha (0.8f)); g.setFont (neon::font (11.5f, "Regular"));
        g.drawFittedText ("22 arp modes on the ARP page (6 new in 2.1: Thirds, Spiral, Shuffle, Octaves, Pyramid, Trill).\n"
                          "VOICING reshapes chord hits, OCTAVE ORDER rearranges a 2-4 octave run, FLIP reverses the run every few bars, "
                          "EVOLVE lets the order drift. Combine them with CHUNK, EUCLID and OCT JUMP.",
                          rVaryInfo.reduced (14, 30), juce::Justification::topLeft, 6);
    }
    else if (page == 3)
    {
        tui::paintSection (g, rMorph, "MORPH  -  the sound drifts over the bars", Col::amber);
        tui::paintSection (g, rGrid, "STEPS", Col::pink);
        {   // where the morph is now
            auto bar = rMorphBar.toFloat();
            g.setColour (neon::Pal::night0); g.fillRoundedRectangle (bar, 3.0f);
            const float m = proc.morphNow.load();
            if (m >= 0.0f)
            {
                g.setColour (neon::Pal::orange); g.fillRoundedRectangle (bar.withWidth (juce::jmax (4.0f, bar.getWidth() * m)), 3.0f);
            }
            g.setColour (Col::dim); g.setFont (neon::font (10.0f, "Demi Bold"));
            g.drawText (m >= 0.0f ? "MORPH " + juce::String (juce::roundToInt (m * 100.0f)) + "%" : juce::String ("MORPH OFF"),
                        rMorphBar.translated (0, -15).withHeight (14), juce::Justification::left);
        }
    }
    tui::paintFooter (g, getLocalBounds().removeFromBottom (18).reduced (12, 0));
}

void MisterArpEditor::resized()
{
    browser.setBounds (getLocalBounds());
    auto b = getLocalBounds().reduced (12);
    b.removeFromBottom (12);
    auto header = b.removeFromTop (60);
    scope.setBounds (header.removeFromRight (150).reduced (0, 4));
    header.removeFromRight (12);
    presetBar.setBounds (header.removeFromRight (470).withTrimmedTop (2));
    b.removeFromTop (6);

    // tab row
    rTop = b.removeFromTop (28);
    {
        auto r = rTop;
        for (auto* t : pageTabs) { t->setBounds (r.removeFromLeft (juce::jmax (60, t->getBestWidthForHeight (28) + 20))); r.removeFromLeft (4); }
        r.removeFromLeft (8);
        arpOn.setBounds (r.removeFromLeft (78)); r.removeFromLeft (4);
        latch.setBounds (r.removeFromLeft (70)); r.removeFromLeft (4);
        proMaster.setBounds (r.removeFromLeft (104)); r.removeFromLeft (12);
        dragMidi.setBounds (r.removeFromRight (120)); r.removeFromRight (4);
        bars.setBounds (r.removeFromRight (82).reduced (0, 2)); r.removeFromRight (10);
        tempoLabel.setBounds (r.removeFromRight (juce::jmin (190, r.getWidth())));
    }
    b.removeFromTop (8);
    keyboard.setBounds (b.removeFromBottom (64));
    keyboard.setKeyWidth ((float) keyboard.getWidth() / 50.0f);
    b.removeFromBottom (8);

    panel.setBounds (b);

    // ARP page: pattern, scale + tempo, quick sound, then the steps
    auto top = b.withHeight (128);
    rArpGrid = b.withTrimmedTop (128 + 8);
    // CHUNK page: style, generate, pump + vowel, then the steps
    rChunkGrid = b.withTrimmedTop (150 + 8);
    // MORPH page: the morph, then the steps
    rMorph = b.withHeight (150);
    rMorphGrid = b.withTrimmedTop (150 + 8);
    rGrid = page == 3 ? rMorphGrid : (page == 1 || page == 2) ? rChunkGrid : rArpGrid;
    {
        auto a = rMorph.reduced (8, 6); a.removeFromTop (24);
        auto combos = a.removeFromLeft (130).withSizeKeepingCentre (130, 60);
        morphBars.setBounds (combos.removeFromTop (26).reduced (0, 1)); combos.removeFromTop (8);
        morphCurve.setBounds (combos.removeFromTop (26).reduced (0, 1));
        a.removeFromLeft (8);
        rMorphBar = a.removeFromRight (220).withSizeKeepingCentre (200, 10).translated (0, 8);
        a.removeFromRight (8);
        const int w = a.getWidth() / (int) morphKnobs.size();
        for (auto* kn : morphKnobs) kn->setBounds (a.removeFromLeft (w).withSizeKeepingCentre (juce::jmin (w - 6, 100), a.getHeight()));
    }
    {   // VARY page
        auto strip = b.withHeight (150);
        rVoice = strip.removeFromLeft (390); strip.removeFromLeft (8);
        rEvolve = strip.removeFromLeft (330); strip.removeFromLeft (8);
        rVaryInfo = strip;
        auto a = rVoice.reduced (8, 4); a.removeFromTop (24);
        auto cb = a.removeFromLeft (170).withSizeKeepingCentre (170, 78);
        voicing.setBounds (cb.removeFromTop (28)); cb.removeFromTop (22); octOrder.setBounds (cb.removeFromTop (28));
        auto e = rEvolve.reduced (8, 4); e.removeFromTop (24);
        varyKnobs[0]->setBounds (e.removeFromLeft (110));
        flipDir.setBounds (e.removeFromLeft (150).withSizeKeepingCentre (150, 28).translated (0, 6));
    }
    {   // CHUNK page
        auto strip = b.withHeight (150);
        rStyle = strip.removeFromLeft (390); strip.removeFromLeft (8);
        rGen = strip.removeFromLeft (330); strip.removeFromLeft (8);
        rPump = strip;
        auto a = rStyle.reduced (8, 4); a.removeFromTop (24);
        chunkStyle.setBounds (a.removeFromLeft (132).withSizeKeepingCentre (132, 26).translated (0, -10)); a.removeFromLeft (6);
        const int w = a.getWidth() / 3;
        for (int i = 0; i < 3; ++i) chunkKnobs[(size_t) i]->setBounds (a.removeFromLeft (w));
        auto g2 = rGen.reduced (6, 4); g2.removeFromTop (24);
        const int w2 = g2.getWidth() / 4;
        for (int i = 3; i < 7; ++i) chunkKnobs[(size_t) i]->setBounds (g2.removeFromLeft (w2));
        auto pr = rPump.reduced (6, 4); pr.removeFromTop (24);
        auto left = pr.removeFromLeft (150);
        pumpKnobs[0]->setBounds (left.removeFromLeft (80));
        auto cb = left.withSizeKeepingCentre (64, 70);
        pumpRate.setBounds (cb.removeFromTop (28)); cb.removeFromTop (14); pumpCurve.setBounds (cb.removeFromTop (28));
        pr.removeFromLeft (4);
        const int w3 = pr.getWidth() / 3;
        for (int i = 1; i < 4; ++i) pumpKnobs[(size_t) i]->setBounds (pr.removeFromLeft (w3));
    }
    rPattern = top.removeFromLeft (430); top.removeFromLeft (8);
    rScale = top.removeFromLeft (250); top.removeFromLeft (8);
    rQuick = top;
    {
        auto a = rPattern.reduced (8, 4); a.removeFromTop (24);
        auto combos = a.removeFromLeft (120);
        mode.setBounds (combos.removeFromTop (26).reduced (0, 1)); combos.removeFromTop (8);
        rate.setBounds (combos.removeFromTop (26).reduced (0, 1));
        a.removeFromLeft (8);
        const int w = a.getWidth() / 4;
        for (auto* kn : { oct, gate, swing, numSteps }) kn->setBounds (a.removeFromLeft (w));
    }
    {
        auto a = rScale.reduced (8, 4); a.removeFromTop (24);
        auto combos = a.removeFromLeft (110);
        key.setBounds (combos.removeFromTop (26).reduced (0, 1)); combos.removeFromTop (8);
        scale.setBounds (combos.removeFromTop (26).reduced (0, 1));
        a.removeFromLeft (6);
        const int w = a.getWidth() / 2;
        velKeys->setBounds (a.removeFromLeft (w)); bpm->setBounds (a);
    }
    {
        auto a = rQuick.reduced (6, 4); a.removeFromTop (24);
        const int w = a.getWidth() / (int) quick.size();
        for (auto* kn : quick) kn->setBounds (a.removeFromLeft (w));
    }
    grid.setBounds (rGrid.reduced (10, 8).withTrimmedTop (22));
    status.setBounds (rGrid.getX() + 90, rGrid.getY() + 4, rGrid.getWidth() - 100, 18);   // in the STEPS title bar
}

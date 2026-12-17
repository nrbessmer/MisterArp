// TullyLicence.h (v2) - purchase activation for Tully EDM Vibe plugins and apps.
//
// The first time a product opens it asks for the email address AND the name the buyer paid with. The licence service
// (tully-licence.nrbessmer.workers.dev) checks Stripe for a paid, not refunded purchase of THIS product by that buyer,
// allows 3 computers per purchase, and returns a licence signed with Ed25519, tied to this computer (its hardware id,
// hashed) and kept in a private file:
//   ~/Library/Application Support/Tully EDM Vibe/Licences/<product>.lic        (Windows: %APPDATA%\...)
// The licence is a 60-day lease. It works offline; within 20 days of its end the product renews it quietly in the
// background while its window is open (one small request, nothing typed), and it keeps working 30 more days with no
// internet at all. If the
// purchase was refunded the renewal is refused and the product stops with a clear message. Licences made by the first
// version of this file (permanent, no lease) stay valid, and are upgraded to leases in the background.
// A purchase of one product never licenses another: the product name is inside what is signed and is compared with the
// product this binary is built as. Nothing here writes an email address or name to a log.
//
// Use: in the processor constructor   tully::licence ("Bass Professor");
//      at the top of processBlock     if (! tully::licence().ok()) { ...silence or pass through...; return; }
//      at the end of the editor ctor  tully::addActivation (*this);
// Apps that stay usable without a licence: define TULLY_FORCE_UNLICENSED (adds a "Not now" button, drops the audio helper).
// (c)(p) 2026 Tully EDM Vibe - info@tullyedmvibe.com
#pragma once
#include <thread>
#include <atomic>
#include <memory>
#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>
#include <juce_gui_basics/juce_gui_basics.h>
#ifndef TULLY_FORCE_UNLICENSED   // the plug-ins need it for their test-harness check; the apps do not
 #include <juce_audio_processors/juce_audio_processors.h>
#endif
#include "TweetNaclVerify.h"
#include "TullyLicenceCore.h"

#ifndef TULLY_BUY_URL
 #define TULLY_BUY_URL "https://www.tullyedmvibe.com/"
#endif

namespace tully
{
#ifdef TULLY_TEST_LICENCE_SERVER   // test builds only: a local stand-in for the service
static constexpr const char* kLicenceServer = TULLY_TEST_LICENCE_SERVER;
#else
static constexpr const char* kLicenceServer = "https://tully-licence.nrbessmer.workers.dev";   // + /activate, /renew
#endif
static constexpr const char* kLicencePublicKey = "21d360f184f6005de4da7753767c06cfe56f3991e6013b458689462bcb3fd1da";
static constexpr const char* kSupportEmail = "info@tullyedmvibe.com";
#ifdef TULLY_TEST_LICENCE_SERVER   // test builds only: the stand-in server makes its own signing key
inline std::string& testPublicKey() { static std::string k = kLicencePublicKey; return k; }
inline const char* publicKey() { return testPublicKey().c_str(); }
#else
inline const char* publicKey() { return kLicencePublicKey; }
#endif

class Licence
{
public:
    explicit Licence (const juce::String& productName) : product (productName)
    {
        // The plugin's own test programs link the processor directly (no AU/VST3/standalone wrapper):
        // they run without a licence. Every shipped build has a wrapper and is checked.
       #if ! defined (TULLY_FORCE_UNLICENSED) && ! defined (TULLY_NO_PLUGIN_WRAPPER_CHECK)
        testHarness = juce::PluginHostType::jucePlugInClientCurrentWrapperType == juce::AudioProcessor::wrapperType_Undefined;
       #endif
       #if defined (TULLY_QA_UNLOCK) && TULLY_QA_UNLOCK
        // internal QA builds only (cmake -DCMAKE_CXX_FLAGS=-DTULLY_QA_UNLOCK=1, in build-qa/): no activation needed so the
        // test host can exercise the real AU/VST3. The marker lets the release scripts refuse to ship such a binary.
        static volatile const char* qaMarker = "TULLY-QA-UNLOCKED-NOT-FOR-RELEASE";
        testHarness = qaMarker != nullptr;
       #endif
        check();   // no network here: a plug-in is also created by scanners and validators that have no GUI
    }

    // The service requests run on their own threads. They are joined here, so the plugin binary
    // can never be unloaded while one is still running its code.
    ~Licence()
    {
        alive->store (false);
        if (worker.joinable()) worker.join();
        if (renewer.joinable()) renewer.join();
    }

    bool ok() const noexcept { return testHarness || valid.load (std::memory_order_relaxed); }
    const juce::String& productName() const noexcept { return product; }
    juce::String licensedEmail() const { const juce::ScopedLock sl (lock); return email; }
    // Why the product is not licensed right now (empty when it simply was never activated): shown on the activation screen.
    juce::String note() const { const juce::ScopedLock sl (lock); return noteText; }

    // This computer, as the licence service sees it: a hash of the hardware UUID (never the UUID itself).
    static juce::String machineId()
    {
       #ifdef TULLY_TEST_MACHINE
        return TULLY_TEST_MACHINE;   // test builds only
       #endif
        auto id = juce::SystemStats::getUniqueDeviceID();
        if (id.isEmpty()) id = juce::SystemStats::getComputerName() + juce::SystemStats::getLogonName();
        const auto in = ("TEV-machine|" + id).toStdString();
        std::vector<unsigned char> h (64);
        tnacl::crypto_hash (h.data(), (const unsigned char*) in.data(), (unsigned long long) in.size());
        return juce::String::toHexString (h.data(), 16, 0);   // 32 hex characters
    }

    juce::File file() const
    {
       #ifdef TULLY_TEST_LICENCE_DIR   // test builds only: never touch the real licence file
        return juce::File (TULLY_TEST_LICENCE_DIR).getChildFile (product + ".lic");
       #else
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                   .getChildFile ("Application Support/Tully EDM Vibe/Licences").getChildFile (product + ".lic");
       #endif
    }

    // Reads and verifies the licence file. Safe to call from the message thread at any time.
    bool check()
    {
        core::Lic l;
        const bool parsed = parse (juce::JSON::parse (file().loadFileAsString()), l);
        const auto st = parsed ? core::evaluate (l, product.toStdString(), machineId().toStdString(), publicKey(), core::todayUtcDays())
                               : core::Status::Invalid;
        juce::String n;
        if (st == core::Status::Expired)   n = "This licence needs to go online once to renew. Connect to the internet and open " + product + " again, or activate below.";
        if (st == core::Status::ClockBack) n = "This computer's clock is set earlier than the date this licence was issued. Correct the date and time, then open " + product + " again.";
        {
            const juce::ScopedLock sl (lock);
            if (! revokedNote.isEmpty() && ! core::usable (st)) n = revokedNote;
            email = core::usable (st) ? juce::String (l.email) : juce::String();
            noteText = n;
        }
        valid.store (core::usable (st));
        return core::usable (st);
    }

    // Asks the licence service. done (ok, message) is called on the message thread.
    void activate (const juce::String& buyerEmail, const juce::String& buyerName, std::function<void (bool, juce::String)> done)
    {
        auto* self = this;
        auto token = alive;
        const auto prod = product, mid = machineId(), mail = buyerEmail.trim(), nm = buyerName.trim();
        if (worker.joinable()) worker.join();   // a finished earlier request (the button is disabled while one runs)
        worker = std::thread ([self, token, prod, mid, mail, nm, done]
        {
            juce::DynamicObject::Ptr req (new juce::DynamicObject());
            req->setProperty ("email", mail); req->setProperty ("name", nm); req->setProperty ("product", prod);
            req->setProperty ("machine", mid); req->setProperty ("proto", 2);
            const auto reply = post ("/activate", juce::var (req.get()), 20000);
            bool good = false; juce::String msg;
            if (reply.isVoid())
                msg = "Could not reach the licence server. Check the internet connection and try again.";
            else if ((bool) reply.getProperty ("ok", false))
            {
                core::Lic l;
                if (self->parse (reply.getProperty ("licence", {}), l)
                    && core::evaluate (l, prod.toStdString(), mid.toStdString(), publicKey(), core::todayUtcDays()) == core::Status::Valid)
                {
                    good = self->save (reply.getProperty ("licence", {}));
                    msg = good ? "Activated for " + juce::String (l.email) + ". Thank you!" : "Could not save the licence file in " + self->file().getParentDirectory().getFullPathName();
                }
                else msg = "The licence did not check out. Please write to " + juce::String (kSupportEmail) + ".";
            }
            else msg = reply.getProperty ("error", "Activation failed.").toString();
            if (! token->load()) return;
            juce::MessageManager::callAsync ([self, token, good, msg, done]
            {
                if (! token->load()) return;
                if (good) { { const juce::ScopedLock sl (self->lock); self->revokedNote = {}; } self->check(); }
                if (done) done (good && self->ok(), msg);
            });
        });
    }

    // A lease close to its end is renewed in the background; a permanent licence from the first version is upgraded to a lease.
    // No internet: nothing changes (the lease and its grace period carry on). Refused (refund, dispute, revoked): the licence
    // file is removed and the product stops, saying why. Called from the editor (LicenceWatcher / the activation screen), never
    // from the constructor: scanners and validators create plug-ins without a GUI, and a network thread there crashed one.
    // Must be called on the message thread. Does nothing when no renewal is due or one is already running.
    void requestRenewal()
    {
        if (testHarness || renewing.load()) return;
        const auto stored = juce::JSON::parse (file().loadFileAsString());
        core::Lic l;
        if (! parse (stored, l)) return;
        const auto now = core::todayUtcDays();
        const auto st = core::evaluate (l, product.toStdString(), machineId().toStdString(), publicKey(), now);
        if (st == core::Status::Invalid || st == core::Status::ClockBack) return;
        const bool lease = l.v == 2 && core::renewalDue (l, now);
        const bool upgrade = l.v == 1;
        if (! lease && ! upgrade) return;
        if (renewer.joinable()) renewer.join();   // the previous attempt has finished
        renewing.store (true);
        auto* self = this; auto token = alive;
        const auto prod = product, mid = machineId(), mail = juce::String (l.email);
        renewer = std::thread ([self, token, prod, mid, mail, stored, upgrade]
        {
            juce::var reply;
            juce::DynamicObject::Ptr req (new juce::DynamicObject());
            if (upgrade)
            {
                req->setProperty ("email", mail); req->setProperty ("product", prod); req->setProperty ("machine", mid); req->setProperty ("proto", 2);
                reply = post ("/activate", juce::var (req.get()), 6000);
            }
            else
            {
                req->setProperty ("licence", stored); req->setProperty ("machine", mid);
                reply = post ("/renew", juce::var (req.get()), 6000);
            }
            if (token->load() && reply.isObject())
            {
                if ((bool) reply.getProperty ("ok", false))
                {
                    core::Lic n;
                    if (self->parse (reply.getProperty ("licence", {}), n)
                        && core::evaluate (n, prod.toStdString(), mid.toStdString(), publicKey(), core::todayUtcDays()) == core::Status::Valid)
                    {
                        self->save (reply.getProperty ("licence", {}));
                        self->check();
                    }
                }
                else
                {
                    const auto code = reply.getProperty ("code", {}).toString();
                    if (code == "revoked" || code == "refunded")   // the purchase is no longer good: stop, and say why
                    {
                        self->file().deleteFile();
                        { const juce::ScopedLock sl (self->lock); self->revokedNote = reply.getProperty ("error", "This licence has ended.").toString(); }
                        self->check();
                    }
                    // any other answer (server busy, name needed, rate limit): keep the licence we have
                }
            }
            self->renewing.store (false);
        });
    }

private:
    // The licence file as the core sees it.
    static bool parse (const juce::var& v, core::Lic& l)
    {
        if (! v.isObject()) return false;
        l.v = (int) v.getProperty ("v", 1);
        l.product = v.getProperty ("product", {}).toString().toStdString();
        l.email   = v.getProperty ("email", {}).toString().toStdString();
        l.machine = v.getProperty ("machine", {}).toString().toStdString();
        l.issued  = v.getProperty ("issued", {}).toString().toStdString();
        l.until   = v.getProperty ("until", {}).toString().toStdString();
        l.sig     = v.getProperty ("sig", {}).toString().toStdString();
        return true;
    }

    bool save (const juce::var& lic) const
    {
        const auto f = file();
        f.getParentDirectory().createDirectory();
        return f.replaceWithText (juce::JSON::toString (lic, true));
    }

    // One small JSON request. Void when the server could not be reached; otherwise the parsed answer (also for 4xx/5xx answers).
    static juce::var post (const char* path, const juce::var& body, int timeoutMs)
    {
        int status = 0;
        const auto opts = juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inPostData)
                              .withExtraHeaders ("Content-Type: application/json")
                              .withConnectionTimeoutMs (timeoutMs).withStatusCode (&status);
        juce::String text;
        if (auto in = juce::URL (juce::String (kLicenceServer) + path).withPOSTData (juce::JSON::toString (body, true)).createInputStream (opts))
            text = in->readEntireStreamAsString();
        return text.isEmpty() ? juce::var() : juce::JSON::parse (text);
    }

    const juce::String product;
    std::thread worker, renewer;
    std::shared_ptr<std::atomic<bool>> alive { std::make_shared<std::atomic<bool>> (true) };
    bool testHarness = false;
    std::atomic<bool> valid { false }, renewing { false };
    mutable juce::CriticalSection lock;
    juce::String email, noteText, revokedNote;
};

// One licence per binary: the first call names the product (do it in the processor constructor).
inline Licence& licence (const char* productName = nullptr)
{
    static Licence l (productName != nullptr ? productName : "");
    return l;
}

//==============================================================================
// Covers the editor until the product is activated.
class ActivationOverlay : public juce::Component, private juce::ComponentListener, private juce::Timer
{
public:
    explicit ActivationOverlay (juce::Component& editor) : parent (editor)
    {
        // the licence is still filed under the name the product is sold as
        const auto sold = licence().productName();
        const auto prod = sold == "Ancient Voices" ? juce::String ("MultiVox") : sold;
        title.setText ("Activate " + prod, juce::dontSendNotification);
        title.setFont (juce::FontOptions (24.0f, juce::Font::bold));
        title.setJustificationType (juce::Justification::centred);
        info.setText ("Type the email address and the name you bought " + prod + (prod != sold ? " (or " + sold + ")" : juce::String())
                      + " with, as on your receipt. They are checked once against the payment records for " + prod + ", then it works offline on this computer"
                      + " (up to 3 computers per purchase, Mac or Windows).", juce::dontSendNotification);
        info.setJustificationType (juce::Justification::centred);
        info.setFont (juce::FontOptions (14.0f));
        emailBox.setTextToShowWhenEmpty ("you@example.com", juce::Colours::grey);
        emailBox.setFont (juce::FontOptions (17.0f));
        nameBox.setTextToShowWhenEmpty ("Your name, as on the receipt", juce::Colours::grey);
        nameBox.setFont (juce::FontOptions (17.0f));
        emailBox.onReturnKey = [this] { nameBox.grabKeyboardFocus(); };
        nameBox.onReturnKey = [this] { go(); };
        button.onClick = [this] { go(); };
        status.setJustificationType (juce::Justification::centred);
        status.setFont (juce::FontOptions (14.0f));
        buy.setButtonText ("Buy " + prod + " at tullyedmvibe.com");
        buy.setURL (juce::URL (TULLY_BUY_URL));
        help.setText ("Help: " + juce::String (kSupportEmail) + "   -   Tully EDM Vibe", juce::dontSendNotification);
        help.setJustificationType (juce::Justification::centred);
        help.setFont (juce::FontOptions (12.0f));
        for (auto* l : { &title, &info, &status, &help }) { l->setColour (juce::Label::textColourId, juce::Colours::white); addAndMakeVisible (l); }
        help.setColour (juce::Label::textColourId, juce::Colour (0xff9ba7b6));          // slate look (Nov 2026)
        button.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff4c8ad6));
        for (auto* b : { &emailBox, &nameBox })
        {
            b->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff10151c));
            b->setColour (juce::TextEditor::outlineColourId, juce::Colour (0xff46536a));
        }
        if (licence().note().isNotEmpty())   // why this product stopped (renewal needed, refund, clock): say it first
        {
            status.setColour (juce::Label::textColourId, juce::Colour (0xffffb454));
            status.setText (licence().note(), juce::dontSendNotification);
        }
        addAndMakeVisible (emailBox); addAndMakeVisible (nameBox); addAndMakeVisible (button); addAndMakeVisible (buy);
       #ifdef TULLY_FORCE_UNLICENSED   // the apps: "Not now" closes this screen (what is free stays usable)
        later.onClick = [this] { juce::Component::SafePointer<ActivationOverlay> safe (this); juce::MessageManager::callAsync ([safe] { if (safe != nullptr) delete safe.getComponent(); }); };
        addAndMakeVisible (later);
       #endif
        setAlwaysOnTop (true);
        setWantsKeyboardFocus (true);
        parent.addComponentListener (this);
        parent.addAndMakeVisible (this);
        setBounds (parent.getLocalBounds());
        toFront (false);
        // a licence that only needs renewing renews itself now (this window is open, so the internet is probably there)
        licence().requestRenewal();
        startTimerHz (1);
    }
    ~ActivationOverlay() override { parent.removeComponentListener (this); }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (juce::Colour (0xe61d242e));
        g.setColour (juce::Colour (0xff232c38)); g.fillRoundedRectangle (card.toFloat(), 10.0f);
        g.setColour (juce::Colours::white.withAlpha (0.12f)); g.drawRoundedRectangle (card.toFloat().reduced (0.5f), 10.0f, 1.0f);
    }
    void resized() override
    {
        const int w = juce::jmin (getWidth() - 24, 540), h = juce::jmin (getHeight() - 24, 392);
        card = getLocalBounds().withSizeKeepingCentre (w, h);
        auto r = card.reduced (20, 14);
        title.setBounds (r.removeFromTop (34));
        info.setBounds (r.removeFromTop (74));
        emailBox.setBounds (r.removeFromTop (34)); r.removeFromTop (6);
        auto row = r.removeFromTop (34);
        button.setBounds (row.removeFromRight (110)); row.removeFromRight (8);
        nameBox.setBounds (row);
        r.removeFromTop (6);
        status.setBounds (r.removeFromTop (44));
        help.setBounds (r.removeFromBottom (18));
        buy.setBounds (r.removeFromBottom (26));
       #ifdef TULLY_FORCE_UNLICENSED
        later.setBounds (r.removeFromBottom (30).withSizeKeepingCentre (120, 28)); r.removeFromBottom (4);
       #endif
    }

private:
    void go()
    {
        const auto e = emailBox.getText().trim(), n = nameBox.getText().trim();
        if (! core::looksLikeEmail (e.toStdString())) { say ("Please type the email address you bought with.", false); return; }
        if (n.length() < 2) { say ("Please type your name as it appears on your receipt.", false); return; }
        button.setEnabled (false); emailBox.setEnabled (false); nameBox.setEnabled (false);
        say ("Checking your purchase...", true);
        juce::Component::SafePointer<ActivationOverlay> safe (this);
        licence().activate (e, n, [safe] (bool good, juce::String msg)
        {
            if (safe == nullptr) return;
            safe->say (msg, good);
            safe->button.setEnabled (true); safe->emailBox.setEnabled (true); safe->nameBox.setEnabled (true);
            if (good) juce::Timer::callAfterDelay (1200, [safe] { if (safe != nullptr) delete safe.getComponent(); });
        });
    }
    void say (const juce::String& t, bool good)
    {
        status.setColour (juce::Label::textColourId, good ? juce::Colour (0xff4ade80) : juce::Colour (0xffff7aa2));
        status.setText (t, juce::dontSendNotification);
    }
    void timerCallback() override
    {
        if (! licence().ok()) { licence().requestRenewal(); return; }   // not yet: (re)try a due renewal, quietly
        stopTimer();
        juce::Component::SafePointer<ActivationOverlay> safe (this);
        juce::MessageManager::callAsync ([safe] { if (safe != nullptr) delete safe.getComponent(); });
    }
    void componentMovedOrResized (juce::Component&, bool, bool) override { setBounds (parent.getLocalBounds()); }
    void componentBeingDeleted (juce::Component&) override { delete this; }

    juce::Component& parent;
    juce::Rectangle<int> card;
    juce::Label title, info, status, help;
    juce::TextEditor emailBox, nameBox;
    juce::TextButton button { "Activate" }, later { "Not now" };
    juce::HyperlinkButton buy;
};

// Shows the activation screen over the editor when this computer has no (valid) licence. A small watcher keeps looking:
// if a refund ends the licence while the window is open, the screen appears and says why. Both belong to the editor.
class LicenceWatcher : public juce::Component, private juce::Timer, private juce::ComponentListener
{
public:
    explicit LicenceWatcher (juce::Component& editor) : parent (editor)
    {
        setSize (0, 0); setInterceptsMouseClicks (false, false);
        parent.addChildComponent (this);
        parent.addComponentListener (this);
        startTimer (5000);
    }
    ~LicenceWatcher() override { parent.removeComponentListener (this); }
private:
    void timerCallback() override
    {
        if (! asked) { asked = true; licence().requestRenewal(); }   // quietly renews a lease that is near its end
        if (licence().ok() || shown != nullptr) return;
        shown = new ActivationOverlay (parent);
    }
    void componentBeingDeleted (juce::Component&) override { stopTimer(); delete this; }
    juce::Component& parent;
    juce::Component::SafePointer<juce::Component> shown;
    bool asked = false;
};

inline void addActivation (juce::Component& editor)
{
    if (! licence().ok() && ! licence().check())
        new ActivationOverlay (editor);   // owned by the editor: deletes itself with it, or once activated
    new LicenceWatcher (editor);
}

#ifndef TULLY_FORCE_UNLICENSED   // audio helper for the plug-ins only
// Before activation a plug-in passes the sound through untouched - but a plug-in that reports latency must delay that
// pass-through by the same amount, or the host (which compensates for the latency) plays the track early.
//   prepareToPlay:            unlicensedDelay.prepare (numChannels, latencySamples);
//   processBlock (unlicensed): unlicensedDelay.process (buffer); return;
class LatencyPassThrough
{
public:
    void prepare (int numChannels, int latencySamples)
    {
        lat = juce::jmax (0, latencySamples);
        buf.setSize (juce::jmax (1, numChannels), lat + 1);
        buf.clear(); pos = 0;
    }
    void process (juce::AudioBuffer<float>& io) noexcept
    {
        if (lat <= 0) return;
        const int n = io.getNumSamples(), nch = juce::jmin (io.getNumChannels(), buf.getNumChannels()), size = buf.getNumSamples();
        for (int c = 0; c < nch; ++c)
        {
            float* d = io.getWritePointer (c); float* r = buf.getWritePointer (c);
            int p = pos;
            for (int i = 0; i < n; ++i) { r[p] = d[i]; p = (p + 1) % size; d[i] = r[p]; }
        }
        pos = (pos + n) % size;
    }
private:
    juce::AudioBuffer<float> buf;
    int lat = 0, pos = 0;
};
#endif

}

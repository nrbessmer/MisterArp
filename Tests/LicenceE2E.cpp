// End-to-end test of TullyLicence.h (v2): the real client code talking to the real worker code (e2e_server.mjs, fake Stripe).
// Everything is made up: alice@example.com bought Mister Arp, cara@example.com bought Bass Professor.
// Built only with -DMA_TESTS=ON; see tests/run_e2e.sh. It uses its own licence folder, never the real one.
#include <cstdio>
#include "../Source/TullyLicence.h"

static int failures = 0, checks = 0;
#define CHECK(c) do { ++checks; if (! (c)) { ++failures; std::printf ("FAIL line %d: %s\n", __LINE__, #c); } } while (0)

static long dayOffset = 0;
static long testNow() { return (long) (std::time (nullptr) / 86400) + dayOffset; }

static bool waitFor (const std::function<bool()>& cond, int ms = 15000)
{
    for (int t = 0; t < ms && ! cond(); t += 50) juce::MessageManager::getInstance()->runDispatchLoopUntil (50);
    return cond();
}
static juce::var ctl (const juce::String& path)
{
    const auto opts = juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inAddress).withConnectionTimeoutMs (5000);
    if (auto in = juce::URL (juce::String (tully::kLicenceServer) + path).createInputStream (opts)) return juce::JSON::parse (in->readEntireStreamAsString());
    return {};
}
static bool activateAndWait (tully::Licence& l, const juce::String& email, const juce::String& name, juce::String& message)
{
    bool done = false, good = false;
    l.activate (email, name, [&] (bool g, juce::String m) { good = g; message = m; done = true; });
    waitFor ([&] { return done; });
    return done && good;
}
static juce::var fileJson (const juce::String& product) { return juce::JSON::parse (juce::File (TULLY_TEST_LICENCE_DIR).getChildFile (product + ".lic")); }

int main()
{
    juce::ScopedJuceInitialiser_GUI init;
    tully::core::testNowHook = &testNow;
    if (auto in = juce::URL (juce::String (tully::kLicenceServer) + "/pubkey").createInputStream (juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inAddress).withConnectionTimeoutMs (5000)))
        tully::testPublicKey() = in->readEntireStreamAsString().toStdString();
    const juce::File dir (TULLY_TEST_LICENCE_DIR);
    dir.deleteRecursively(); dir.createDirectory();
    juce::String msg;

    // nothing activated yet
    { tully::Licence l ("Mister Arp"); CHECK (! l.ok()); CHECK (l.note().isEmpty()); }

    // wrong email, wrong name, and a buyer of ANOTHER product: nothing is licensed, nothing is written
    {
        tully::Licence l ("Mister Arp");
        CHECK (! activateAndWait (l, "nobody@example.com", "Alice Doe", msg) && msg.contains ("could not match"));
        CHECK (! activateAndWait (l, "alice@example.com", "Eve Mallory", msg) && msg.contains ("could not match"));
        CHECK (! activateAndWait (l, "cara@example.com", "Cara Nguyen", msg) && msg.contains ("could not match"));   // bought Bass Professor, not Mister Arp
        CHECK (! l.ok() && ! dir.getChildFile ("Mister Arp.lic").existsAsFile());
    }

    // the right buyer: licensed, written as a lease, and still licensed after a "restart" with no server needed
    {
        tully::Licence l ("Mister Arp");
        const bool okAct = activateAndWait (l, "Alice@Example.com ", "alice  DOE", msg); CHECK (okAct && l.ok() && l.licensedEmail() == "alice@example.com");
        const auto f = fileJson ("Mister Arp");
        CHECK ((int) f.getProperty ("v", 0) == 2 && f.getProperty ("until", {}).toString().isNotEmpty());
    }
    ctl ("/__ctl/offline?on=1");
    { tully::Licence l ("Mister Arp"); CHECK (l.ok()); }                 // offline: works from the file
    ctl ("/__ctl/offline?on=0");

    // that licence is for Mister Arp only
    {
        tully::Licence other ("Bass Professor");
        CHECK (! other.ok());
        CHECK (dir.getChildFile ("Mister Arp.lic").copyFileTo (dir.getChildFile ("Bass Professor.lic")));   // a pirate renames the file
        CHECK (! other.check() && ! other.ok());
        dir.getChildFile ("Bass Professor.lic").deleteFile();
        CHECK (! activateAndWait (other, "alice@example.com", "Alice Doe", msg));                              // and buying Arp does not buy this
        CHECK (! dir.getChildFile ("Bass Professor.lic").existsAsFile());
    }

    // a lease near its end renews itself in the background
    const int renewsBefore = (int) ctl ("/__ctl/stats").getProperty ("renew", 0);
    dayOffset = 45;   // inside the last 20 days of the 60-day lease
    { tully::Licence l ("Mister Arp"); CHECK (l.ok()); l.requestRenewal(); CHECK (waitFor ([&] { return (int) ctl ("/__ctl/stats").getProperty ("renew", 0) > renewsBefore; })); CHECK (l.ok()); }

    // offline: works through the lease, through 14 days of grace, then asks to go online
    ctl ("/__ctl/offline?on=1");
    dayOffset = 65; { tully::Licence l ("Mister Arp"); CHECK (l.ok()); }                                        // 5 days past the lease: grace
    dayOffset = 100; { tully::Licence l ("Mister Arp"); CHECK (! l.ok() && l.note().contains ("online")); }   // past the grace period
    ctl ("/__ctl/offline?on=0");

    // an expired licence is renewed by the activation screen the moment it appears (requestRenewal), no typing
    dayOffset = 100;
    { tully::Licence l ("Mister Arp"); CHECK (! l.ok()); l.requestRenewal(); dayOffset = 0; CHECK (waitFor ([&] { return l.ok(); })); }

    // refund: at the next renewal the licence ends, the file goes, and the note says why
    dayOffset = 0;
    CHECK (dir.getChildFile ("Mister Arp.lic").existsAsFile());
    { tully::Licence l ("Mister Arp"); CHECK (activateAndWait (l, "alice@example.com", "Alice Doe", msg) && l.ok()); }
    ctl ("/__ctl/refund?id=cs_1"); ctl ("/__ctl/expire-cache");
    dayOffset = 45;
    {
        tully::Licence l ("Mister Arp");
        CHECK (l.ok());                                                     // still inside the lease when it starts
        l.requestRenewal();
        CHECK (waitFor ([&] { return ! l.ok(); }));                         // the renewal comes back "refunded": stops
        CHECK (l.note().containsIgnoreCase ("refund") && ! dir.getChildFile ("Mister Arp.lic").existsAsFile());
        CHECK (! activateAndWait (l, "alice@example.com", "Alice Doe", msg) && msg.containsIgnoreCase ("refund"));
    }

    // a permanent licence from the first version: stays valid, and is upgraded to a lease in the background
    dayOffset = 0;
    {
        const auto legacy = ctl ("/__ctl/legacy-licence?email=cara@example.com&product=Bass%20Professor&machine=" + tully::Licence::machineId());
        CHECK ((bool) legacy.getProperty ("ok", false));
        CHECK (dir.getChildFile ("Bass Professor.lic").replaceWithText (juce::JSON::toString (legacy.getProperty ("licence", {}))));
        tully::Licence l ("Bass Professor");
        CHECK (l.ok());
        l.requestRenewal();
        CHECK (waitFor ([&] { return (int) fileJson ("Bass Professor").getProperty ("v", 0) == 2; }));
        CHECK (l.ok() && l.licensedEmail() == "cara@example.com");
    }

    // the activation screen as the buyer sees it (set TULLY_SNAPSHOT_DIR to keep pictures of it)
    if (const auto snap = juce::SystemStats::getEnvironmentVariable ("TULLY_SNAPSHOT_DIR", {}); snap.isNotEmpty())
    {
        for (auto size : { juce::Point<int> (1100, 760), juce::Point<int> (560, 420) })
        {
            dayOffset = 0; dir.deleteRecursively(); dir.createDirectory();
            juce::Component editor; editor.setSize (size.x, size.y);
            tully::licence ("Mister Arp");   // names the product, as the processor does
            tully::addActivation (editor);
            auto img = editor.createComponentSnapshot (editor.getLocalBounds());
            juce::File out (snap + "/activation-" + juce::String (size.x) + ".png");
            juce::PNGImageFormat png; juce::FileOutputStream os (out); os.setPosition (0); os.truncate();
            CHECK (os.openedOk() && png.writeImageToStream (img, os));
        }
    }

    dir.deleteRecursively();
    std::printf ("%d checks, %d failed\n", checks, failures);
    return failures ? 1 : 0;
}

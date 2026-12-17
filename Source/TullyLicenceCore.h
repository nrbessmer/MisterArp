// TullyLicenceCore.h - the part of the Tully licence check that needs no JUCE (so it is tested on its own).
//   * what a licence says and what it is signed over  (TEV1 permanent licences, TEV2 30-day leases)
//   * is the signature good, is it for THIS product on THIS computer, is the lease current, in grace, or over
//   * date arithmetic in UTC days
// A licence for one product can never pass for another: the product name is inside the signed text and is compared
// with the product this binary was built as.
// (c)(p) 2026 Tully EDM Vibe - info@tullyedmvibe.com
#pragma once
#include <ctime>
#include <string>
#include <vector>
#include "TweetNaclVerify.h"

namespace tully { namespace core
{
static constexpr int kRenewWindowDays = 20;   // start renewing this long before the lease ends
static constexpr int kGraceDays       = 30;   // keeps working this long after the lease ends with no internet
static constexpr int kClockSlackDays  = 2;    // a clock further behind than this (vs. the issue date) is not trusted

struct Lic
{
    int v = 0;                                   // 1 = permanent (older plug-ins), 2 = lease
    std::string product, email, machine, issued, until, sig;
};

enum class Status
{
    Valid,       // good; for a lease, not yet over
    Grace,       // lease is over but within the offline grace period: still works, and a renewal is due
    Expired,     // lease and grace are over: needs the internet once
    ClockBack,   // the computer's clock is earlier than the licence's issue date
    Invalid      // not a licence for this product on this computer, or the signature does not check out
};
inline bool usable (Status s) noexcept { return s == Status::Valid || s == Status::Grace; }

inline bool equalsIgnoreCase (const std::string& a, const std::string& b)
{
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
    {
        char x = a[i], y = b[i];
        if (x >= 'A' && x <= 'Z') x = (char) (x + 32);
        if (y >= 'A' && y <= 'Z') y = (char) (y + 32);
        if (x != y) return false;
    }
    return true;
}

inline bool base64Decode (const std::string& s, std::vector<unsigned char>& out)
{
    out.clear();
    unsigned acc = 0; int bits = 0;
    for (char c : s)
    {
        int d;
        if (c >= 'A' && c <= 'Z') d = c - 'A';
        else if (c >= 'a' && c <= 'z') d = c - 'a' + 26;
        else if (c >= '0' && c <= '9') d = c - '0' + 52;
        else if (c == '+') d = 62;
        else if (c == '/') d = 63;
        else if (c == '=') break;
        else return false;
        acc = (acc << 6) | (unsigned) d; bits += 6;
        if (bits >= 8) { bits -= 8; out.push_back ((unsigned char) ((acc >> bits) & 0xff)); }
    }
    return true;
}

inline bool hexDecode (const std::string& s, std::vector<unsigned char>& out)
{
    out.clear();
    if (s.size() % 2) return false;
    auto nib = [] (char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1; };
    for (size_t i = 0; i < s.size(); i += 2)
    {
        const int h = nib (s[i]), l = nib (s[i + 1]);
        if (h < 0 || l < 0) return false;
        out.push_back ((unsigned char) (h * 16 + l));
    }
    return true;
}

// The text the service signed.
inline std::string signedMessage (const Lic& l)
{
    if (l.v == 2) return "TEV2|" + l.product + "|" + l.email + "|" + l.machine + "|" + l.issued + "|" + l.until;
    return "TEV1|" + l.product + "|" + l.email + "|" + l.machine + "|" + l.issued;
}

inline bool signatureOk (const Lic& l, const std::string& publicKeyHex)
{
    if (l.v != 1 && l.v != 2) return false;
    std::vector<unsigned char> sig, pk;
    if (! base64Decode (l.sig, sig) || sig.size() != 64 || ! hexDecode (publicKeyHex, pk) || pk.size() != 32) return false;
    const auto msg = signedMessage (l);
    return tnacl::verify (sig.data(), (const unsigned char*) msg.data(), (unsigned long long) msg.size(), pk.data());
}

// Days since 1970-01-01 for a calendar date (proleptic Gregorian; Howard Hinnant's algorithm).
inline long daysFromCivil (int y, unsigned m, unsigned d) noexcept
{
    y -= m <= 2;
    const long era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = (unsigned) (y - era * 400);
    const unsigned doy = (153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + (long) doe - 719468;
}

// "YYYY-MM-DD" -> days since 1970; false if it is not a date.
inline bool parseIsoDate (const std::string& s, long& days)
{
    if (s.size() != 10 || s[4] != '-' || s[7] != '-') return false;
    for (size_t i : { (size_t) 0, (size_t) 1, (size_t) 2, (size_t) 3, (size_t) 5, (size_t) 6, (size_t) 8, (size_t) 9 }) if (s[i] < '0' || s[i] > '9') return false;
    const int y = std::stoi (s.substr (0, 4)); const unsigned m = (unsigned) std::stoi (s.substr (5, 2)), d = (unsigned) std::stoi (s.substr (8, 2));
    if (m < 1 || m > 12 || d < 1 || d > 31) return false;
    days = daysFromCivil (y, m, d);
    return true;
}

// Tests only: lets a test move "today" (production code never sets it).
inline long (*testNowHook)() = nullptr;
inline long todayUtcDays() noexcept { return testNowHook != nullptr ? testNowHook() : (long) (std::time (nullptr) / 86400); }

// The one decision: may this binary (product, computer) run on this licence today?
inline Status evaluate (const Lic& l, const std::string& product, const std::string& machine, const std::string& publicKeyHex, long nowDays)
{
    if (! equalsIgnoreCase (l.product, product) || l.machine != machine || l.sig.empty() || ! signatureOk (l, publicKeyHex)) return Status::Invalid;
    long issued = 0;
    if (! parseIsoDate (l.issued, issued)) return Status::Invalid;
    if (l.v == 1) return Status::Valid;               // permanent licence from before leases
    long until = 0;
    if (! parseIsoDate (l.until, until) || until < issued) return Status::Invalid;
    if (nowDays < issued - kClockSlackDays) return Status::ClockBack;
    if (nowDays <= until) return Status::Valid;
    if (nowDays <= until + kGraceDays) return Status::Grace;
    return Status::Expired;
}

// A lease asks the service for a fresh one when it is close to ending (or already over).
inline bool renewalDue (const Lic& l, long nowDays)
{
    long until = 0;
    return l.v == 2 && parseIsoDate (l.until, until) && nowDays >= until - kRenewWindowDays;
}

inline bool looksLikeEmail (const std::string& s)
{
    const auto at = s.find ('@');
    if (at == std::string::npos || at == 0 || s.find ('@', at + 1) != std::string::npos || s.find (' ') != std::string::npos) return false;
    const auto dot = s.find ('.', at);
    return dot != std::string::npos && dot > at + 1 && dot + 1 < s.size();
}

}} // namespace tully::core

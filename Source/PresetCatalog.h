#pragma once
#include <juce_core/juce_core.h>
#include <map>
#include <set>
#include <vector>
#include "SynthParams.h"
#include "ArpPresets.h"

// How the presets are organised for the chooser: every preset belongs to a category (its genre, as stored in
// Presets.cpp) and every category belongs to a family (House, Techno, Bass Music ...). The preset list itself
// never changes order - saved projects and the host's program numbers rely on it - this only decides how the
// chooser groups and steps through them.
namespace MACatalog
{
    struct FamilySpec { const char* family; std::vector<const char*> categories; };

    inline const std::vector<FamilySpec>& familySpecs()
    {
        static const std::vector<FamilySpec> f = {
            { "Chunk",                   { "Chunk Stabs", "Chunk Bass", "Chunk Pluck", "Chunk Punch", "Stutter & Chop", "Pump Chords", "Talking Stabs" } },
            { "House & Garage",          { "Deep & Soulful House", "House & Techno", "Garage & 2-Step", "Disco & Funk", "Afro & Organic", "Lo-Fi" } },
            { "Techno & Rave",           { "Warehouse & Rave", "Melodic Techno", "SQ Techno Morphing", "Gritty & Driving", "Deep Impact", "Dub & Minimal" } },
            { "Trance & Psy",            { "Trance", "Psy" } },
            { "Breaks, Bass & Beats",    { "Breaks & DnB", "Trap & Halftime", "Reggaeton & Latin", "Pop & Future Bass" } },
            { "Chords & Stabs",          { "Chords & Stabs", "Voicing Lab" } },
            { "Retro, Ambient & Film",   { "Synthwave & Retro", "Melodic & Ambient", "Cinematic" } },
            { "Experimental",            { "Generative", "Odd Modes", "New Modes", "Evolving Arps", "Experimental" } },
        };
        return f;
    }

    struct Entry
    {
        int index = 0;                       // position in marp::presets() (the number the project/host remembers)
        juce::String name, category, family, description;
        juce::String searchText;             // lower-case name + category + family + description
    };

    struct Category { juce::String family, name; int count = 0; };

    struct Catalog
    {
        std::vector<Entry> ordered;          // every preset in browse order (family, category, original index)
        std::vector<int> positionOf;         // preset index -> position in 'ordered'
        std::vector<juce::String> familyNames;
        std::vector<Category> categories;    // in browse order
    };

    inline const Catalog& catalog()
    {
        static const Catalog c = []
        {
            Catalog cat;
            const auto& all = marp::presets();
            std::vector<Entry> entries;
            for (size_t i = 0; i < all.size(); ++i)
            {
                Entry e;
                e.index = (int) i;
                e.name = juce::String::fromUTF8 (all[i].name);
                e.category = juce::String::fromUTF8 (all[i].category);
                e.description = juce::String::fromUTF8 (all[i].tip);
                e.family = "Other";
                entries.push_back (e);
            }
            // category -> (family rank, category rank)
            std::map<juce::String, std::pair<int, int>> rank;
            std::map<juce::String, juce::String> famOf;
            int fr = 0;
            for (auto& f : familySpecs())
            {
                int cr = 0;
                for (auto* c : f.categories) { rank[c] = { fr, cr++ }; famOf[c] = f.family; }
                ++fr;
            }
            for (auto& e : entries)
            {
                const auto it = famOf.find (e.category);
                if (it != famOf.end()) e.family = it->second;
                e.searchText = (e.name + " " + e.category + " " + e.family + " " + e.description).toLowerCase();
            }
            auto key = [&] (const Entry& e)
            {
                const auto it = rank.find (e.category);
                return it != rank.end() ? it->second : std::make_pair (1000, 0);   // anything unlisted goes last
            };
            std::stable_sort (entries.begin(), entries.end(), [&] (const Entry& a, const Entry& b)
            {
                const auto ka = key (a), kb = key (b);
                if (ka != kb) return ka < kb;
                if (ka.first == 1000 && a.category != b.category) return a.category < b.category;
                return a.index < b.index;
            });
            cat.ordered = entries;
            cat.positionOf.assign (all.size(), 0);
            for (size_t p = 0; p < entries.size(); ++p) cat.positionOf[(size_t) entries[p].index] = (int) p;
            for (auto& e : entries)
            {
                if (cat.familyNames.empty() || cat.familyNames.back() != e.family) cat.familyNames.push_back (e.family);
                if (cat.categories.empty() || cat.categories.back().name != e.category || cat.categories.back().family != e.family)
                    cat.categories.push_back ({ e.family, e.category, 0 });
                ++cat.categories.back().count;
            }
            return cat;
        }();
        return c;
    }

    inline const Entry& entryFor (int presetIndex)
    {
        const auto& c = catalog();
        static const Entry none;
        if (presetIndex < 0 || presetIndex >= (int) c.positionOf.size()) return none;
        return c.ordered[(size_t) c.positionOf[(size_t) presetIndex]];
    }

    //==========================================================================
    // favourites: one preset name per line in the user's application-data folder, shared by every instance
    class Favourites
    {
    public:
        static bool isFavourite (const juce::String& name) { return get().names.count (name) > 0; }
        static int  count()                                  { return (int) get().names.size(); }
        static void toggle (const juce::String& name)
        {
            auto& n = get().names;
            if (n.count (name)) n.erase (name); else n.insert (name);
            get().save();
        }
        static void reload() { get().load(); }
    private:
        std::set<juce::String> names;
        bool loaded = false;

        static Favourites& get() { static Favourites f; if (! f.loaded) f.load(); return f; }
        static juce::File file()
        {
            auto dir = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory);
           #if JUCE_MAC
            dir = dir.getChildFile ("Application Support");
           #endif
            return dir.getChildFile ("Tully EDM Vibe").getChildFile ("Mister Arp").getChildFile ("favourites.txt");
        }
        void load()
        {
            loaded = true;
            names.clear();
            juce::StringArray lines;
            lines.addLines (file().loadFileAsString());
            for (auto& l : lines) if (l.trim().isNotEmpty()) names.insert (l.trim());
        }
        void save() const
        {
            const auto f = file();
            f.getParentDirectory().createDirectory();
            juce::StringArray lines;
            for (auto& n : names) lines.add (n);
            lines.sort (true);
            f.replaceWithText (lines.joinIntoString ("\n") + "\n");
        }
    };

    //==========================================================================
    // what the chooser is showing (and what the header < > buttons step through)
    struct Scope
    {
        juce::String family, category;       // both empty = all presets; family only = a whole family; category = one genre
        bool favouritesOnly = false;
        juce::String search;

        juce::String describe() const
        {
            if (search.isNotEmpty()) return "search \"" + search + "\"";
            if (favouritesOnly) return "favourites";
            if (category.isNotEmpty()) return category;
            if (family.isNotEmpty()) return family;
            return "all presets";
        }
    };

    inline Scope& lastScope() { static Scope s; return s; }

    // preset indexes in browse order that match the scope
    inline std::vector<int> filter (const Scope& s)
    {
        std::vector<int> out;
        juce::StringArray tokens;
        tokens.addTokens (s.search.toLowerCase().trim(), " ", "");
        tokens.removeEmptyStrings();
        for (auto& e : catalog().ordered)
        {
            if (s.favouritesOnly && ! Favourites::isFavourite (e.name)) continue;
            if (tokens.isEmpty())
            {
                if (s.category.isNotEmpty() && e.category != s.category) continue;
                if (s.family.isNotEmpty() && e.family != s.family) continue;
            }
            else
            {
                bool ok = true;
                for (auto& t : tokens) if (! e.searchText.contains (t)) { ok = false; break; }
                if (! ok) continue;
            }
            out.push_back (e.index);
        }
        return out;
    }
}

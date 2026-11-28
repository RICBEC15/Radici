#include "radici/sim/culture.hpp"

#include <algorithm>

namespace radici::sim {

namespace {

struct MemeSeed {
    const char* key;
    MemeKind kind;
    int complexityPct;
    uint32_t helps;
    std::vector<const char*> prerequisites;
};

// Era 1 content table. Later this moves to a data file (docs/eras/era-1-band.md §6.3).
const std::vector<MemeSeed>& era1Memes() {
    static const std::vector<MemeSeed> t = {
        {"tech.sharp_flake", MemeKind::Technique, 15, NeedHunger, {}},
        {"tech.knapping", MemeKind::Technique, 45, NeedHunger | NeedSafety, {"tech.sharp_flake"}},
        {"tech.fire_keeping", MemeKind::Technique, 30, NeedWarmth | NeedSafety, {}},
        {"tech.fire_making", MemeKind::Technique, 60, NeedWarmth | NeedSafety, {"tech.fire_keeping"}},
        {"tech.cooking", MemeKind::Technique, 20, NeedHunger | NeedHealth, {"tech.fire_keeping"}},
        {"tech.hide_clothing", MemeKind::Technique, 40, NeedWarmth, {"tech.knapping"}},
        {"tech.spear", MemeKind::Technique, 35, NeedHunger | NeedSafety, {"tech.knapping"}},
        {"lang.mimicry", MemeKind::Word, 25, NeedBelonging, {}},
        {"lang.proto_words", MemeKind::Word, 40, NeedBelonging, {"lang.mimicry"}},
        {"lang.pointing_grammar", MemeKind::Word, 65, NeedBelonging, {"lang.proto_words"}},
        {"belief.ochre_symbol", MemeKind::Belief, 30, NeedBelonging, {}},
        {"belief.burial", MemeKind::Belief, 35, NeedBelonging, {}},
        {"norm.gift_exchange", MemeKind::Norm, 30, NeedBelonging | NeedHunger, {}},
        {"story.origin", MemeKind::Story, 70, NeedBelonging, {"lang.pointing_grammar", "belief.burial"}},
    };
    return t;
}

}  // namespace

MemeRegistry::MemeRegistry() {
    for (const auto& s : era1Memes()) {
        MemeDef d;
        d.key = s.key;
        d.id = contentId(d.key);
        d.kind = s.kind;
        d.complexity = Fixed::ratio(s.complexityPct, 100);
        d.helps = s.helps;
        for (const char* r : s.prerequisites) d.prerequisites.push_back(contentId(r));
        d.lineageRoot = d.id;
        defs_.push_back(std::move(d));
    }
    reindex();
}

void MemeRegistry::reindex() {
    byId_.clear();
    for (size_t k = 0; k < defs_.size(); ++k) byId_[defs_[k].id] = k;
}

const MemeDef* MemeRegistry::find(MemeId id) const {
    auto it = byId_.find(id);
    return it == byId_.end() ? nullptr : &defs_[it->second];
}

MemeId MemeRegistry::byKey(std::string_view key) const {
    // Content and generated ideas are stored under contentId(key): one hash lookup.
    if (const MemeDef* d = find(contentId(key)); d && d->key == key) return d->id;
    for (const auto& d : defs_)  // variants: rare, slow path
        if (d.key == key) return d.id;
    return kNoMeme;
}

MemeId MemeRegistry::addVariant(MemeDef def) {
    def.id = kVariantBit | nextVariant_++;
    def.runtime = true;
    if (def.parent != kNoMeme) {
        const MemeDef* parent = find(def.parent);
        def.lineageRoot = parent ? parent->lineageRoot : def.parent;
    } else {
        def.lineageRoot = def.id;  // a brand new root (e.g. a taboo born from a shared bad memory)
    }
    byId_[def.id] = defs_.size();
    defs_.push_back(std::move(def));
    return defs_.back().id;
}

MemeId MemeRegistry::addGenerated(MemeDef def) {
    if (def.id == kNoMeme) def.id = contentId(def.key);
    if (find(def.id)) return def.id;  // already invented somewhere
    def.runtime = true;
    def.parent = kNoMeme;
    def.lineageRoot = def.id;
    byId_[def.id] = defs_.size();
    defs_.push_back(std::move(def));
    return defs_.back().id;
}

std::vector<MemeDef> MemeRegistry::runtimeDefs() const {
    std::vector<MemeDef> out;
    for (const auto& d : defs_)
        if (d.runtime) out.push_back(d);
    return out;
}

void MemeRegistry::restoreRuntime(std::vector<MemeDef> defs, uint32_t nextSerial) {
    defs_.erase(std::remove_if(defs_.begin(), defs_.end(), [](const MemeDef& d) { return d.runtime; }), defs_.end());
    for (auto& d : defs) {
        d.runtime = true;
        defs_.push_back(std::move(d));
    }
    nextVariant_ = nextSerial;
    reindex();
}

std::vector<DiscoveryDef> era1Discoveries(const MemeRegistry& memes) {
    auto m = [&](const char* key) { return memes.byKey(key); };
    auto pct = [](int p) { return Fixed::ratio(p, 100); };

    std::vector<DiscoveryDef> d;
    auto add = [&](const char* key, const char* result, uint32_t cond, uint32_t mats, uint32_t need, int needPct,
                   int curPct, int wmPct, std::vector<MemeId> req, uint32_t ppmPerDay) {
        DiscoveryDef x;
        x.key = key;
        x.id = contentId(key);
        x.result = m(result);
        x.conditions = cond;
        x.materialsAny = mats;
        x.needBit = need;
        x.needThreshold = pct(needPct);
        x.minCuriosity = pct(curPct);
        x.minWorkingMemory = pct(wmPct);
        x.prerequisites = std::move(req);
        x.basePpmPerDay = ppmPerDay;
        d.push_back(std::move(x));
    };

    // Base chance in parts per million, per eligible person, per day (balanced with tools/headless.cpp).
    // key                                result                    conditions                       materials               need           need cur  wm   prerequisites                                         ppm/day
    add("disc.sharp_flake.struck",       "tech.sharp_flake",       0,                               MatFlint,               NeedHunger,    30,  55, 30, {},                                                    60);
    add("disc.sharp_flake.obsidian",     "tech.sharp_flake",       0,                               MatObsidian,            NeedHunger,    20,  40, 20, {},                                                    150);
    add("disc.knapping.practice",        "tech.knapping",          0,                               MatFlint | MatObsidian, NeedHunger,    30,  55, 50, {m("tech.sharp_flake")},                               70);
    add("disc.fire_keeping.lightning",   "tech.fire_keeping",      CondNaturalFire,                 MatDryWood,             NeedSafety,    25,  50, 35, {},                                                    500);
    add("disc.fire_keeping.gift",        "tech.fire_keeping",      CondBandFire,                    MatDryWood,             0,             0,   45, 30, {},                                                    12000);
    add("disc.fire_making.friction",     "tech.fire_making",       0,                               MatDryWood,             NeedWarmth,    20,  60, 55, {m("tech.fire_keeping"), m("tech.knapping")},          60);
    add("disc.fire_making.sparks",       "tech.fire_making",       0,                               MatPyrite,              NeedWarmth,    20,  55, 50, {m("tech.fire_keeping"), m("tech.sharp_flake")},       100);
    add("disc.cooking.accident",         "tech.cooking",           CondBandFire,                    MatMeat,                NeedHunger,    25,  40, 20, {m("tech.fire_keeping")},                              1000);
    add("disc.hide_clothing",            "tech.hide_clothing",     CondCold,                        MatHide,                NeedWarmth,    35,  55, 45, {m("tech.knapping")},                                  40);
    add("disc.spear",                    "tech.spear",             0,                               MatStraightWood,        NeedSafety,    30,  55, 45, {m("tech.knapping")},                                  60);
    add("disc.mimicry",                  "lang.mimicry",           0,                               0,                      NeedBelonging, 30,  50, 40, {},                                                    40);
    add("disc.proto_words",              "lang.proto_words",       0,                               0,                      NeedBelonging, 20,  55, 55, {m("lang.mimicry")},                                   20);
    add("disc.pointing_grammar",         "lang.pointing_grammar",  0,                               0,                      0,             0,   55, 60, {m("lang.proto_words")},                               12);
    add("disc.ochre_symbol",             "belief.ochre_symbol",    CondRecentDeath,                 MatOchre,               NeedBelonging, 25,  55, 40, {},                                                    400);
    add("disc.burial",                   "belief.burial",          CondRecentDeath,                 0,                      NeedBelonging, 30,  45, 40, {m("lang.mimicry")},                                   500);
    add("disc.gift_exchange",            "norm.gift_exchange",     CondNeighbourContact,            0,                      NeedBelonging, 20,  40, 30, {},                                                    300);
    add("disc.origin_story",             "story.origin",           CondRecentDeath,                 0,                      0,             0,   55, 60, {m("lang.pointing_grammar"), m("belief.burial")},      300);
    return d;
}

}  // namespace radici::sim

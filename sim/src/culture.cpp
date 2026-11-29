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

// Era 2 content table (docs/eras/era-2-tribes-and-villages.md §6.3).
const std::vector<MemeSeed>& era2Memes() {
    static const std::vector<MemeSeed> t = {
        {"tech.cultivation", MemeKind::Technique, 45, NeedHunger, {}},
        {"tech.herding", MemeKind::Technique, 40, NeedHunger, {}},
        {"tech.pottery", MemeKind::Technique, 40, NeedHunger, {"tech.fire_keeping"}},
        {"tech.granary", MemeKind::Technique, 35, NeedHunger, {"tech.cultivation"}},
        {"tech.weaving", MemeKind::Technique, 50, NeedWarmth, {"tech.hide_clothing"}},
        {"tech.palisade", MemeKind::Technique, 40, NeedSafety, {"tech.knapping"}},
        {"tech.brewing", MemeKind::Technique, 45, NeedBelonging, {"tech.cultivation", "tech.pottery"}},
        {"tech.copper", MemeKind::Technique, 75, NeedSafety, {"tech.pottery", "tech.fire_making"}},
        {"tech.horse_taming", MemeKind::Technique, 60, NeedSafety, {"tech.herding"}},
        {"tech.boiled_water", MemeKind::Technique, 30, NeedHealth, {"tech.pottery"}},
        {"tech.tally_sticks", MemeKind::Technique, 50, NeedHunger, {"tech.cultivation"}},
        {"norm.property", MemeKind::Norm, 35, NeedHunger, {"tech.cultivation"}},
        {"norm.shared_fields", MemeKind::Norm, 40, NeedBelonging, {"tech.cultivation"}},
        {"norm.chiefdom", MemeKind::Norm, 35, NeedSafety, {}},
        {"norm.council", MemeKind::Norm, 50, NeedBelonging, {"lang.pointing_grammar"}},
        {"norm.raiding", MemeKind::Norm, 25, NeedHunger, {}},
        {"norm.peace_offering", MemeKind::Norm, 40, NeedSafety, {"norm.gift_exchange"}},
        {"belief.planting_festival", MemeKind::Belief, 45, NeedBelonging, {"tech.cultivation", "belief.burial"}},
        {"belief.sacred_place", MemeKind::Belief, 50, NeedBelonging, {"belief.planting_festival"}},
        {"belief.tomb_mound", MemeKind::Belief, 40, NeedBelonging, {"belief.burial"}},
        {"story.lament", MemeKind::Story, 45, NeedBelonging, {"lang.proto_words"}},
        {"lang.clay_marks", MemeKind::Word, 75, NeedHunger, {"tech.tally_sticks", "tech.pottery", "norm.property"}},
    };
    return t;
}

}  // namespace

MemeRegistry::MemeRegistry() {
    std::vector<MemeSeed> all = era1Memes();
    all.insert(all.end(), era2Memes().begin(), era2Memes().end());
    for (const auto& s : all) {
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

namespace {

struct DiscoveryBuilder {
    const MemeRegistry& memes;
    std::vector<DiscoveryDef> d;
    MemeId m(const char* key) const { return memes.byKey(key); }
    void add(const char* key, const char* result, uint32_t cond, uint32_t mats, uint32_t need, int needPct, int curPct,
             int wmPct, std::vector<MemeId> req, uint32_t ppmPerDay) {
        auto pct = [](int p) { return Fixed::ratio(p, 100); };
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
    }
};

}  // namespace

int contentEra(const MemeRegistry& memes, MemeId id) {
    const MemeDef* def = memes.find(id);
    if (!def || def->runtime) return 0;
    for (const auto& s : era2Memes())
        if (def->key == s.key) return 2;
    return 1;
}

std::vector<DiscoveryDef> era2Discoveries(const MemeRegistry& memes) {
    DiscoveryBuilder b{memes, {}};
    auto m = [&](const char* key) { return b.m(key); };
    const uint32_t V = CondSettled;
    // Base chance in parts per million, per eligible person, per day (balanced with tools/headless.cpp).
    // key                                   result                       conditions                 materials       need           need cur  wm   prerequisites                                                   ppm/day
    b.add("disc.cultivation.wild_grain",     "tech.cultivation",          V,                         MatWildGrain,   NeedHunger,    25,  50, 45, {},                                                             400);
    b.add("disc.cultivation.famine",         "tech.cultivation",          V | CondFamine,            MatWildGrain,   NeedHunger,    40,  40, 35, {},                                                             1500);
    b.add("disc.herding.goats",              "tech.herding",              V,                         MatWildGoats,   NeedHunger,    25,  45, 35, {},                                                             250);
    b.add("disc.pottery.fired_clay",         "tech.pottery",              V | CondBandFire,          MatClay,        NeedHunger,    20,  50, 45, {m("tech.fire_keeping")},                                       200);
    b.add("disc.granary",                    "tech.granary",              V,                         0,              0,              0,  45, 45, {m("tech.cultivation")},                                        150);
    b.add("disc.weaving.loom",               "tech.weaving",              V | CondCold,              MatFibre,       0,              0,  55, 55, {m("tech.hide_clothing")},                                      40);
    b.add("disc.palisade",                   "tech.palisade",             V | CondRaided,            MatStraightWood,0,              0,  45, 40, {m("tech.knapping")},                                           1500);
    b.add("disc.brewing",                    "tech.brewing",              V | CondStore,             0,              0,              0,  50, 40, {m("tech.cultivation"), m("tech.pottery")},                     60);
    b.add("disc.copper.green_stones",        "tech.copper",               V | CondBandFire,          MatGreenStone,  0,              0,  55, 55, {m("tech.pottery"), m("tech.fire_making")},                     40);
    b.add("disc.horse_taming",               "tech.horse_taming",         V,                         MatHorses,      0,              0,  60, 50, {m("tech.herding")},                                            30);
    b.add("disc.boiled_water",               "tech.boiled_water",         V | CondHerds | CondRecentDeath, 0,              0,              0,  55, 45, {m("tech.pottery")},                                            600);
    b.add("disc.tally_sticks",               "tech.tally_sticks",         V | CondStore,             0,              0,              0,  55, 65, {m("tech.cultivation"), m("lang.proto_words")},                 40);
    b.add("disc.property",                   "norm.property",             V | CondCrowded,           0,              NeedHunger,    20,  30, 30, {m("tech.cultivation")},                                        300);
    b.add("disc.shared_fields",              "norm.shared_fields",        V,                         0,              0,              0,  45, 40, {m("tech.cultivation")},                                        60);
    b.add("disc.chiefdom",                   "norm.chiefdom",             V,                         0,              NeedSafety,    25,  30, 30, {},                                                             120);
    b.add("disc.council",                    "norm.council",              V,                         0,              NeedBelonging, 25,  50, 50, {m("lang.pointing_grammar")},                                   60);
    b.add("disc.raiding.famine",             "norm.raiding",              V | CondFamine,            0,              NeedHunger,    35,  20, 20, {},                                                             1500);
    b.add("disc.raiding.revenge",            "norm.raiding",              V | CondRaided,            0,              0,              0,  20, 20, {},                                                             400);
    b.add("disc.peace_offering",             "norm.peace_offering",       V | CondRaided | CondRecentDeath, 0,              0,              0,  40, 40, {m("norm.gift_exchange")},                                      800);
    b.add("disc.planting_festival",          "belief.planting_festival",  V | CondStore,             0,              NeedBelonging, 15,  50, 45, {m("tech.cultivation"), m("belief.burial")},                    120);
    b.add("disc.sacred_place",               "belief.sacred_place",       V | CondFestival,          0,              0,              0,  55, 50, {m("belief.planting_festival")},                                400);
    b.add("disc.tomb_mound",                 "belief.tomb_mound",         V | CondRecentDeath,       0,              0,              0,  45, 40, {m("belief.burial")},                                           100);
    b.add("disc.lament",                     "story.lament",              V | CondRecentDeath,       0,              0,              0,  50, 40, {m("lang.proto_words")},                                        150);
    b.add("disc.clay_marks",                 "lang.clay_marks",           V | CondStore,             MatClay,        0,              0,  60, 70, {m("tech.tally_sticks"), m("tech.pottery"), m("norm.property")}, 30);
    return std::move(b.d);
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

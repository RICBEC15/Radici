// Memes (cultural units) and the emergent discovery table.
#pragma once

#include "radici/sim/core.hpp"

#include <string>
#include <unordered_map>
#include <vector>

namespace radici::sim {

enum class MemeKind : uint8_t { Technique, Word, Belief, Norm, Story };

// What a meme helps with. Bitmask over needs.
enum NeedBit : uint32_t {
    NeedHunger = 1u << 0,
    NeedWarmth = 1u << 1,
    NeedSafety = 1u << 2,
    NeedBelonging = 1u << 3,
    NeedHealth = 1u << 4,
};

// World materials / conditions available to a band. Bitmask.
enum MaterialBit : uint32_t {
    MatFlint = 1u << 0,
    MatObsidian = 1u << 1,
    MatOchre = 1u << 2,
    MatDryWood = 1u << 3,
    MatPyrite = 1u << 4,
    MatHide = 1u << 5,
    MatMeat = 1u << 6,
    MatStraightWood = 1u << 7,
    // Era 2
    MatWildGrain = 1u << 8,
    MatClay = 1u << 9,
    MatWildGoats = 1u << 10,
    MatGreenStone = 1u << 11,   // copper ore ("green stones")
    MatHorses = 1u << 12,       // wild horses on the steppe
    MatFibre = 1u << 13,        // flax, nettle
};

enum ConditionBit : uint32_t {
    CondNaturalFire = 1u << 0,   // lightning/volcanic fire burning nearby
    CondCold = 1u << 1,          // winter or cold climate
    CondRecentDeath = 1u << 2,   // someone in the band died in the last days
    CondNeighbourContact = 1u << 3,
    CondSurplus = 1u << 4,
    CondCave = 1u << 5,
    CondBandFire = 1u << 6,      // the band holds a living fire
    // Era 2
    CondSettled = 1u << 7,       // the band lives in a village
    CondFamine = 1u << 8,        // winter with empty stores in a village that depends on its fields
    CondRaided = 1u << 9,        // raided in the last two years
    CondCrowded = 1u << 10,      // more people than the land feeds
    CondHerds = 1u << 11,        // the village keeps animals (and their sicknesses)
    CondStore = 1u << 12,        // food in store
    CondFestival = 1u << 13,     // the planting festival is being held
};

struct MemeDef {
    MemeId id = kNoMeme;
    std::string key;            // stable data key, e.g. "tech.fire_keeping"
    MemeKind kind = MemeKind::Technique;
    Fixed complexity;           // 0..1: harder to learn, more fidelity lost per copy
    uint32_t helps = 0;         // NeedBit mask
    std::vector<MemeId> prerequisites;
    MemeId parent = kNoMeme;    // lineage: the meme this one mutated from
    MemeId lineageRoot = kNoMeme;  // content meme at the root of the lineage (itself for roots)
    Tick createdAt = 0;
    bool runtime = false;       // born during play (variant or generated norm), so it is saved with the world
};

// Content memes (from data) plus runtime variants and taboos.
class MemeRegistry {
public:
    MemeRegistry();  // loads the era 1 and era 2 content tables

    const MemeDef* find(MemeId id) const;
    MemeId byKey(std::string_view key) const;
    const std::vector<MemeDef>& all() const { return defs_; }

    // Creates a runtime variant (fork) of a meme. Variant ids have the high bit set.
    MemeId addVariant(MemeDef def);
    // Registers an idea generated during play under its own content id (def.id = contentId(def.key)),
    // e.g. a taboo on one food: bands that invent it independently share the same idea.
    MemeId addGenerated(MemeDef def);
    uint32_t nextVariantSerial() const { return nextVariant_; }

    // Persistence support: everything born during play.
    void restoreRuntime(std::vector<MemeDef> defs, uint32_t nextSerial);
    std::vector<MemeDef> runtimeDefs() const;

private:
    void reindex();

    std::vector<MemeDef> defs_;
    std::unordered_map<MemeId, size_t> byId_;
    uint32_t nextVariant_ = 1;
};

// An insight that can emerge when conditions, materials, needs and a mind meet.
struct DiscoveryDef {
    DiscoveryId id = 0;
    std::string key;
    MemeId result = kNoMeme;            // meme created in the discoverer's mind
    uint32_t conditions = 0;            // all required (ConditionBit)
    uint32_t materialsAny = 0;          // at least one required (MaterialBit), 0 = none
    uint32_t needBit = 0;               // the pressing need (NeedBit), 0 = none
    Fixed needThreshold;                // need pressure must be >= this
    Fixed minCuriosity;
    Fixed minWorkingMemory;
    std::vector<MemeId> prerequisites;       // memes the discoverer must already hold
    uint32_t basePpmPerDay = 0;          // parts per million, per eligible person, per day
};

std::vector<DiscoveryDef> era1Discoveries(const MemeRegistry& memes);
// Era 2 recipes. Every one of them needs a village (CondSettled), so they never fire in era 1.
std::vector<DiscoveryDef> era2Discoveries(const MemeRegistry& memes);
// Era of a content meme (1 or 2), from its place in the content tables. Runtime memes return 0.
int contentEra(const MemeRegistry& memes, MemeId id);

}  // namespace radici::sim

// Era 1–2 simulation: bands of hominins, then villages, at full detail (LOD tiers T0/T1).
#pragma once

#include "radici/sim/core.hpp"
#include "radici/sim/culture.hpp"
#include "radici/sim/genome.hpp"
#include "radici/sim/story.hpp"

#include <optional>
#include <unordered_map>
#include <utility>
#include <string>
#include <vector>

namespace radici::sim {

enum class Sex : uint8_t { Female = 0, Male = 1 };

enum Need : uint8_t { Hunger = 0, Warmth, Safety, Belonging, kNeedCount };

// Values are stored in events: append only.
enum class DeathCause : uint8_t { Age, Starvation, Cold, Predator, Poison, Illness, Violence };

// Values are stored in saves: append only.
enum class MemoryKind : uint8_t { None, DeathOfKin, Poisoned, StrangerFire, StrangerTeaching, Birth, Inspired, Raided, Famine };

struct Memory {
    Tick tick = 0;
    MemoryKind kind = MemoryKind::None;
    uint32_t subject = 0;  // food source, meme id, low bits of a LifeId...
};

struct MemeHold {
    MemeId meme = kNoMeme;   // the exact variant this Life carries
    MemeId root = kNoMeme;   // its lineage root, cached to keep the hot loops free of lookups
    Unit16 fidelity = 0;
};

constexpr int kMemorySlots = 16;

// Structure-of-arrays population. Index i is the same Life in every column.
// Indices are not stable across days (dead are swap-removed); LifeIds are.
struct Population {
    std::vector<LifeId> id;
    std::vector<Tick> born;
    std::vector<Sex> sex;
    std::vector<uint16_t> band;
    std::vector<Genome> genome;
    std::vector<Personality> personality;
    std::vector<LifeId> mother, father, mate;
    std::vector<Tick> pregnantUntil;   // 0 = not pregnant
    std::vector<LifeId> pregnantBy;
    std::vector<Genome> fetus;         // child genome fixed at conception
    std::vector<Tick> lastBirth;
    std::vector<std::array<Unit16, kNeedCount>> needs;
    std::vector<std::vector<MemeHold>> memes;
    std::vector<std::array<Memory, kMemorySlots>> memories;
    std::vector<uint8_t> memoryHead;

    size_t size() const { return id.size(); }
    size_t add();                       // appends a default row, returns index
    void swapRemove(size_t i);
    void reserve(size_t n);

    const MemeHold* holding(size_t i, MemeId m) const;
    MemeHold* holding(size_t i, MemeId m);
    void remember(size_t i, Memory mem);
};

struct Band {
    uint16_t index = 0;
    std::string name;
    uint32_t materials = 0;     // MaterialBit mask of the territory
    uint32_t conditions = 0;    // ConditionBit mask, recomputed daily
    bool hasFire = false;
    uint16_t contactDaysLeft = 0;
    uint16_t contactWith = 0;
    Fixed influence = Fixed::fromInt(1);   // the Immortal's Influence with this band (design doc §6)
    Fixed resistance;                      // grows when the Immortal pushes too hard; high values split the band
    bool isPlayerBand = false;
    std::vector<MemeId> knownMemes;        // sorted; memes with >=1 carrier yesterday

    // --- Era 2: villages (saved in the VILL chunk) ---
    bool settled = false;
    Tick settledAt = 0;
    Fixed store;                 // food in store: 1.0 feeds the whole village through winter and spring
    Fixed tension;               // 0..1: pressure toward raiding a neighbour
    uint16_t enemy = kNoBand;    // the band it wants revenge on
    uint16_t raidCooldown = 0;   // days
    uint16_t peaceDaysLeft = 0;
    uint16_t festivalDaysLeft = 0;
    Tick lastRaided = 0;
    Tick crisisAt = 0;           // the Transition crisis began (era 1 → 2); 0 = not yet

    static constexpr uint16_t kNoBand = 0xFFFF;
};

struct WorldState {
    uint64_t seed = 0;
    Tick tick = 0;
    LifeId nextLifeId = 1;
    uint16_t naturalFireDaysLeft = 0;
    Fixed climateOffset;        // slow glacial drift, -1 (cold) .. +1 (warm)
    uint32_t influenceSerial = 0;  // keys RNG streams of player actions within a tick
    uint8_t era = 1;               // the Immortal's era: 2 once their band settles
};

// Values are stored in saves: append only.
enum class EventKind : uint8_t {
    Birth, Death, Discovery, MemeLost, FireGained, FireLost, TabooFormed, BandSplit, Paired, Contact,
    Taught, Inspired, Calmed, FireGifted,   // the Immortal's actions
    // Era 2
    TransitionCrisis,  // a = 0 (the climate shift that ends era 1)
    Settled,           // a band founds a village; a = 1 if it is the Immortal's band
    Raid,              // band = attacker, a = target | (attacker won ? 0x10000 : 0)
    WarBegan,          // band, a = other band
    PeaceMade,         // band, a = other band
    Festival,          // band, a = 0 planting festival, 1 harvest feast
    Famine,            // band: stores ran out in winter
    Mediated,          // the Immortal's action; band, a = other band
    // The personal story
    MomentOffered,     // a = MomentId
    MomentLived,       // a = MomentId | (choice << 16)
    MomentMissed,      // a = MomentId
    Engaged,           // a = place | words << 8 | gift << 16
    ElfLeft,
    ElfReturned,
    ElfInitiates,      // she proposes closeness herself
    ElfDeclined,       // "not tonight"
    Harmed,            // a = Harm
};

struct Event {
    Tick tick = 0;
    EventKind kind = EventKind::Birth;
    uint16_t band = 0;
    LifeId life = kNoLife;
    uint32_t a = 0;   // cause / discovery id / meme id / other band
};

struct WorldConfig {
    uint64_t seed = 1;
    int bands = 3;
    int foundersPerBand = 24;
};

// Era 2 → era 3 readiness (era 2 spec §10). Era 3 is not built yet: after the engagement the game stays free.
struct Era2Progress {
    int villages = 0;            // villages of the lineage
    int largestVillage = 0;
    int clayMarksCarriers = 0;   // the seed of writing
    int governanceCarriers = 0;  // chiefdom or council
    int sacredPlaceCarriers = 0;
    bool ready() const {
        return largestVillage >= 120 && clayMarksCarriers >= 10 && governanceCarriers >= 10 && sacredPlaceCarriers >= 10;
    }
};

// Era 1 → era 2 readiness (design doc §10).
struct Era1Progress {
    int fireMakingCarriers = 0;
    int grammarCarriers = 0;
    int riteOrStoryCarriers = 0;
    int stableNorms = 0;
    bool surplus = false;
    bool ready() const {
        return fireMakingCarriers >= 10 && grammarCarriers >= 10 && riteOrStoryCarriers >= 10 && stableNorms >= 2 &&
               surplus;
    }
};

class Simulation {
public:
    explicit Simulation(const WorldConfig& cfg);
    Simulation();  // empty, for loading

    void step();                 // advance one tick (1 in-game hour)
    void runDays(int days);
    void runYears(int years) { runDays(years * static_cast<int>(kDaysPerYear)); }

    // --- The Immortal's influence (design doc §5.3, era 1 spec §4) -------
    // Each returns false when the band has too little Influence left.
    bool teach(uint16_t band, MemeId meme);   // demonstrate a technique in front of the band
    bool inspire(LifeId life);                // plant a vision in one receptive person
    bool calm(uint16_t band);                 // soothe the band: lowers Resistance
    bool giftFire(uint16_t band);             // personal act: hand the band a burning branch
    // Era 2. The Transition crisis asks the Immortal's band to settle; without an answer it decides alone.
    bool settle(uint16_t band);               // found the village (era 2 begins for the Immortal)
    bool mediate(uint16_t a, uint16_t b);     // stand between two feuding bands: peace for a while

    // --- The personal story (story.hpp) --------------------------------
    const StoryState& story() const { return story_; }
    void setPhotoCharacters(bool immortalFromPhoto, bool elfFromPhoto);
    void addPlayTime(uint32_t minutes);       // the game reports real play time
    void spendTimeTogether();                 // a day at her side: language, affection, no neglect
    bool answerMoment(int choice);            // live the pending Moment with one of its choices
    bool postponeMoment();                    // not now: it comes back later (or is missed if its window ends)
    bool canPropose() const;                  // the engagement is open to the player
    ProposalAnswer propose(ProposalPlace place, ProposalWords words, ProposalGift gift);
    IntimacyAnswer askForIntimacy();          // only after the engagement; she can say no and the game accepts it
    void harm(Harm kind);                     // abuse: never rewarded, always remembered
    bool atone();                             // after she left: a long, hard way back
    void setStoryForTesting(const StoryState& s) { story_ = s; }  // tests and tools only, never the game

    // --- Read access ------------------------------------------------------
    const WorldState& world() const { return world_; }
    const Population& pop() const { return pop_; }
    const std::vector<Band>& bands() const { return bands_; }
    const MemeRegistry& memes() const { return memes_; }
    const std::vector<DiscoveryDef>& discoveries() const { return discoveries_; }
    const std::vector<Event>& events() const { return events_; }
    size_t bandSize(uint16_t band) const;
    int carriers(uint16_t band, MemeId meme, Fixed minFidelity = Fixed::ratio(3, 10)) const;
    Era1Progress era1Progress(uint16_t band) const;
    Era2Progress era2Progress() const;
    int playerBand() const;                   // the band the Immortal walks with (-1 if the lineage died out)
    bool inPlayerLineage(uint16_t band) const;
    int transitionPending() const;            // band whose Transition crisis waits for an answer, or -1
    Fixed ageYears(size_t i) const;

    // --- Persistence (see save.cpp) --------------------------------------
    std::vector<uint8_t> save(uint32_t buildId = 0) const;
    static std::optional<Simulation> load(const std::vector<uint8_t>& bytes, std::string* error = nullptr);
    uint64_t stateHash() const;  // hash of the serialised state

private:
    void found(const WorldConfig& cfg);
    void daily();
    void updateWorld();
    void updateBands();
    void updateNeeds();
    void transmission();
    void discovery();
    void poisoningAndTaboos();
    void pairing();
    void reproduction();
    void mortality();
    void fission();
    void trackMemes();
    void eraTransitions();
    void villages();
    void raids();
    void updateStory();
    void offerMoments();
    void founderVillage(uint16_t band, bool player);
    void applyBond(const MomentChoice& c);
    void endMoment(uint8_t outcome);
    int governance(uint16_t band) const;      // 0 none, 1 chiefdom, 2 council
    void kill(size_t i, DeathCause cause);
    size_t spawn(uint16_t band, Sex sex, Tick born, const Genome& g, LifeId mother, LifeId father);
    Fixed bandBonus(uint16_t band, uint32_t needBit) const;
    bool bandKnows(uint16_t band, MemeId meme) const;
    int functionalCarriers(uint16_t band, MemeId rootMeme) const;  // from the daily cache
    MemeId root(MemeId meme) const;          // content meme at the root of a variant's lineage
    MemeHold* sameLineage(size_t i, MemeId meme);
    MemeHold* sameRoot(size_t i, MemeId rootMeme);
    void learn(size_t i, MemeId meme, Unit16 fidelity);
    bool holdsRoot(size_t i, MemeId rootMeme, Fixed minFidelity) const;
    void rebuildIndex();
    size_t indexOf(LifeId id) const;         // SIZE_MAX if dead/unknown
    Fixed need(size_t i, Need n) const { return unitToFixed(pop_.needs[i][n]); }

    WorldState world_;
    Population pop_;
    std::vector<Band> bands_;
    MemeRegistry memes_;
    std::vector<DiscoveryDef> discoveries_;
    std::vector<Event> events_;
    std::vector<size_t> deadToday_;
    StoryState story_;
    std::string lineageRoot_;   // name of the Immortal's first band; its splinters are "<root>-N"

    // Derived caches, rebuilt every day and after load. Never saved.
    std::unordered_map<LifeId, size_t> index_;
    std::vector<std::vector<size_t>> members_;                       // per band
    std::vector<Fixed> density_;                                     // per band: people / carrying capacity
    std::vector<std::vector<std::pair<MemeId, int>>> carrierCache_;  // per band: root meme -> functional carriers
    int playerBand_ = 0;                                             // largest band of the Immortal's lineage

    friend struct SaveCodec;
};

}  // namespace radici::sim

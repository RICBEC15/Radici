#include "radici/sim/simulation.hpp"

#include <algorithm>
#include <climits>
#include <cstdint>
#include <string>

namespace radici::sim {

namespace {

constexpr Fixed kFunctional = Fixed::ratio(3, 10);   // fidelity at which a meme "works"
constexpr Tick kStartTick = 80 * kTicksPerYear;      // founders are born before tick 0 of history
constexpr size_t kMaxBands = 12;
constexpr int32_t kRegionalCapacity = 130;  // people the region feeds without tools; tools raise it (×1.8 max)

bool ppm(Pcg32& rng, int64_t partsPerMillion) {
    if (partsPerMillion <= 0) return false;
    return static_cast<int64_t>(rng.below(1'000'000)) < partsPerMillion;
}

Fixed maxF(Fixed a, Fixed b) { return a < b ? b : a; }
Fixed minF(Fixed a, Fixed b) { return a < b ? a : b; }

const char* kBandNames[] = {"Ash", "Reed", "Flint", "Hollow", "Ember", "Stone", "Willow", "Crow"};

}  // namespace

// ---------------------------------------------------------------------------
// Population
// ---------------------------------------------------------------------------
size_t Population::add() {
    id.push_back(kNoLife);
    born.push_back(0);
    sex.push_back(Sex::Female);
    band.push_back(0);
    genome.emplace_back();
    personality.emplace_back();
    mother.push_back(kNoLife);
    father.push_back(kNoLife);
    mate.push_back(kNoLife);
    pregnantUntil.push_back(0);
    pregnantBy.push_back(kNoLife);
    fetus.emplace_back();
    lastBirth.push_back(0);
    needs.push_back({});
    memes.emplace_back();
    memories.push_back({});
    memoryHead.push_back(0);
    return id.size() - 1;
}

void Population::swapRemove(size_t i) {
    auto sr = [i](auto& v) {
        if (i + 1 != v.size()) v[i] = std::move(v.back());
        v.pop_back();
    };
    sr(id); sr(born); sr(sex); sr(band); sr(genome); sr(personality); sr(mother); sr(father); sr(mate);
    sr(pregnantUntil); sr(pregnantBy); sr(fetus); sr(lastBirth); sr(needs); sr(memes); sr(memories); sr(memoryHead);
}

void Population::reserve(size_t n) {
    id.reserve(n); born.reserve(n); sex.reserve(n); band.reserve(n); genome.reserve(n); personality.reserve(n);
    mother.reserve(n); father.reserve(n); mate.reserve(n); pregnantUntil.reserve(n); pregnantBy.reserve(n);
    fetus.reserve(n); lastBirth.reserve(n); needs.reserve(n); memes.reserve(n); memories.reserve(n);
    memoryHead.reserve(n);
}

const MemeHold* Population::holding(size_t i, MemeId m) const {
    for (const auto& h : memes[i])
        if (h.meme == m) return &h;
    return nullptr;
}
MemeHold* Population::holding(size_t i, MemeId m) {
    for (auto& h : memes[i])
        if (h.meme == m) return &h;
    return nullptr;
}

void Population::remember(size_t i, Memory mem) {
    memories[i][memoryHead[i]] = mem;
    memoryHead[i] = static_cast<uint8_t>((memoryHead[i] + 1) % kMemorySlots);
}

// ---------------------------------------------------------------------------
// Construction
// ---------------------------------------------------------------------------
Simulation::Simulation() {
    discoveries_ = era1Discoveries(memes_);
    auto e2 = era2Discoveries(memes_);
    discoveries_.insert(discoveries_.end(), e2.begin(), e2.end());
}

Simulation::Simulation(const WorldConfig& cfg) : Simulation() { found(cfg); }

void Simulation::found(const WorldConfig& cfg) {
    world_.seed = cfg.seed;
    world_.tick = kStartTick;
    pop_.reserve(static_cast<size_t>(cfg.bands * cfg.foundersPerBand * 3));

    for (int b = 0; b < cfg.bands; ++b) {
        Pcg32 rng = stream(world_.seed, SystemId::Founding, static_cast<uint64_t>(b), 0);
        Band band;
        band.index = static_cast<uint16_t>(b);
        band.name = kBandNames[b % 8];
        band.isPlayerBand = (b == 0);
        band.materials = MatDryWood | MatMeat | MatHide | MatStraightWood;
        if (rng.chance(Fixed::ratio(70, 100))) band.materials |= MatFlint;
        if (rng.chance(Fixed::ratio(15, 100))) band.materials |= MatObsidian;
        if (rng.chance(Fixed::ratio(50, 100))) band.materials |= MatOchre;
        if (rng.chance(Fixed::ratio(25, 100))) band.materials |= MatPyrite;
        {
            // Era 2 materials come from their own stream so era 1 founding stays the same.
            Pcg32 r2 = stream(world_.seed, SystemId::Founding, 500 + static_cast<uint64_t>(b), 0);
            if (r2.chance(Fixed::ratio(85, 100))) band.materials |= MatWildGrain;
            if (r2.chance(Fixed::ratio(75, 100))) band.materials |= MatClay;
            if (r2.chance(Fixed::ratio(60, 100))) band.materials |= MatWildGoats;
            if (r2.chance(Fixed::ratio(60, 100))) band.materials |= MatFibre;
            if (r2.chance(Fixed::ratio(25, 100))) band.materials |= MatGreenStone;
            if (r2.chance(Fixed::ratio(30, 100))) band.materials |= MatHorses;
        }
        if (b == 0) lineageRoot_ = band.name;
        bands_.push_back(band);

        std::vector<size_t> adults[2];
        for (int k = 0; k < cfg.foundersPerBand; ++k) {
            Sex sex = (k % 2 == 0) ? Sex::Female : Sex::Male;
            // Two draws in two statements: the order of operands of + is unspecified (MSVC differs).
            const Tick years = static_cast<Tick>(rng.below(40));
            const Tick hours = rng.below(static_cast<uint32_t>(kTicksPerYear));
            Tick age = years * kTicksPerYear + hours;
            Genome g = Genome::random(rng);
            size_t i = spawn(static_cast<uint16_t>(b), sex, world_.tick - age, g, kNoLife, kNoLife);
            if (age >= 16 * kTicksPerYear) adults[static_cast<int>(sex)].push_back(i);
        }
        size_t pairs = std::min(adults[0].size(), adults[1].size());
        for (size_t p = 0; p < pairs; ++p) {
            if (!rng.chance(Fixed::ratio(7, 10))) continue;
            size_t f = adults[0][p], m = adults[1][p];
            pop_.mate[f] = pop_.id[m];
            pop_.mate[m] = pop_.id[f];
        }
    }
    rebuildIndex();
}

size_t Simulation::spawn(uint16_t band, Sex sex, Tick born, const Genome& g, LifeId mother, LifeId father) {
    size_t i = pop_.add();
    LifeId id = world_.nextLifeId++;
    pop_.id[i] = id;
    pop_.born[i] = born;
    pop_.sex[i] = sex;
    pop_.band[i] = band;
    pop_.genome[i] = g;
    Pcg32 rng = stream(world_.seed, SystemId::Genetics, id, 0);
    pop_.personality[i] = Personality::fromGenome(g, rng);
    pop_.mother[i] = mother;
    pop_.father[i] = father;
    return i;
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
void Simulation::rebuildIndex() {
    index_.clear();
    members_.assign(bands_.size(), {});
    for (size_t i = 0; i < pop_.size(); ++i) {
        index_[pop_.id[i]] = i;
        members_[pop_.band[i]].push_back(i);
    }
    // The Immortal walks with the largest band of their lineage (band 0 and every band that split from it).
    int best = -1;
    size_t bestSize = 0;
    for (const auto& b : bands_)
        if (inPlayerLineage(b.index) && members_[b.index].size() > bestSize) {
            best = b.index;
            bestSize = members_[b.index].size();
        }
    playerBand_ = best;
}

bool Simulation::inPlayerLineage(uint16_t band) const {
    if (band >= bands_.size() || bands_.empty()) return false;
    const std::string& root = lineageRoot_;
    const std::string& name = bands_[band].name;
    return name == root || name.rfind(root + "-", 0) == 0;
}

int Simulation::playerBand() const { return playerBand_; }

size_t Simulation::indexOf(LifeId id) const {
    if (id == kNoLife) return SIZE_MAX;
    auto it = index_.find(id);
    return it == index_.end() ? SIZE_MAX : it->second;
}

MemeId Simulation::root(MemeId meme) const {
    if (!(meme & kVariantBit)) return meme;
    const MemeDef* d = memes_.find(meme);
    return d ? d->lineageRoot : meme;
}

MemeHold* Simulation::sameLineage(size_t i, MemeId meme) { return sameRoot(i, root(meme)); }

MemeHold* Simulation::sameRoot(size_t i, MemeId r) {
    for (auto& h : pop_.memes[i])
        if (h.root == r) return &h;
    return nullptr;
}

void Simulation::learn(size_t i, MemeId meme, Unit16 fidelity) {
    // Variants of one lineage compete for the same slot in a mind: the learner switches
    // to the new variant only if they learned it better than the one they hold.
    if (MemeHold* h = sameLineage(i, meme)) {
        if (fidelity > h->fidelity) { h->meme = meme; h->fidelity = fidelity; }
    } else {
        pop_.memes[i].push_back({meme, root(meme), fidelity});
    }
}

bool Simulation::holdsRoot(size_t i, MemeId rootMeme, Fixed minFidelity) const {
    for (const auto& h : pop_.memes[i])
        if (h.root == rootMeme && unitToFixed(h.fidelity) >= minFidelity) return true;
    return false;
}

Fixed Simulation::ageYears(size_t i) const {
    return Fixed::ratio(static_cast<int64_t>(world_.tick - pop_.born[i]), static_cast<int64_t>(kTicksPerYear));
}

size_t Simulation::bandSize(uint16_t band) const {
    size_t n = 0;
    for (size_t i = 0; i < pop_.size(); ++i) n += pop_.band[i] == band;
    return n;
}

int Simulation::carriers(uint16_t band, MemeId meme, Fixed minFidelity) const {
    int n = 0;
    for (size_t i = 0; i < pop_.size(); ++i)
        if (pop_.band[i] == band && holdsRoot(i, meme, minFidelity)) ++n;
    return n;
}

bool Simulation::bandKnows(uint16_t band, MemeId meme) const {
    return functionalCarriers(band, meme) > 0;
}

int Simulation::functionalCarriers(uint16_t band, MemeId rootMeme) const {
    if (band >= carrierCache_.size()) return 0;
    const auto& cache = carrierCache_[band];  // sorted by root
    auto it = std::lower_bound(cache.begin(), cache.end(), rootMeme,
                               [](const std::pair<MemeId, int>& p, MemeId m) { return p.first < m; });
    return (it != cache.end() && it->first == rootMeme) ? it->second : 0;
}

Fixed Simulation::bandBonus(uint16_t band, uint32_t needBit) const {
    struct Effect { MemeId id; uint32_t need; int pct; bool needsFire; };
    static const Effect effects[] = {
        {memeId("tech.sharp_flake"), NeedHunger, 10, false},  {memeId("tech.knapping"), NeedHunger, 10, false},
        {memeId("tech.cooking"), NeedHunger, 15, true},       {memeId("tech.spear"), NeedHunger, 15, false},
        {memeId("norm.gift_exchange"), NeedHunger, 5, false}, {memeId("tech.fire_keeping"), NeedWarmth, 45, true},
        {memeId("tech.hide_clothing"), NeedWarmth, 30, false}, {memeId("tech.fire_keeping"), NeedSafety, 20, true},
        {memeId("tech.knapping"), NeedSafety, 5, false},      {memeId("tech.spear"), NeedSafety, 25, false},
        {memeId("lang.mimicry"), NeedBelonging, 10, false},   {memeId("lang.proto_words"), NeedBelonging, 15, false},
        {memeId("lang.pointing_grammar"), NeedBelonging, 10, false}, {memeId("belief.burial"), NeedBelonging, 10, false},
        {memeId("belief.ochre_symbol"), NeedBelonging, 5, false}, {memeId("story.origin"), NeedBelonging, 10, false},
        // Era 2
        {memeId("tech.cultivation"), NeedHunger, 20, false},  {memeId("tech.herding"), NeedHunger, 10, false},
        {memeId("tech.pottery"), NeedHunger, 5, false},       {memeId("norm.property"), NeedHunger, 5, false},
        {memeId("tech.weaving"), NeedWarmth, 20, false},      {memeId("tech.palisade"), NeedSafety, 20, false},
        {memeId("tech.copper"), NeedSafety, 10, false},       {memeId("tech.horse_taming"), NeedSafety, 5, false},
        {memeId("norm.chiefdom"), NeedSafety, 10, false},     {memeId("tech.brewing"), NeedBelonging, 5, false},
        {memeId("belief.planting_festival"), NeedBelonging, 10, false}, {memeId("belief.sacred_place"), NeedBelonging, 10, false},
        {memeId("belief.tomb_mound"), NeedBelonging, 5, false}, {memeId("story.lament"), NeedBelonging, 5, false},
        {memeId("norm.shared_fields"), NeedBelonging, 5, false}, {memeId("norm.council"), NeedBelonging, 5, false},
    };
    Fixed total;
    for (const auto& e : effects) {
        if (e.need != needBit) continue;
        if (e.needsFire && !bands_[band].hasFire) continue;
        if (bandKnows(band, e.id)) total += Fixed::ratio(e.pct, 100);
    }
    return minF(total, Fixed::ratio(8, 10));
}

// ---------------------------------------------------------------------------
// Tick
// ---------------------------------------------------------------------------
void Simulation::step() {
    ++world_.tick;
    if (world_.tick % kTicksPerDay == 0) daily();
}

void Simulation::runDays(int days) {
    for (int d = 0; d < days; ++d)
        for (Tick h = 0; h < kTicksPerDay; ++h) step();
}

void Simulation::daily() {
    rebuildIndex();
    updateWorld();
    updateBands();
    updateNeeds();
    villages();
    raids();
    transmission();
    discovery();
    poisoningAndTaboos();
    pairing();
    reproduction();
    mortality();
    fission();
    trackMemes();
    eraTransitions();
    updateStory();
}

void Simulation::updateWorld() {
    Pcg32 rng = stream(world_.seed, SystemId::World, 0, world_.tick);
    // Slow climate random walk with mean reversion.
    world_.climateOffset += rng.signedUnit() * Fixed::ratio(1, 200) - world_.climateOffset * Fixed::ratio(1, 2000);
    world_.climateOffset = maxF(Fixed::fromInt(-1), minF(world_.climateOffset, Fixed::one()));

    if (world_.naturalFireDaysLeft > 0) {
        --world_.naturalFireDaysLeft;
    } else {
        const Season s = seasonAt(world_.tick);
        if ((s == Season::Summer || s == Season::Autumn) && rng.chance(Fixed::ratio(1, 90)))
            world_.naturalFireDaysLeft = 6;  // lightning in the dry season: "The Burning Hill"
    }
}

void Simulation::updateBands() {
    // Functional carriers per root meme, per band.
    {
        std::vector<std::vector<MemeId>> roots(bands_.size());
        for (size_t i = 0; i < pop_.size(); ++i)
            for (const auto& h : pop_.memes[i])
                if (unitToFixed(h.fidelity) >= kFunctional) roots[pop_.band[i]].push_back(h.root);
        carrierCache_.assign(bands_.size(), {});
        for (size_t b = 0; b < roots.size(); ++b) {
            auto& r = roots[b];
            std::sort(r.begin(), r.end());
            for (size_t k = 0; k < r.size();) {
                size_t e = k;
                while (e < r.size() && r[e] == r[k]) ++e;
                carrierCache_[b].emplace_back(r[k], static_cast<int>(e - k));
                k = e;
            }
        }
    }

    const Season season = seasonAt(world_.tick);
    const MemeId keeping = memeId("tech.fire_keeping");
    const MemeId making = memeId("tech.fire_making");

    for (auto& band : bands_) {
        Pcg32 rng = stream(world_.seed, SystemId::World, 1000 + band.index, world_.tick);
        uint32_t c = 0;
        if (world_.naturalFireDaysLeft > 0) c |= CondNaturalFire;
        if (season == Season::Winter || (season == Season::Autumn && world_.climateOffset < Fixed::ratio(-3, 10)))
            c |= CondCold;
        if (band.contactDaysLeft > 0) {
            c |= CondNeighbourContact;
            --band.contactDaysLeft;
        }
        for (auto it = events_.rbegin(); it != events_.rend() && it->tick + 5 * kTicksPerDay >= world_.tick; ++it)
            if (it->kind == EventKind::Death && it->band == band.index) { c |= CondRecentDeath; break; }
        if ((season == Season::Summer || season == Season::Autumn) && bandBonus(band.index, NeedHunger) >= Fixed::ratio(45, 100))
            c |= CondSurplus;

        // Fire: gained from lightning by those who know how to keep it, relit by fire makers, lost without keepers.
        const int keepers = functionalCarriers(band.index, keeping);
        if (!band.hasFire) {
            if ((c & CondNaturalFire) && keepers > 0) {
                band.hasFire = true;
                events_.push_back({world_.tick, EventKind::FireGained, band.index, kNoLife, 0});
            } else if (bandKnows(band.index, making)) {
                band.hasFire = true;
                events_.push_back({world_.tick, EventKind::FireGained, band.index, kNoLife, 1});
            }
        } else {
            // Nobody who knows how to tend it: it dies within days. Many keepers: it rarely goes out.
            Fixed loss = keepers == 0 ? Fixed::ratio(15, 100) : maxF(Fixed::ratio(2, 10000), Fixed::ratio(5, 1000) / Fixed::fromInt(keepers));
            if (c & CondCold) loss = loss * Fixed::fromInt(2);
            if (rng.chance(loss)) {
                band.hasFire = false;
                events_.push_back({world_.tick, EventKind::FireLost, band.index, kNoLife, 0});
            }
        }
        if (band.hasFire) c |= CondBandFire;
        // Era 2: village conditions.
        if (band.settled) c |= CondSettled;
        if (band.store > Fixed::ratio(2, 100)) c |= CondStore;
        if (band.lastRaided != 0 && band.lastRaided + 2 * kTicksPerYear >= world_.tick) c |= CondRaided;
        if (band.festivalDaysLeft > 0) { c |= CondFestival; --band.festivalDaysLeft; }
        if (band.settled && bandKnows(band.index, memeId("tech.herding"))) c |= CondHerds;
        if (band.index < density_.size() && density_[band.index] > Fixed::one()) c |= CondCrowded;
        // Famine: the store is empty in winter or early spring (late spring brings the first greens).
        const bool lean = season == Season::Winter ||
                          (season == Season::Spring && (world_.tick % kTicksPerYear) < 60 * kTicksPerDay);
        if (band.settled && lean && !(c & CondStore) &&
            bandKnows(band.index, memeId("tech.cultivation")))
            c |= CondFamine;
        band.conditions = c;

        // Neighbour contact ("Strangers at the Ford").
        if (band.contactDaysLeft == 0 && bands_.size() > 1 && rng.chance(Fixed::ratio(1, 250))) {
            uint16_t other = static_cast<uint16_t>(rng.below(static_cast<uint32_t>(bands_.size() - 1)));
            if (other >= band.index) ++other;
            if (bands_[other].contactDaysLeft == 0 && !members_[other].empty()) {
                band.contactDaysLeft = bands_[other].contactDaysLeft = 10;
                band.contactWith = other;
                bands_[other].contactWith = band.index;
                events_.push_back({world_.tick, EventKind::Contact, band.index, kNoLife, other});
            }
        }

        // Influence regenerates; Resistance fades.
        band.influence = minF(Fixed::one(), band.influence + Fixed::ratio(2, 100));
        band.resistance = band.resistance * Fixed::ratio(97, 100);
    }
}

void Simulation::updateNeeds() {
    const Season season = seasonAt(world_.tick);
    static const int foodPct[4] = {45, 30, 30, 70};
    static const int coldPct[4] = {30, 5, 35, 80};

    std::vector<Fixed> bonus[kNeedCount];
    for (auto& v : bonus) v.resize(bands_.size());
    for (const auto& b : bands_) {
        bonus[Hunger][b.index] = bandBonus(b.index, NeedHunger);
        bonus[Warmth][b.index] = bandBonus(b.index, NeedWarmth);
        bonus[Safety][b.index] = bandBonus(b.index, NeedSafety);
        bonus[Belonging][b.index] = bandBonus(b.index, NeedBelonging);
    }

    // Carrying capacity: each band's foraging range, and the region as a whole (bands compete for the same herds).
    // Villages add the land they farm and graze (era 2): fields feed far more people than foraging.
    std::vector<Fixed> farmland(bands_.size());
    Fixed regionalFarmland;
    {
        const MemeId cult = memeId("tech.cultivation"), herd = memeId("tech.herding"),
                     gran = memeId("tech.granary");
        for (const auto& b : bands_) {
            if (!b.settled) continue;
            Fixed f;
            if (bandKnows(b.index, cult)) f += Fixed::fromInt(70);
            if (bandKnows(b.index, herd)) f += Fixed::fromInt(25);
            if (bandKnows(b.index, gran)) f += Fixed::fromInt(25);
            farmland[b.index] = f;
            regionalFarmland += f;
        }
    }
    Fixed regionalBonus;
    for (const auto& b : bands_) regionalBonus = maxF(regionalBonus, bonus[Hunger][b.index]);
    const Fixed regionalCapacity = Fixed::fromInt(kRegionalCapacity) * (Fixed::one() + regionalBonus) + regionalFarmland;
    const Fixed regionalDensity = Fixed::fromInt(static_cast<int32_t>(pop_.size())) / regionalCapacity;

    density_.assign(bands_.size(), Fixed::zero());
    for (const auto& band : bands_) {
        const Fixed capacity = Fixed::fromInt(30) + Fixed::fromInt(40) * bonus[Hunger][band.index] + farmland[band.index];
        density_[band.index] = maxF(Fixed::fromInt(static_cast<int32_t>(members_[band.index].size())) / capacity, regionalDensity);
    }

    for (size_t i = 0; i < pop_.size(); ++i) {
        const uint16_t b = pop_.band[i];
        const Genome& g = pop_.genome[i];
        const int size = static_cast<int>(members_[b].size());
        const Fixed density = density_[b];

        Fixed food = Fixed::ratio(foodPct[static_cast<int>(season)], 100) - world_.climateOffset * Fixed::ratio(1, 10);
        Fixed hunger = food * (Fixed::ratio(6, 10) + Fixed::ratio(4, 10) * density) * (Fixed::one() - bonus[Hunger][b]) *
                       (Fixed::ratio(12, 10) - Fixed::ratio(4, 10) * g.get(Endurance));
        // Era 2: in the lean seasons a village eats from its stores; with empty stores it starves faster than a
        // band of foragers would, because it has given up the long walks.
        if (bands_[b].conditions & CondStore) {
            if (season == Season::Winter || season == Season::Spring) hunger = hunger * Fixed::ratio(55, 100);
        } else if (bands_[b].conditions & CondFamine) {
            hunger = hunger * Fixed::ratio(120, 100);
        }

        Fixed cold = Fixed::ratio(coldPct[static_cast<int>(season)], 100) - world_.climateOffset * Fixed::ratio(2, 10);
        Fixed warmth = cold * (Fixed::ratio(125, 100) - Fixed::ratio(5, 10) * g.get(ColdTolerance)) * (Fixed::one() - bonus[Warmth][b]);

        Fixed small = Fixed::fromInt(std::max(0, 15 - size)) / Fixed::fromInt(15);
        Fixed safety = Fixed::ratio(35, 100) * (Fixed::one() + small) * (Fixed::one() - bonus[Safety][b]);

        Fixed belonging = Fixed::ratio(5, 10) - bonus[Belonging][b] + bands_[b].resistance * Fixed::ratio(2, 10);
        if (indexOf(pop_.mate[i]) != SIZE_MAX) belonging -= Fixed::ratio(2, 10);
        if (indexOf(pop_.mother[i]) != SIZE_MAX) belonging -= Fixed::ratio(1, 10);
        for (const Memory& m : pop_.memories[i])
            if (m.kind == MemoryKind::DeathOfKin && m.tick + 30 * kTicksPerDay >= world_.tick) {
                belonging += Fixed::ratio(3, 10);  // grief
                break;
            }

        pop_.needs[i][Hunger] = fixedToUnit(hunger);
        pop_.needs[i][Warmth] = fixedToUnit(warmth);
        pop_.needs[i][Safety] = fixedToUnit(safety);
        pop_.needs[i][Belonging] = fixedToUnit(belonging);
    }
}

void Simulation::transmission() {
    struct Learned { size_t learner; MemeId meme; Unit16 fidelity; };
    std::vector<Learned> learned;
    const MemeId words = memeId("lang.proto_words");
    const MemeId grammar = memeId("lang.pointing_grammar");

    for (size_t i = 0; i < pop_.size(); ++i) {
        const Fixed age = ageYears(i);
        if (age < Fixed::fromInt(2)) continue;
        const uint16_t b = pop_.band[i];
        Pcg32 rng = stream(world_.seed, SystemId::Transmission, pop_.id[i], world_.tick);

        const Fixed aptitude = (pop_.genome[i].get(SocialLearning) + unitToFixed(pop_.personality[i].openness)) * Fixed::ratio(1, 2);
        const Fixed ageMult = age < Fixed::fromInt(15) ? Fixed::ratio(18, 10) : Fixed::one();
        Fixed lang = Fixed::one();
        if (bandKnows(b, words)) lang += Fixed::ratio(5, 10);
        if (bandKnows(b, grammar)) lang += Fixed::ratio(5, 10);

        for (int k = 0; k < 2; ++k) {
            size_t j = SIZE_MAX;
            Fixed r = rng.unit();
            size_t mom = indexOf(pop_.mother[i]);
            size_t mate = indexOf(pop_.mate[i]);
            if (age < Fixed::fromInt(14) && mom != SIZE_MAX && r < Fixed::ratio(5, 10)) j = mom;
            else if (mate != SIZE_MAX && r < Fixed::ratio(3, 10)) j = mate;
            else {
                uint16_t from = b;
                if (bands_[b].contactDaysLeft > 0 && rng.chance(Fixed::ratio(2, 10))) from = bands_[b].contactWith;
                const auto& pool = members_[from];
                if (!pool.empty()) j = pool[rng.below(static_cast<uint32_t>(pool.size()))];
            }
            if (j == SIZE_MAX || j == i) continue;

            for (const auto& h : pop_.memes[j]) {
                const Fixed ft = unitToFixed(h.fidelity);
                if (ft < Fixed::ratio(25, 100)) continue;
                // Roll first: most contacts teach nothing, so the costlier checks below rarely run. The roll is
                // compared with an upper bound before the meme is even looked up (same draw, same result).
                const Fixed u = rng.unit();
                const Fixed base = Fixed::ratio(6, 100) * ft * aptitude;
                if (!(u < base * lang * ageMult)) continue;
                const MemeDef* def = memes_.find(h.meme);
                if (!def) continue;
                Fixed p = base * (Fixed::one() - Fixed::ratio(6, 10) * def->complexity) * lang * ageMult;
                if (!(u < p)) continue;
                const MemeHold* mine = sameRoot(i, h.root);
                if (mine && mine->fidelity >= h.fidelity) continue;
                bool prereqs = true;
                for (MemeId req : def->prerequisites) prereqs &= holdsRoot(i, req, Fixed::ratio(2, 10));
                if (!prereqs) continue;

                Fixed nf = ft * (Fixed::one() - Fixed::ratio(15, 100) * def->complexity) + rng.signedUnit() * Fixed::ratio(5, 100);
                MemeId got = h.meme;
                // Words and norms drift: a copy can fork into a new variant.
                if ((def->kind == MemeKind::Word || def->kind == MemeKind::Norm) && rng.chance(Fixed::ratio(1, 100))) {
                    MemeDef v = *def;
                    v.parent = h.meme;
                    v.createdAt = world_.tick;
                    const MemeDef* rootDef = memes_.find(def->lineageRoot);
                    v.key = (rootDef ? rootDef->key : def->key) + "~v" + std::to_string(memes_.nextVariantSerial());
                    got = memes_.addVariant(std::move(v));
                }
                learned.push_back({i, got, fixedToUnit(nf)});
            }
        }
    }

    for (const auto& l : learned) learn(l.learner, l.meme, l.fidelity);

    // Practice and forgetting. Everything fades slowly; what is used is reinforced.
    // Techniques are used when their need is felt at all, words and stories when there is
    // someone to talk to, beliefs and norms when enough people share them.
    const MemeId keeping = memeId("tech.fire_keeping");
    for (size_t i = 0; i < pop_.size(); ++i) {
        const uint16_t b = pop_.band[i];
        uint32_t relevant = NeedHealth;
        if (need(i, Hunger) > Fixed::ratio(1, 10)) relevant |= NeedHunger;
        if (need(i, Warmth) > Fixed::ratio(1, 10)) relevant |= NeedWarmth;
        if (need(i, Safety) > Fixed::ratio(1, 10)) relevant |= NeedSafety;
        if (need(i, Belonging) > Fixed::ratio(1, 10)) relevant |= NeedBelonging;
        if (bands_[b].settled) relevant |= NeedHunger;  // village life: fields, herds and pots are worked every day
        auto& holds = pop_.memes[i];
        for (auto& h : holds) {
            const MemeDef* def = memes_.find(h.meme);
            if (!def) continue;
            const int sharers = functionalCarriers(b, def->lineageRoot);
            bool used = false;
            switch (def->kind) {
                case MemeKind::Technique:
                    used = (def->helps & relevant) || (def->lineageRoot == keeping && bands_[b].hasFire);
                    break;
                case MemeKind::Word:
                case MemeKind::Story: used = sharers >= 2; break;
                case MemeKind::Belief:
                case MemeKind::Norm: used = sharers >= 3; break;
            }
            Fixed f = unitToFixed(h.fidelity) - Fixed::ratio(5, 10000);
            if (used) f += Fixed::ratio(3, 1000);
            h.fidelity = fixedToUnit(f);
        }
        holds.erase(std::remove_if(holds.begin(), holds.end(),
                                   [](const MemeHold& h) { return unitToFixed(h.fidelity) < Fixed::ratio(12, 100); }),
                    holds.end());
    }
}

void Simulation::discovery() {
    static const Need needOf[] = {Hunger, Warmth, Safety, Belonging, Hunger};  // by NeedBit index
    for (size_t i = 0; i < pop_.size(); ++i) {
        if (ageYears(i) < Fixed::fromInt(12)) continue;
        const Band& band = bands_[pop_.band[i]];
        const Genome& g = pop_.genome[i];
        const Fixed openness = unitToFixed(pop_.personality[i].openness);
        Fixed curiosity = (g.get(Curiosity) + openness) * Fixed::ratio(1, 2);
        // Inspired by the Immortal: for half a year this mind reaches further than it would alone.
        bool inspired = false;
        for (const Memory& m : pop_.memories[i])
            if (m.kind == MemoryKind::Inspired && m.tick + 180 * kTicksPerDay >= world_.tick) inspired = true;
        if (inspired) curiosity = minF(Fixed::one(), curiosity + Fixed::ratio(25, 100));
        Pcg32 rng = stream(world_.seed, SystemId::Discovery, pop_.id[i], world_.tick);

        for (const auto& d : discoveries_) {
            if ((band.conditions & d.conditions) != d.conditions) continue;
            if (d.materialsAny && !(band.materials & d.materialsAny)) continue;
            if (curiosity < d.minCuriosity || g.get(WorkingMemory) < d.minWorkingMemory) continue;
            if (d.needBit) {
                int bit = 0;
                while (bit < 5 && !(d.needBit & (1u << bit))) ++bit;
                if (need(i, needOf[bit]) < d.needThreshold) continue;
            }
            if (holdsRoot(i, d.result, Fixed::zero())) continue;
            bool prereqs = true;
            for (MemeId req : d.prerequisites) prereqs &= holdsRoot(i, req, kFunctional);
            if (!prereqs) continue;

            Fixed mind = (Fixed::ratio(5, 10) + curiosity) * (Fixed::ratio(5, 10) + openness);
            if (inspired) mind = mind * Fixed::fromInt(3);
            if (!ppm(rng, (Fixed::fromInt(static_cast<int32_t>(d.basePpmPerDay)) * mind).toInt())) continue;
            pop_.memes[i].push_back({d.result, d.result, fixedToUnit(Fixed::ratio(35, 100))});
            events_.push_back({world_.tick, EventKind::Discovery, band.index, pop_.id[i], d.id});
            break;  // at most one insight per person per day
        }
    }
}

void Simulation::poisoningAndTaboos() {
    constexpr uint32_t kFoodSources = 6;  // river mushrooms, red berries, marsh roots, ...
    const std::string prefix = "norm.taboo.food.";
    const Season season = seasonAt(world_.tick);
    if (season != Season::Summer && season != Season::Autumn) return;

    auto tabooSource = [&](MemeId m) -> int {
        const MemeDef* d = memes_.find(root(m));
        if (!d || d->key.rfind(prefix, 0) != 0) return -1;
        return std::stoi(d->key.substr(prefix.size()));
    };

    for (auto& band : bands_) {
        Pcg32 rng = stream(world_.seed, SystemId::Taboo, band.index, world_.tick);
        if (!rng.chance(Fixed::ratio(1, 150))) continue;
        const uint32_t source = rng.below(kFoodSources);
        int victims = 0;
        for (size_t i : members_[band.index]) {
            bool avoids = false;
            for (const auto& h : pop_.memes[i])
                if (unitToFixed(h.fidelity) >= kFunctional && tabooSource(h.root) == static_cast<int>(source)) avoids = true;
            if (avoids || !rng.chance(Fixed::ratio(4, 10))) continue;
            pop_.remember(i, {world_.tick, MemoryKind::Poisoned, source});
            Fixed death = Fixed::ratio(8, 100) * (Fixed::ratio(12, 10) - Fixed::ratio(6, 10) * pop_.genome[i].get(DiseaseResistance));
            if (rng.chance(death)) kill(i, DeathCause::Poison);
            ++victims;
        }
        if (victims == 0) continue;

        // A shared bad memory becomes a norm. Sometimes the band blames the wrong food (superstition).
        std::vector<size_t> rememberers;
        for (size_t i : members_[band.index]) {
            if (std::find(deadToday_.begin(), deadToday_.end(), i) != deadToday_.end()) continue;
            for (const auto& m : pop_.memories[i])
                if (m.kind == MemoryKind::Poisoned && m.subject == source && m.tick + 2 * kTicksPerYear >= world_.tick) {
                    rememberers.push_back(i);
                    break;
                }
        }
        if (rememberers.size() < 4) continue;
        uint32_t blamed = rng.chance(Fixed::ratio(3, 10)) ? (source + 1 + rng.below(kFoodSources - 1)) % kFoodSources : source;
        bool exists = false;
        for (size_t i : members_[band.index])
            for (const auto& h : pop_.memes[i]) exists |= tabooSource(h.root) == static_cast<int>(blamed);
        if (exists) continue;

        // One idea per food: bands that invent the same taboo independently share it.
        MemeDef taboo;
        taboo.key = prefix + std::to_string(blamed);
        taboo.kind = MemeKind::Norm;
        taboo.complexity = Fixed::ratio(2, 10);
        taboo.helps = NeedHealth | NeedBelonging;
        taboo.createdAt = world_.tick;
        MemeId id = memes_.addGenerated(std::move(taboo));
        for (size_t i : rememberers) pop_.memes[i].push_back({id, id, fixedToUnit(Fixed::ratio(5, 10))});
        events_.push_back({world_.tick, EventKind::TabooFormed, band.index, kNoLife, id});
    }
}

void Simulation::pairing() {
    for (size_t i = 0; i < pop_.size(); ++i) {
        if (pop_.mate[i] != kNoLife && indexOf(pop_.mate[i]) != SIZE_MAX) continue;
        pop_.mate[i] = kNoLife;
        if (ageYears(i) < Fixed::fromInt(15)) continue;
        Pcg32 rng = stream(world_.seed, SystemId::Pairing, pop_.id[i], world_.tick);
        Fixed p = Fixed::ratio(3, 100) * (Fixed::ratio(5, 10) + unitToFixed(pop_.personality[i].extraversion));
        if (!rng.chance(p)) continue;
        // Look around: a few candidates, from the own band or, during contact, the neighbours (marriage across bands).
        for (int attempt = 0; attempt < 3; ++attempt) {
            uint16_t from = pop_.band[i];
            if (bands_[from].contactDaysLeft > 0 && rng.chance(Fixed::ratio(3, 10))) from = bands_[from].contactWith;
            const auto& pool = members_[from];
            if (pool.empty()) continue;
            size_t j = pool[rng.below(static_cast<uint32_t>(pool.size()))];
            if (j == i || pop_.sex[j] == pop_.sex[i] || ageYears(j) < Fixed::fromInt(15)) continue;
            if (pop_.mate[j] != kNoLife && indexOf(pop_.mate[j]) != SIZE_MAX) continue;
            const LifeId a = pop_.id[i], b = pop_.id[j];
            bool kin = pop_.mother[i] == b || pop_.father[i] == b || pop_.mother[j] == a || pop_.father[j] == a ||
                       (pop_.mother[i] != kNoLife && pop_.mother[i] == pop_.mother[j]);
            if (kin) continue;
            pop_.mate[i] = b;
            pop_.mate[j] = a;
            // The woman joins the man's band (one simple residence rule for v0.1).
            size_t wife = pop_.sex[i] == Sex::Female ? i : j;
            size_t husband = wife == i ? j : i;
            pop_.band[wife] = pop_.band[husband];
            events_.push_back({world_.tick, EventKind::Paired, pop_.band[i], a, static_cast<uint32_t>(b)});
            break;
        }
    }
}

void Simulation::reproduction() {
    const size_t n = pop_.size();
    for (size_t i = 0; i < n; ++i) {
        if (pop_.sex[i] != Sex::Female) continue;
        Pcg32 rng = stream(world_.seed, SystemId::Reproduction, pop_.id[i], world_.tick);
        if (pop_.pregnantUntil[i] != 0) {
            if (pop_.pregnantUntil[i] > world_.tick) continue;
            Genome g = pop_.fetus[i];
            Sex sex = rng.chance(Fixed::ratio(1, 2)) ? Sex::Female : Sex::Male;
            LifeId motherId = pop_.id[i], fatherId = pop_.pregnantBy[i];
            uint16_t b = pop_.band[i];
            pop_.pregnantUntil[i] = 0;
            pop_.lastBirth[i] = world_.tick;
            size_t c = spawn(b, sex, world_.tick, g, motherId, fatherId);
            pop_.remember(i, {world_.tick, MemoryKind::Birth, static_cast<uint32_t>(pop_.id[c])});
            events_.push_back({world_.tick, EventKind::Birth, b, pop_.id[c], 0});
            if (rng.chance(Fixed::ratio(1, 100))) kill(i, DeathCause::Illness);
            continue;
        }
        Fixed age = ageYears(i);
        if (age < Fixed::fromInt(15) || age > Fixed::fromInt(42)) continue;
        size_t mate = indexOf(pop_.mate[i]);
        if (mate == SIZE_MAX || pop_.band[mate] != pop_.band[i]) continue;
        if (pop_.lastBirth[i] != 0 && world_.tick - pop_.lastBirth[i] < kTicksPerYear + kTicksPerYear / 2) continue;
        Fixed f = (pop_.genome[i].get(Fertility) + pop_.genome[mate].get(Fertility)) * Fixed::ratio(1, 2);
        // Crowding lengthens birth spacing (poorer nutrition, longer nursing): the main brake on growth.
        Fixed crowding = clamp01(Fixed::ratio(18, 10) - density_[pop_.band[i]]);
        int64_t chance = (Fixed::fromInt(5000) * (Fixed::ratio(5, 10) + f) * (Fixed::one() - Fixed::ratio(6, 10) * need(i, Hunger)) * crowding).toInt();
        if (!ppm(rng, chance)) continue;
        pop_.pregnantUntil[i] = world_.tick + 270 * kTicksPerDay;
        pop_.pregnantBy[i] = pop_.id[mate];
        pop_.fetus[i] = Genome::inherit(pop_.genome[i], pop_.genome[mate], rng);
    }
    if (pop_.size() != n) rebuildIndex();
}

void Simulation::mortality() {
    for (size_t i = 0; i < pop_.size(); ++i) {
        if (std::find(deadToday_.begin(), deadToday_.end(), i) != deadToday_.end()) continue;
        Pcg32 rng = stream(world_.seed, SystemId::Mortality, pop_.id[i], world_.tick);
        const int age = ageYears(i).toInt();
        int base = age < 1 ? 250 : age < 5 ? 60 : age < 15 ? 20 : age < 40 ? 30 : age < 50 ? 120 : age < 60 ? 400 : 1100;
        const Genome& g = pop_.genome[i];
        int64_t ageing = (Fixed::fromInt(base) * (Fixed::ratio(15, 10) - g.get(Longevity))).toInt();
        int64_t illness = (Fixed::fromInt(25) * (Fixed::ratio(13, 10) - Fixed::ratio(6, 10) * g.get(DiseaseResistance))).toInt();
        // Era 2: animals bring their sicknesses into the village (Belu, C055); boiled water helps (Wynna, C083).
        const uint32_t bc = bands_[pop_.band[i]].conditions;
        if (bc & CondHerds) illness = illness * 135 / 100;
        if ((bc & CondSettled) && bandKnows(pop_.band[i], memeId("tech.boiled_water"))) illness = illness * 75 / 100;
        // Needs only kill above a threshold, quadratically: a hard winter without fire is deadly, an ordinary day is not.
        auto excess = [](Fixed x, int thresholdPct) {
            Fixed e = x - Fixed::ratio(thresholdPct, 100);
            return e.raw > 0 ? e * e : Fixed::zero();
        };
        int64_t starve = (excess(need(i, Hunger), 40) * Fixed::fromInt(3000)).toInt();
        int64_t cold = (excess(need(i, Warmth), 45) * Fixed::fromInt(2000)).toInt();
        int64_t predator = (excess(need(i, Safety), 45) * Fixed::fromInt(2000)).toInt();

        if (ppm(rng, ageing)) kill(i, DeathCause::Age);
        else if (ppm(rng, illness)) kill(i, DeathCause::Illness);
        else if (ppm(rng, starve)) kill(i, DeathCause::Starvation);
        else if (ppm(rng, cold)) kill(i, DeathCause::Cold);
        else if (ppm(rng, predator)) kill(i, DeathCause::Predator);
    }

    // Grief and memory, then remove the dead (highest index first so indices stay valid).
    std::sort(deadToday_.begin(), deadToday_.end());
    deadToday_.erase(std::unique(deadToday_.begin(), deadToday_.end()), deadToday_.end());
    for (size_t d : deadToday_) {
        const LifeId dead = pop_.id[d];
        for (size_t i = 0; i < pop_.size(); ++i) {
            if (i == d) continue;
            if (pop_.mate[i] == dead || pop_.mother[i] == dead || pop_.father[i] == dead || pop_.mother[d] == pop_.id[i] ||
                pop_.father[d] == pop_.id[i])
                pop_.remember(i, {world_.tick, MemoryKind::DeathOfKin, static_cast<uint32_t>(dead)});
            if (pop_.mate[i] == dead) pop_.mate[i] = kNoLife;
        }
    }
    for (auto it = deadToday_.rbegin(); it != deadToday_.rend(); ++it) pop_.swapRemove(*it);
    if (!deadToday_.empty()) rebuildIndex();
    deadToday_.clear();
}

void Simulation::kill(size_t i, DeathCause cause) {
    if (std::find(deadToday_.begin(), deadToday_.end(), i) != deadToday_.end()) return;
    deadToday_.push_back(i);
    events_.push_back({world_.tick, EventKind::Death, pop_.band[i], pop_.id[i], static_cast<uint32_t>(cause)});
}

void Simulation::fission() {
    const size_t bandCount = bands_.size();
    for (size_t bi = 0; bi < bandCount; ++bi) {
        const uint16_t b = static_cast<uint16_t>(bi);
        const size_t size = members_[b].size();
        Pcg32 rng = stream(world_.seed, SystemId::Founding, 100 + b, world_.tick);
        // Bands split at about 50 people; villages hold together until about 150, then found a daughter village.
        const bool village = bands_[b].settled;
        Fixed chance = size > (village ? 150u : 50u) ? (village ? Fixed::ratio(1, 200) : Fixed::ratio(1, 100)) : Fixed::zero();
        if (bands_[b].resistance > Fixed::ratio(8, 10) && size > 12) chance += Fixed::ratio(3, 100);  // "The Split"
        if (!rng.chance(chance)) continue;

        // Reuse the slot of a band that died out, or open a new one.
        size_t slot = bands_.size();
        for (size_t k = 0; k < bands_.size(); ++k)
            if (members_[k].empty() && bands_[k].contactDaysLeft == 0) { slot = k; break; }
        if (slot == bands_.size() && bands_.size() >= kMaxBands) continue;
        const uint16_t nb = static_cast<uint16_t>(slot);
        Band fresh;
        fresh.index = nb;
        fresh.name = bands_[b].name + "-" + std::to_string(nb);
        fresh.materials = bands_[b].materials;
        if (village) {
            fresh.settled = true;
            fresh.settledAt = world_.tick;
            fresh.crisisAt = bands_[b].crisisAt;
        }
        std::vector<LifeId> leaving;
        for (size_t i : members_[b])
            if (rng.chance(Fixed::ratio(4, 10))) leaving.push_back(pop_.id[i]);
        // Families stay together: mates and young children follow.
        for (int pass = 0; pass < 2; ++pass)
            for (size_t i : members_[b]) {
                LifeId id = pop_.id[i];
                if (std::find(leaving.begin(), leaving.end(), id) != leaving.end()) continue;
                bool follows = std::find(leaving.begin(), leaving.end(), pop_.mate[i]) != leaving.end();
                if (ageYears(i) < Fixed::fromInt(14))
                    follows = std::find(leaving.begin(), leaving.end(), pop_.mother[i]) != leaving.end();
                if (follows) leaving.push_back(id);
            }
        if (leaving.size() < 6 || leaving.size() + 6 > size) continue;
        for (LifeId id : leaving) pop_.band[indexOf(id)] = nb;
        if (village) {  // the daughter village takes its share of the stores
            fresh.store = bands_[b].store * Fixed::ratio(static_cast<int64_t>(leaving.size()), static_cast<int64_t>(size));
            bands_[b].store -= fresh.store;
        }
        if (slot == bands_.size()) bands_.push_back(fresh);
        else bands_[slot] = fresh;
        rebuildIndex();
        bands_[nb].hasFire = bands_[b].hasFire && carriers(nb, memeId("tech.fire_keeping")) > 0;
        events_.push_back({world_.tick, EventKind::BandSplit, b, kNoLife, nb});
    }
}

void Simulation::trackMemes() {
    std::vector<std::vector<MemeId>> now(bands_.size());
    for (size_t i = 0; i < pop_.size(); ++i)
        for (const auto& h : pop_.memes[i]) now[pop_.band[i]].push_back(h.root);
    for (auto& band : bands_) {
        auto& cur = now[band.index];
        std::sort(cur.begin(), cur.end());
        cur.erase(std::unique(cur.begin(), cur.end()), cur.end());
        for (MemeId m : band.knownMemes)
            if (!std::binary_search(cur.begin(), cur.end(), m))
                events_.push_back({world_.tick, EventKind::MemeLost, band.index, kNoLife, m});
        band.knownMemes = std::move(cur);
    }
}

// ---------------------------------------------------------------------------
// Player influence
// ---------------------------------------------------------------------------
bool Simulation::teach(uint16_t band, MemeId meme) {
    const MemeDef* def = memes_.find(meme);
    if (band >= bands_.size() || !def || bands_[band].influence < Fixed::ratio(2, 10)) return false;
    bands_[band].influence -= Fixed::ratio(2, 10);
    bands_[band].resistance += Fixed::ratio(15, 100);
    const uint32_t serial = world_.influenceSerial++;
    rebuildIndex();
    for (size_t i : members_[band]) {
        if (ageYears(i) < Fixed::fromInt(3)) continue;
        Pcg32 rng = stream(world_.seed, SystemId::Influence, pop_.id[i], (world_.tick << 8) ^ serial);
        Fixed curiosity = pop_.genome[i].get(Curiosity);
        if (!rng.chance(Fixed::ratio(5, 10) * (Fixed::ratio(5, 10) + curiosity))) continue;  // not watching
        pop_.remember(i, {world_.tick, MemoryKind::StrangerTeaching, meme});
        bool prereqs = true;
        for (MemeId req : def->prerequisites) prereqs &= holdsRoot(i, req, Fixed::ratio(2, 10));
        if (!prereqs) continue;
        Fixed aptitude = (pop_.genome[i].get(SocialLearning) + unitToFixed(pop_.personality[i].openness)) * Fixed::ratio(1, 2);
        if (!rng.chance(Fixed::ratio(25, 100) * aptitude * (Fixed::one() - Fixed::ratio(6, 10) * def->complexity))) continue;
        learn(i, meme, fixedToUnit(Fixed::ratio(3, 10)));
    }
    events_.push_back({world_.tick, EventKind::Taught, band, kNoLife, meme});
    return true;
}

bool Simulation::inspire(LifeId life) {
    rebuildIndex();
    const size_t i = indexOf(life);
    if (i == SIZE_MAX) return false;
    Band& band = bands_[pop_.band[i]];
    if (band.influence < Fixed::ratio(25, 100)) return false;
    band.influence -= Fixed::ratio(25, 100);
    band.resistance += Fixed::ratio(1, 10);
    pop_.remember(i, {world_.tick, MemoryKind::Inspired, 0});
    events_.push_back({world_.tick, EventKind::Inspired, band.index, life, 0});
    return true;
}

bool Simulation::calm(uint16_t band) {
    if (band >= bands_.size() || bands_[band].influence < Fixed::ratio(3, 10)) return false;
    bands_[band].influence -= Fixed::ratio(3, 10);
    bands_[band].resistance = maxF(Fixed::zero(), bands_[band].resistance - Fixed::ratio(4, 10));
    events_.push_back({world_.tick, EventKind::Calmed, band, kNoLife, 0});
    return true;
}

bool Simulation::giftFire(uint16_t band) {
    if (band >= bands_.size() || bands_[band].influence < Fixed::ratio(3, 10)) return false;
    bands_[band].influence -= Fixed::ratio(3, 10);
    bands_[band].resistance += Fixed::ratio(1, 10);
    bands_[band].hasFire = true;
    bands_[band].conditions |= CondBandFire;
    rebuildIndex();
    for (size_t i : members_[band]) pop_.remember(i, {world_.tick, MemoryKind::StrangerFire, 0});
    events_.push_back({world_.tick, EventKind::FireGained, band, kNoLife, 2});
    events_.push_back({world_.tick, EventKind::FireGifted, band, kNoLife, 0});
    return true;
}

// ---------------------------------------------------------------------------
// Era progress
// ---------------------------------------------------------------------------
Era1Progress Simulation::era1Progress(uint16_t band) const {
    Era1Progress p;
    const Fixed stable = Fixed::ratio(4, 10);
    p.fireMakingCarriers = carriers(band, memeId("tech.fire_making"), stable);
    p.grammarCarriers = carriers(band, memeId("lang.pointing_grammar"), stable);
    p.riteOrStoryCarriers = std::max(carriers(band, memeId("belief.burial"), stable),
                                     carriers(band, memeId("story.origin"), stable));
    for (const auto& d : memes_.all()) {
        if (d.kind != MemeKind::Norm || root(d.id) != d.id) continue;
        if (carriers(band, d.id, stable) >= 10) ++p.stableNorms;
    }
    // Tools strong enough that summer and autumn leave food to spare (checked at any time of year).
    p.surplus = bandBonus(band, NeedHunger) >= Fixed::ratio(45, 100);
    return p;
}

}  // namespace radici::sim

// Era 2: the Transition crisis, villages, food stores, rites, raids, wars and peace
// (docs/eras/era-2-tribes-and-villages.md).
#include "radici/sim/simulation.hpp"

#include <algorithm>
#include <climits>

namespace radici::sim {

namespace {

Fixed maxF(Fixed a, Fixed b) { return a < b ? b : a; }
Fixed minF(Fixed a, Fixed b) { return a < b ? a : b; }
Fixed clampF(Fixed v, Fixed lo, Fixed hi) { return v < lo ? lo : (hi < v ? hi : v); }

constexpr Tick kAutoSettleAfter = 2 * kTicksPerYear;  // the band decides alone if the Immortal doesn't answer

int dayOfYear(Tick t) { return static_cast<int>((t % kTicksPerYear) / kTicksPerDay); }

}  // namespace

int Simulation::transitionPending() const {
    if (playerBand_ < 0) return -1;
    const Band& b = bands_[static_cast<size_t>(playerBand_)];
    return (!b.settled && b.crisisAt != 0) ? playerBand_ : -1;
}

int Simulation::governance(uint16_t band) const {
    const int chief = functionalCarriers(band, memeId("norm.chiefdom"));
    const int council = functionalCarriers(band, memeId("norm.council"));
    if (chief == 0 && council == 0) return 0;
    return council > chief ? 2 : 1;
}

void Simulation::founderVillage(uint16_t band, bool player) {
    Band& b = bands_[band];
    if (b.settled) return;
    b.settled = true;
    b.settledAt = world_.tick;
    b.store = Fixed::ratio(3, 10);  // what they carried and dried before the first winter
    if (player) world_.era = std::max<uint8_t>(world_.era, 2);
    events_.push_back({world_.tick, EventKind::Settled, band, kNoLife, player ? 1u : 0u});
}

bool Simulation::settle(uint16_t band) {
    if (band >= bands_.size() || bands_[band].settled || bands_[band].crisisAt == 0) return false;
    founderVillage(band, inPlayerLineage(band));
    return true;
}

void Simulation::eraTransitions() {
    const uint64_t day = world_.tick / kTicksPerDay;
    const MemeId cultivation = memeId("tech.cultivation");
    for (auto& band : bands_) {
        if (band.settled || members_[band.index].empty()) continue;
        // A band that learned to farm from a village settles down on its own.
        if (functionalCarriers(band.index, cultivation) >= 3) {
            if (band.crisisAt == 0) band.crisisAt = world_.tick;
            founderVillage(band.index, band.index == playerBand_);
            continue;
        }
        if (band.crisisAt == 0) {
            // Readiness is checked once a month; then the next climate shift brings the Transition crisis.
            if (day % 30 != static_cast<uint64_t>(band.index % 30)) continue;
            if (!era1Progress(band.index).ready()) continue;
            Pcg32 rng = stream(world_.seed, SystemId::Era, band.index, world_.tick);
            if (!rng.chance(Fixed::ratio(1, 12))) continue;
            band.crisisAt = world_.tick;
            world_.climateOffset = maxF(Fixed::fromInt(-1), world_.climateOffset - Fixed::ratio(25, 100));
            events_.push_back({world_.tick, EventKind::TransitionCrisis, band.index, kNoLife, 0});
            if (band.index != playerBand_) founderVillage(band.index, false);
        } else if (band.index == playerBand_ && band.crisisAt + kAutoSettleAfter <= world_.tick) {
            founderVillage(band.index, true);  // the Immortal didn't answer: the band settles without them
        } else if (band.index != playerBand_) {
            founderVillage(band.index, inPlayerLineage(band.index));
        }
    }
}

void Simulation::villages() {
    const Season season = seasonAt(world_.tick);
    const bool harvest = season == Season::Summer || season == Season::Autumn;
    const int doy = dayOfYear(world_.tick);
    const MemeId cult = memeId("tech.cultivation"), pottery = memeId("tech.pottery"),
                 granary = memeId("tech.granary"), property = memeId("norm.property"),
                 tally = memeId("tech.tally_sticks"), festival = memeId("belief.planting_festival"),
                 herding = memeId("tech.herding"), brewing = memeId("tech.brewing");

    for (auto& band : bands_) {
        if (members_[band.index].empty()) { band.store = Fixed::zero(); continue; }
        const Fixed density = band.index < density_.size() ? density_[band.index] : Fixed::one();
        // Baskets and pits hold one lean season; pots and a granary hold a reserve for a bad year.
        Fixed cap = Fixed::one();
        Fixed spoil = Fixed::ratio(2, 1000);
        if (bandKnows(band.index, pottery)) { cap += Fixed::ratio(4, 10); spoil = Fixed::ratio(15, 10000); }
        if (bandKnows(band.index, granary)) { cap += Fixed::ratio(6, 10); spoil = Fixed::ratio(5, 10000); }

        if (band.settled && harvest && bandKnows(band.index, cult)) {
            Fixed yield = Fixed::one();
            if (bandKnows(band.index, property)) yield += Fixed::ratio(25, 100);  // people work their own fields harder
            if (bandKnows(band.index, granary)) yield += Fixed::ratio(10, 100);
            if (bandKnows(band.index, tally)) yield += Fixed::ratio(10, 100);
            if (bandKnows(band.index, festival)) yield += Fixed::ratio(10, 100);
            if (bandKnows(band.index, herding)) yield += Fixed::ratio(15, 100);
            // Good and bad years: rain, pests, blight. A run of bad years is what starves a village.
            Pcg32 year = stream(world_.seed, SystemId::World, 2000 + band.index, world_.tick / kTicksPerYear);
            yield = yield * (Fixed::ratio(65, 100) + year.unit() * Fixed::ratio(7, 10));
            band.store += Fixed::ratio(1, 110) * yield / maxF(density, Fixed::ratio(7, 10));
        }
        if (!harvest && band.store > Fixed::zero()) {
            band.store -= Fixed::ratio(1, 182) * clampF(density, Fixed::ratio(5, 10), Fixed::ratio(15, 10));
        }
        band.store -= band.store * spoil;
        band.store = clampF(band.store, Fixed::zero(), cap);

        // The first day of famine each year is told as an event (the Transition crisis of era 2).
        if ((band.conditions & CondFamine) && band.settled) {
            bool already = false;
            for (auto it = events_.rbegin(); it != events_.rend() && it->tick + 200 * kTicksPerDay >= world_.tick; ++it)
                if (it->kind == EventKind::Famine && it->band == band.index) { already = true; break; }
            if (!already) {
                events_.push_back({world_.tick, EventKind::Famine, band.index, kNoLife, 0});
                for (size_t i : members_[band.index]) pop_.remember(i, {world_.tick, MemoryKind::Famine, 0});
            }
        }

        // Rites: the planting festival in early spring, the harvest feast once the village brews.
        if (band.settled && doy == 10 && bandKnows(band.index, festival)) {
            band.festivalDaysLeft = 7;
            events_.push_back({world_.tick, EventKind::Festival, band.index, kNoLife, 0});
        }
        if (band.settled && doy == 250 && bandKnows(band.index, brewing) && band.store > Fixed::ratio(3, 10)) {
            band.store -= Fixed::ratio(5, 100);
            events_.push_back({world_.tick, EventKind::Festival, band.index, kNoLife, 1});
        }
    }
}

void Simulation::raids() {
    bool anyVillage = false;
    for (const auto& b : bands_) anyVillage |= b.settled && !members_[b.index].empty();
    if (!anyVillage) return;  // era 1: bands avoid each other more than they fight

    const MemeId property = memeId("norm.property"), raiding = memeId("norm.raiding"),
                 peace = memeId("norm.peace_offering"), gifts = memeId("norm.gift_exchange"),
                 spear = memeId("tech.spear"), copper = memeId("tech.copper"),
                 horses = memeId("tech.horse_taming"), palisade = memeId("tech.palisade");

    auto strength = [&](uint16_t b, bool defending) {
        Fixed s;
        for (size_t i : members_[b]) {
            if (pop_.sex[i] != Sex::Male) continue;
            const Fixed age = ageYears(i);
            if (age < Fixed::fromInt(16) || age > Fixed::fromInt(45)) continue;
            s += Fixed::ratio(5, 10) + pop_.genome[i].get(Aggression);
        }
        Fixed mult = Fixed::one();
        if (bandKnows(b, spear)) mult += Fixed::ratio(2, 10);
        if (bandKnows(b, copper)) mult += Fixed::ratio(3, 10);
        if (bandKnows(b, horses) && !defending) mult += Fixed::ratio(3, 10);
        if (governance(b) == 1) mult += Fixed::ratio(1, 10);  // a war chief
        if (defending && bandKnows(b, palisade)) mult += Fixed::ratio(5, 10);
        if (b == playerBand_) mult += Fixed::ratio(25, 100);  // the Immortal fights at their side
        return s * mult;
    };

    for (auto& band : bands_) {
        const uint16_t b = band.index;
        if (members_[b].size() < 6) continue;
        if (band.peaceDaysLeft > 0) --band.peaceDaysLeft;
        if (band.raidCooldown > 0) --band.raidCooldown;
        if (band.enemy != Band::kNoBand && (band.enemy >= bands_.size() || members_[band.enemy].empty()))
            band.enemy = Band::kNoBand;

        // Tension: crowding, famine, property and a war chief push toward raids; councils and gifts pull back.
        Fixed dt = Fixed::zero() - Fixed::ratio(2, 1000);
        const Fixed density = b < density_.size() ? density_[b] : Fixed::one();
        if (density > Fixed::one()) dt += (density - Fixed::one()) * Fixed::ratio(1, 100);
        if (band.conditions & CondFamine) dt += Fixed::ratio(1, 100);
        if (bandKnows(b, property)) dt += Fixed::ratio(1, 1000);
        if (bandKnows(b, raiding)) dt += Fixed::ratio(2, 1000);
        const int gov = governance(b);
        if (gov == 1) dt += Fixed::ratio(1, 1000);
        if (gov == 2) dt -= Fixed::ratio(1, 1000);
        if (bandKnows(b, peace)) dt -= Fixed::ratio(1, 1000);
        if (bandKnows(b, gifts)) dt -= Fixed::ratio(5, 10000);
        if (band.peaceDaysLeft > 0) dt -= Fixed::ratio(3, 1000);
        band.tension = clamp01(band.tension + dt);

        Pcg32 rng = stream(world_.seed, SystemId::War, b, world_.tick);

        // Peace: a band that knows the peace offering may end a feud (Shen-Ka, C058).
        if (band.enemy != Band::kNoBand && band.tension < Fixed::ratio(8, 10) &&
            (bandKnows(b, peace) || bandKnows(band.enemy, peace)) && rng.chance(Fixed::ratio(1, 120))) {
            Band& other = bands_[band.enemy];
            band.peaceDaysLeft = other.peaceDaysLeft = static_cast<uint16_t>(3 * kDaysPerYear);
            band.tension = minF(band.tension, Fixed::ratio(2, 10));
            other.tension = minF(other.tension, Fixed::ratio(2, 10));
            events_.push_back({world_.tick, EventKind::PeaceMade, b, kNoLife, band.enemy});
            if (other.enemy == b) other.enemy = Band::kNoBand;
            band.enemy = Band::kNoBand;
            continue;
        }

        // A raid needs pressure, and either the custom of raiding or the despair of famine (Omo, C057).
        const Fixed threshold = Fixed::ratio(55, 100);
        if (band.tension <= threshold || band.raidCooldown > 0 || band.peaceDaysLeft > 0) continue;
        if (!bandKnows(b, raiding) && !(band.conditions & CondFamine)) continue;
        if (!rng.chance((band.tension - threshold) * Fixed::ratio(1, 40))) continue;

        uint16_t target = Band::kNoBand;
        if (band.enemy != Band::kNoBand && bands_[band.enemy].peaceDaysLeft == 0) {
            target = band.enemy;
        } else {
            Fixed bestStore = Fixed::fromInt(-1);
            for (int k = 0; k < 3 && bands_.size() > 1; ++k) {
                uint16_t t = static_cast<uint16_t>(rng.below(static_cast<uint32_t>(bands_.size() - 1)));
                if (t >= b) ++t;
                if (members_[t].empty() || bands_[t].peaceDaysLeft > 0) continue;
                if (bands_[t].store > bestStore) { bestStore = bands_[t].store; target = t; }
            }
        }
        if (target == Band::kNoBand) continue;

        Band& def = bands_[target];
        const Fixed a = strength(b, false), d = strength(target, true);
        if (a + d == Fixed::zero()) continue;
        const bool won = rng.chance(a / (a + d));

        // Fighters fall on both sides, more on the losing one.
        auto casualties = [&](uint16_t side, Fixed p) {
            for (size_t i : members_[side]) {
                if (pop_.sex[i] != Sex::Male) continue;
                const Fixed age = ageYears(i);
                if (age < Fixed::fromInt(16) || age > Fixed::fromInt(45)) continue;
                if (rng.chance(p)) kill(i, DeathCause::Violence);
            }
        };
        casualties(b, won ? Fixed::ratio(4, 100) : Fixed::ratio(14, 100));
        casualties(target, won ? Fixed::ratio(12, 100) : Fixed::ratio(4, 100));
        if (won) {
            const Fixed taken = def.store * Fixed::ratio(5, 10);
            def.store -= taken;
            band.store += taken;
        }
        for (size_t i : members_[target]) pop_.remember(i, {world_.tick, MemoryKind::Raided, b});
        def.lastRaided = world_.tick;
        def.tension = clamp01(def.tension + Fixed::ratio(3, 10));  // revenge
        def.enemy = b;
        band.tension = maxF(Fixed::zero(), band.tension - Fixed::ratio(3, 10));
        band.raidCooldown = 60;
        events_.push_back({world_.tick, EventKind::Raid, b, kNoLife, static_cast<uint32_t>(target) | (won ? 0x10000u : 0u)});

        // Three raids between the same two bands within five years: a war.
        int raidsBetween = 0;
        bool warAlready = false;
        for (auto it = events_.rbegin(); it != events_.rend() && it->tick + 5 * kTicksPerYear >= world_.tick; ++it) {
            const bool pair = (it->band == b && (it->a & 0xFFFF) == target) || (it->band == target && (it->a & 0xFFFF) == b);
            if (it->kind == EventKind::Raid && pair) ++raidsBetween;
            if ((it->kind == EventKind::WarBegan || it->kind == EventKind::PeaceMade || it->kind == EventKind::Mediated) && pair) {
                warAlready = it->kind == EventKind::WarBegan;
                break;
            }
        }
        if (raidsBetween >= 3 && !warAlready) events_.push_back({world_.tick, EventKind::WarBegan, b, kNoLife, target});
    }
}

bool Simulation::mediate(uint16_t a, uint16_t b) {
    if (a >= bands_.size() || b >= bands_.size() || a == b) return false;
    const int pb = playerBand_;
    if (pb < 0) return false;
    Band& mine = bands_[static_cast<size_t>(pb)];
    if (mine.influence < Fixed::ratio(4, 10)) return false;
    mine.influence -= Fixed::ratio(4, 10);
    mine.resistance += Fixed::ratio(1, 10);
    for (uint16_t x : {a, b}) {
        Band& band = bands_[x];
        band.tension = minF(band.tension, Fixed::ratio(2, 10));
        band.peaceDaysLeft = static_cast<uint16_t>(2 * kDaysPerYear);
        if (band.enemy == a || band.enemy == b) band.enemy = Band::kNoBand;
    }
    events_.push_back({world_.tick, EventKind::Mediated, a, kNoLife, b});
    return true;
}

Era2Progress Simulation::era2Progress() const {
    Era2Progress p;
    const Fixed stable = Fixed::ratio(4, 10);
    const MemeId marks = memeId("lang.clay_marks"), chief = memeId("norm.chiefdom"),
                 council = memeId("norm.council"), sacred = memeId("belief.sacred_place");
    for (const auto& b : bands_) {
        if (!b.settled || !inPlayerLineage(b.index)) continue;
        const int size = static_cast<int>(bandSize(b.index));
        if (size == 0) continue;
        ++p.villages;
        p.largestVillage = std::max(p.largestVillage, size);
        p.clayMarksCarriers = std::max(p.clayMarksCarriers, carriers(b.index, marks, stable));
        p.governanceCarriers = std::max(p.governanceCarriers,
                                        std::max(carriers(b.index, chief, stable), carriers(b.index, council, stable)));
        p.sacredPlaceCarriers = std::max(p.sacredPlaceCarriers, carriers(b.index, sacred, stable));
    }
    return p;
}

}  // namespace radici::sim

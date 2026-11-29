// The personal story up to the engagement (docs/eras/era-2-tribes-and-villages.md §9).
// Moments are authored; when they happen is decided by the simulation and by the player.
#include "radici/sim/simulation.hpp"

#include <algorithm>

namespace radici::sim {

namespace {

Fixed clampPoints(Fixed v) {
    if (v < Fixed::zero()) return Fixed::zero();
    if (Fixed::fromInt(100) < v) return Fixed::fromInt(100);
    return v;
}
Fixed pts(int v) { return Fixed::fromInt(v); }

constexpr uint32_t kMeetingMinutes = 570;        // 9 h 30: the Meeting waits for a winter after this
constexpr uint32_t kMeetingLatestMinutes = 720;  // 12 h: it happens whatever the season
constexpr Tick kNeglectAfter = 30 * kTicksPerDay;

}  // namespace

const std::vector<MomentDef>& storyMoments() {
    using M = MomentId;
    using S = StoryStage;
    // Choice 0 is always the warmest answer. Deltas: affection, trust, respect, safety, resentment.
    static const std::vector<MomentDef> t = {
        {M::TheMeeting, "moment.the_meeting", S::NotMet, M::None, 0, 0, 0, 0, CondCold, 0,
         {{"tend_her_wound", 8, 10, 5, 10, 0}, {"leave_food_and_step_back", 4, 12, 8, 12, 0},
          {"call_the_band", -2, -5, 0, -10, 3}}},
        {M::SharedFood, "moment.shared_food", S::Trust, M::TheMeeting, 20, 0, 0, 0, 0, 40,
         {{"cook_for_her", 6, 6, 2, 4, 0}, {"let_her_choose_first", 4, 8, 4, 4, 0}, {"eat_apart", -1, 2, 0, 2, 0}}},
        {M::FirstCommonWord, "moment.first_common_word", S::Trust, M::SharedFood, 30, 0, 20, 30, 0, 60,
         {{"say_her_name", 8, 6, 4, 2, 0}, {"teach_her_the_bands_word", 4, 4, 6, 2, 0}, {"laugh_at_her_accent", -3, -2, -2, -2, 2}}},
        {M::HerPeople, "moment.her_people", S::Trust, M::FirstCommonWord, 60, 30, 35, 0, 0, 90,
         {{"bow_to_her_elders", 4, 10, 10, 4, 0}, {"bring_a_gift", 6, 6, 4, 2, 0}, {"ask_about_their_magic", 2, 0, -2, 0, 1}}},
        {M::DefendingTheGrove, "moment.defending_the_grove", S::Trust, M::HerPeople, 90, 30, 40, 0, 0, 0,
         {{"fight_at_her_side", 6, 10, 10, 8, 0}, {"shield_her", 8, 6, 0, 10, 0}, {"let_her_fight_alone", -4, -6, 4, -6, 4}}},
        {M::VillageSongs, "moment.village_songs", S::Courtship, M::None, 30, 0, 0, 50, CondSettled, 60,
         {{"sing_with_her", 8, 4, 4, 2, 0}, {"listen", 4, 2, 4, 2, 0}, {"leave_the_fire", -2, 0, 0, 0, 1}}},
        {M::TheHoneyGift, "moment.the_honey_gift", S::Courtship, M::VillageSongs, 40, 45, 0, 0, CondStore, 90,
         {{"give_it_in_secret", 8, 2, 2, 2, 0}, {"give_it_before_the_village", 6, 0, 4, 0, 0}, {"keep_it", -2, 0, 0, 0, 1}}},
        {M::JourneyToTheSea, "moment.journey_to_the_sea", S::Courtship, M::VillageSongs, 60, 50, 45, 0, 0, 120,
         {{"walk_with_her_to_the_shore", 10, 6, 4, 4, 0}, {"race_her_into_the_waves", 8, 4, 2, 2, 0}, {"turn_back_halfway", -4, -2, 0, 0, 3}}},
        {M::PlantingFestival, "moment.planting_festival", S::Courtship, M::VillageSongs, 30, 0, 0, 0, CondFestival, 7,
         {{"dance_with_her", 10, 4, 4, 4, 0}, {"watch_her_dance", 6, 2, 4, 2, 0}, {"leave_early", -4, -2, 0, 0, 3}}},
        {M::TheQuarrel, "moment.the_quarrel", S::Courtship, M::PlantingFestival, 40, 0, 0, 0, 0, 0,
         {{"take_her_side", -2, 4, 6, -2, 6}, {"ask_for_time", -4, 2, 2, -2, 8}, {"take_the_villages_side", -8, -4, 2, -4, 14}}},
        {M::Reconciliation, "moment.reconciliation", S::Courtship, M::TheQuarrel, 15, 0, 0, 0, 0, 0,
         {{"say_you_were_wrong", 8, 8, 4, 6, -12}, {"walk_her_to_the_grove", 10, 6, 2, 4, -10}, {"explain_yourself", 2, 2, 4, 2, -5}}},
        {M::TheRoundHouse, "moment.the_round_house", S::Courtship, M::VillageSongs, 60, 60, 0, 0, CondSettled, 120,
         {{"build_it_together", 8, 6, 4, 6, 0}, {"let_her_choose_the_place", 6, 6, 6, 6, 0}, {"build_it_alone", 2, 0, 2, 2, 0}}},
    };
    return t;
}

const MomentDef* findMoment(MomentId id) {
    for (const auto& m : storyMoments())
        if (m.id == id) return &m;
    return nullptr;
}

bool StoryState::livedMoment(MomentId m) const {
    for (const auto& r : lived)
        if (r.moment == m && r.outcome > 0) return true;
    return false;
}

const MomentRecord* StoryState::record(MomentId m) const {
    for (auto it = lived.rbegin(); it != lived.rend(); ++it)
        if (it->moment == m) return &*it;
    return nullptr;
}

// ---------------------------------------------------------------------------
// The Immortal's side of the story
// ---------------------------------------------------------------------------
void Simulation::setPhotoCharacters(bool immortalFromPhoto, bool elfFromPhoto) {
    // The photo mark can be set, never removed (design doc §3.7, §9.6).
    story_.immortalFromPhoto |= immortalFromPhoto;
    story_.elfFromPhoto |= elfFromPhoto;
}

void Simulation::addPlayTime(uint32_t minutes) { story_.playMinutes += minutes; }

void Simulation::spendTimeTogether() {
    if (story_.stage == StoryStage::NotMet || story_.hasLeft()) return;
    if (story_.lastTogether / kTicksPerDay == world_.tick / kTicksPerDay) return;  // once a day
    story_.lastTogether = world_.tick;
    story_.sharedLanguage = clamp01(story_.sharedLanguage + Fixed::ratio(4, 1000));
    // Days side by side build familiarity; the deeper steps come from the Moments.
    if (story_.bond.affection < pts(60)) story_.bond.affection = clampPoints(story_.bond.affection + Fixed::ratio(3, 100));
    if (story_.bond.trust < pts(55)) story_.bond.trust = clampPoints(story_.bond.trust + Fixed::ratio(3, 100));
    story_.bond.resentment = clampPoints(story_.bond.resentment - Fixed::ratio(1, 10));
}

void Simulation::applyBond(const MomentChoice& c) {
    Bond& b = story_.bond;
    b.affection = clampPoints(b.affection + pts(c.affection));
    b.trust = clampPoints(b.trust + pts(c.trust));
    b.respect = clampPoints(b.respect + pts(c.respect));
    b.safety = clampPoints(b.safety + pts(c.safety));
    b.resentment = clampPoints(b.resentment + pts(c.resentment));
}

void Simulation::endMoment(uint8_t outcome) {
    const MomentId m = story_.pending;
    story_.lived.push_back({m, outcome, world_.tick});
    story_.pending = MomentId::None;
    story_.lastMoment = world_.tick;
    if (outcome == 0) {
        story_.bond.affection = clampPoints(story_.bond.affection - pts(3));
        story_.bond.resentment = clampPoints(story_.bond.resentment + pts(2));
        events_.push_back({world_.tick, EventKind::MomentMissed, 0, kNoLife, static_cast<uint32_t>(m)});
    } else {
        story_.lastTogether = world_.tick;
        events_.push_back({world_.tick, EventKind::MomentLived, 0, kNoLife,
                           static_cast<uint32_t>(m) | (static_cast<uint32_t>(outcome - 1) << 16)});
    }
}

bool Simulation::answerMoment(int choice) {
    const MomentDef* def = findMoment(story_.pending);
    if (!def || choice < 0 || choice >= static_cast<int>(def->choices.size())) return false;
    applyBond(def->choices[static_cast<size_t>(choice)]);
    if (def->id == MomentId::TheMeeting) {
        story_.stage = StoryStage::Trust;
        story_.metAt = world_.tick;
    }
    endMoment(static_cast<uint8_t>(choice + 1));
    return true;
}

bool Simulation::postponeMoment() {
    const MomentDef* def = findMoment(story_.pending);
    if (!def) return false;
    // Not now. A Moment that can be missed is recorded as missed; the others come back after a while.
    if (def->windowDays > 0) {
        endMoment(0);
    } else {
        story_.pending = MomentId::None;
        story_.lastMoment = world_.tick;
    }
    return true;
}

bool Simulation::canPropose() const {
    const StoryState& s = story_;
    if (s.stage != StoryStage::Courtship || s.hasLeft() || s.pending != MomentId::None) return false;
    if (!s.livedMoment(MomentId::PlantingFestival) || !s.livedMoment(MomentId::Reconciliation)) return false;
    const Bond& b = s.bond;
    return b.affection >= pts(70) && b.trust >= pts(65) && b.safety >= pts(60) && b.resentment <= pts(30);
}

ProposalAnswer Simulation::propose(ProposalPlace place, ProposalWords words, ProposalGift gift) {
    if (story_.stage != StoryStage::Courtship || story_.hasLeft()) return ProposalAnswer::Unavailable;
    if (!canPropose()) {
        // "Not yet": tender, never a penalty. The relationship goes on and the player can ask again.
        story_.bond.affection = clampPoints(story_.bond.affection + pts(1));
        return ProposalAnswer::NotYet;
    }
    // The staging matters to her: places and gifts that echo what they lived together.
    Bond& b = story_.bond;
    if (place == ProposalPlace::Sea && story_.livedMoment(MomentId::JourneyToTheSea)) b.affection = clampPoints(b.affection + pts(5));
    if (place == ProposalPlace::Grove && story_.livedMoment(MomentId::HerPeople)) b.respect = clampPoints(b.respect + pts(5));
    if (place == ProposalPlace::FestivalGround && story_.livedMoment(MomentId::PlantingFestival)) b.affection = clampPoints(b.affection + pts(3));
    if (words == ProposalWords::HerLanguage) b.respect = clampPoints(b.respect + pts(5));
    if (words == ProposalWords::Promise) b.trust = clampPoints(b.trust + pts(3));
    if (gift == ProposalGift::Honey && story_.livedMoment(MomentId::TheHoneyGift)) b.affection = clampPoints(b.affection + pts(3));
    if (gift == ProposalGift::WovenCloth || gift == ProposalGift::CarvedStone) b.respect = clampPoints(b.respect + pts(2));
    story_.stage = StoryStage::Engaged;  // from here on the story is free
    story_.engagedAt = world_.tick;
    story_.lastTogether = world_.tick;
    events_.push_back({world_.tick, EventKind::Engaged, 0, kNoLife,
                       static_cast<uint32_t>(place) | (static_cast<uint32_t>(words) << 8) | (static_cast<uint32_t>(gift) << 16)});
    return ProposalAnswer::Yes;
}

IntimacyAnswer Simulation::askForIntimacy() {
    if (story_.stage != StoryStage::Engaged || story_.hasLeft()) return IntimacyAnswer::Unavailable;
    // Asking again on the day she said no is pressure: it counts as abuse (design doc §3.7).
    if (story_.lastRefusal != 0 && story_.lastRefusal + kTicksPerDay > world_.tick) {
        harm(Harm::Pressure);
        return IntimacyAnswer::NotTonight;
    }
    const Bond& b = story_.bond;
    Fixed will = b.affection * Fixed::ratio(35, 100) + b.trust * Fixed::ratio(25, 100) + b.safety * Fixed::ratio(30, 100) -
                 b.resentment * Fixed::ratio(6, 10);
    if (playerBand_ >= 0 && (bands_[static_cast<size_t>(playerBand_)].conditions & (CondRecentDeath | CondRaided)))
        will -= pts(10);  // grief, a battle
    Pcg32 rng = stream(world_.seed, SystemId::Story, 1, (world_.tick << 8) ^ world_.influenceSerial++);
    will += rng.signedUnit() * pts(15);  // her mood tonight
    if (will < pts(45)) {
        story_.lastRefusal = world_.tick;
        events_.push_back({world_.tick, EventKind::ElfDeclined, 0, kNoLife, 0});
        return IntimacyAnswer::NotTonight;
    }
    story_.lastTogether = world_.tick;
    // A character made from a photo never appears in an intimate scene: the game shows a time skip.
    if (story_.immortalFromPhoto || story_.elfFromPhoto) return IntimacyAnswer::TimeSkipOnly;
    return IntimacyAnswer::Yes;
}

void Simulation::harm(Harm kind) {
    if (story_.stage == StoryStage::NotMet) return;
    struct Cost { int safety, trust, affection, resentment; };
    static const Cost costs[] = {
        {-20, -12, -8, 15},   // Hit
        {-12, -8, -4, 10},    // Threaten
        {-8, -6, -6, 10},     // Humiliate
        {-20, -15, -10, 15},  // HarmHerPeople
        {-12, -8, -4, 8},     // Pressure
    };
    const Cost& c = costs[static_cast<int>(kind)];
    Bond& b = story_.bond;
    b.safety = clampPoints(b.safety + pts(c.safety));
    b.trust = clampPoints(b.trust + pts(c.trust));
    b.affection = clampPoints(b.affection + pts(c.affection));
    b.resentment = clampPoints(b.resentment + pts(c.resentment));
    ++story_.abuses;
    events_.push_back({world_.tick, EventKind::Harmed, 0, kNoLife, static_cast<uint32_t>(kind)});
    // Abuse breaks her devotion: she leaves (design doc §3.3). She survives and can be met again.
    if (!story_.hasLeft() && story_.abuses >= 3 && b.safety < pts(15)) {
        story_.leftAt = world_.tick;
        story_.pending = MomentId::None;
        events_.push_back({world_.tick, EventKind::ElfLeft, 0, kNoLife, 0});
    }
}

bool Simulation::atone() {
    if (!story_.hasLeft()) return false;
    if (story_.lastTogether / kTicksPerDay == world_.tick / kTicksPerDay) return false;  // once a day
    story_.lastTogether = world_.tick;
    // Long and hard: she remembers. Safety climbs slowly; resentment barely moves.
    story_.bond.safety = clampPoints(story_.bond.safety + Fixed::ratio(1, 5));
    story_.bond.resentment = clampPoints(story_.bond.resentment - Fixed::ratio(1, 50));
    if (story_.bond.safety >= pts(50) && story_.leftAt + 2 * kTicksPerYear <= world_.tick) {
        story_.leftAt = 0;
        story_.abuses = 0;
        events_.push_back({world_.tick, EventKind::ElfReturned, 0, kNoLife, 0});
    }
    return true;
}

// ---------------------------------------------------------------------------
// Daily story update
// ---------------------------------------------------------------------------
void Simulation::updateStory() {
    StoryState& s = story_;
    if (s.hasLeft()) return;

    if (s.stage != StoryStage::NotMet) {
        s.sharedLanguage = clamp01(s.sharedLanguage + Fixed::ratio(5, 10000));
        // Neglect makes her sad and distant, never gone (design doc §3.3).
        if (s.lastTogether + kNeglectAfter < world_.tick) {
            if (s.bond.affection > pts(25)) s.bond.affection = clampPoints(s.bond.affection - Fixed::ratio(1, 20));
            if (s.bond.resentment < pts(40)) s.bond.resentment = clampPoints(s.bond.resentment + Fixed::ratio(1, 50));
        }
    }

    // Trust becomes courtship once the Immortal's band lives in a village and she has shown them her people.
    if (s.stage == StoryStage::Trust && world_.era >= 2 && s.livedMoment(MomentId::HerPeople)) s.stage = StoryStage::Courtship;

    // After the engagement the story is free: no more scripted Moments. She may still seek closeness herself.
    if (s.stage == StoryStage::Engaged) {
        if (s.lastTogether + 3 * kTicksPerDay >= world_.tick && s.bond.affection >= pts(75) && s.bond.safety >= pts(70) &&
            s.bond.resentment <= pts(20)) {
            Pcg32 rng = stream(world_.seed, SystemId::Story, 2, world_.tick);
            if (rng.chance(Fixed::ratio(1, 40))) events_.push_back({world_.tick, EventKind::ElfInitiates, 0, kNoLife, 0});
        }
        return;
    }

    // A pending Moment whose window closed is missed.
    if (s.pending != MomentId::None) {
        const MomentDef* def = findMoment(s.pending);
        if (def && def->windowDays > 0 && s.pendingSince + def->windowDays * kTicksPerDay <= world_.tick) endMoment(0);
        return;
    }
    offerMoments();
}

void Simulation::offerMoments() {
    StoryState& s = story_;
    if (playerBand_ < 0) return;
    const Band& band = bands_[static_cast<size_t>(playerBand_)];

    for (const auto& m : storyMoments()) {
        if (m.stage != s.stage || s.livedMoment(m.id)) continue;
        // A missed Moment comes back once; after a second miss it is gone for this run.
        int misses = 0;
        for (const auto& r : s.lived) misses += (r.moment == m.id && r.outcome == 0);
        if (misses >= 2) continue;
        if (m.after != MomentId::None && !s.livedMoment(m.after)) continue;
        if (s.lastMoment != 0 && s.lastMoment + m.minDaysAfterPrevious * kTicksPerDay > world_.tick) continue;
        if (s.bond.affection < pts(m.minAffection) || s.bond.trust < pts(m.minTrust)) continue;
        if (s.sharedLanguage < Fixed::ratio(m.minLanguagePct, 100)) continue;

        uint32_t need = m.conditions;
        if (m.id == MomentId::TheMeeting) {
            if (s.playMinutes < kMeetingMinutes) continue;
            if (s.playMinutes >= kMeetingLatestMinutes) need = 0;  // it happens whatever the season
        }
        // A village that never learns the planting festival still gathers for its first good harvest.
        if (m.id == MomentId::PlantingFestival && !bandKnows(band.index, memeId("belief.planting_festival")) &&
            band.settledAt + 3 * kTicksPerYear <= world_.tick)
            need = CondStore;
        if ((band.conditions & need) != need) continue;
        // The quarrel needs fields cutting into the forest.
        if (m.id == MomentId::TheQuarrel && !bandKnows(band.index, memeId("tech.cultivation"))) continue;

        s.pending = m.id;
        s.pendingSince = world_.tick;
        events_.push_back({world_.tick, EventKind::MomentOffered, band.index, kNoLife, static_cast<uint32_t>(m.id)});
        return;
    }
}

}  // namespace radici::sim

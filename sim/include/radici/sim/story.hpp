// The personal story: the Immortal and the elf, from the Meeting to the engagement (design doc §3,
// docs/eras/era-2-tribes-and-villages.md §9). After the engagement the story is free: no more scripted Moments
// until later eras add them, only the open life the two of them share.
#pragma once

#include "radici/sim/core.hpp"

#include <cstdint>
#include <vector>

namespace radici::sim {

// Values are stored in saves: append only.
enum class StoryStage : uint8_t {
    NotMet,     // she is hidden in the world until the Meeting (~hour 10, era 1)
    Trust,      // era 1–2: first contact, a shared language, protecting her people
    Courtship,  // era 2, once the band lives in a village
    Engaged,    // the proposal was accepted: the story is free from here on
};

// Authored Moments up to the engagement. Values are stored in saves: append only.
enum class MomentId : uint16_t {
    None = 0,
    TheMeeting,          // era 1, fixed, ~hour 10, a winter hunt: she is wounded
    SharedFood,          // trust
    FirstCommonWord,     // trust: the first word the two of them both use
    HerPeople,           // trust: she shows the hidden grove of her people
    DefendingTheGrove,   // trust: a danger to her people; fighting at her side
    VillageSongs,        // courtship: Mirrin (C079) teaches her the village songs
    TheHoneyGift,        // courtship: Mosse's (C095) honey
    JourneyToTheSea,     // courtship: one of her own goals, "to see the sea"
    PlantingFestival,    // courtship: the festival of the village, Valla (C059)
    TheQuarrel,          // courtship: the fields eat the elven forest; Iorveth-Nal (C088)
    Reconciliation,      // courtship: after the quarrel
    TheRoundHouse,       // courtship: Adu (C080) builds the house they will share
    kCount,
};

// The Bond model of design doc §3.3, each axis 0..100.
struct Bond {
    Fixed affection = Fixed::fromInt(20);
    Fixed trust = Fixed::fromInt(10);
    Fixed respect = Fixed::fromInt(20);
    Fixed safety = Fixed::fromInt(50);
    Fixed resentment = Fixed::zero();
};

struct MomentRecord {
    MomentId moment = MomentId::None;
    uint8_t outcome = 0;  // 0 = missed, 1.. = the player's choice + 1
    Tick tick = 0;
};

// What the player may stage the proposal with (design doc §3.2: "place, words, gift").
enum class ProposalPlace : uint8_t { Village, Grove, Sea, FestivalGround };
enum class ProposalWords : uint8_t { Simple, Promise, HerLanguage };
enum class ProposalGift : uint8_t { None, Honey, CarvedStone, WovenCloth, Flowers };

enum class ProposalAnswer : uint8_t { Yes, NotYet, Unavailable };
// Her answer to closeness after the engagement (design doc §3.7). The game layer decides how a "Yes" is shown
// (Explicit / Fade to black / Off); the simulation only knows whether both want it.
enum class IntimacyAnswer : uint8_t { Yes, NotTonight, TimeSkipOnly, Unavailable };
// Abuse (design doc §3.3): never rewarded, always remembered.
enum class Harm : uint8_t { Hit, Threaten, Humiliate, HarmHerPeople, Pressure };

struct StoryState {
    StoryStage stage = StoryStage::NotMet;
    Bond bond;
    Fixed sharedLanguage;            // 0..1: how well they understand each other
    uint32_t playMinutes = 0;        // real play time, fed by the game (the Meeting is at ~10 h)
    MomentId pending = MomentId::None;
    Tick pendingSince = 0;
    Tick lastMoment = 0;             // when the last Moment ended
    Tick lastTogether = 0;           // the last day they spent time together
    Tick metAt = 0;
    Tick engagedAt = 0;
    Tick leftAt = 0;                 // she left after abuse (0 = she is with the Immortal)
    Tick lastRefusal = 0;            // her last "not tonight"
    uint16_t abuses = 0;
    bool immortalFromPhoto = false;  // a photo-based character never appears in an intimate scene
    bool elfFromPhoto = false;
    std::vector<MomentRecord> lived;

    bool free() const { return stage == StoryStage::Engaged; }
    bool hasLeft() const { return leftAt != 0; }
    bool livedMoment(MomentId m) const;
    const MomentRecord* record(MomentId m) const;
};

struct MomentChoice {
    const char* key;
    int affection, trust, respect, safety, resentment;  // Bond deltas, in points
};

struct MomentDef {
    MomentId id;
    const char* key;
    StoryStage stage;               // stage in which it can happen
    MomentId after;                 // must have been lived (not missed) first, None = no order
    uint16_t minDaysAfterPrevious;  // since the last Moment
    int minAffection, minTrust;
    int minLanguagePct;
    uint32_t conditions;            // ConditionBit mask on the Immortal's band
    uint16_t windowDays;            // offered for this long, then missed (0 = waits for the player)
    std::vector<MomentChoice> choices;  // choice 0 is the warmest; the stand-in Immortal picks it
};

const std::vector<MomentDef>& storyMoments();
const MomentDef* findMoment(MomentId id);

}  // namespace radici::sim

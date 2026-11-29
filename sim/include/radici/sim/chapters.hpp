// "Start at…": begin a new game right before a key event (docs/eras/era-2-tribes-and-villages.md §11).
// The world is not faked: its history is simulated from the seed with a stand-in Immortal (autopilot.hpp),
// so the band, its ideas, its dead and its feuds are the ones that history produced.
#pragma once

#include "radici/sim/simulation.hpp"

#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace radici::sim {

// Values are shown in the menu and stored in settings: append only.
enum class Chapter : uint8_t {
    Beginning,         // era 1, day 1: the Immortal wakes alone
    TheMeeting,        // era 1, ~hour 10: the winter hunt where the Immortal finds her
    TheSettlement,     // end of era 1: the climate shift; settle (era 2 begins)
    PlantingFestival,  // era 2: the festival of the courtship
    TheEngagement,     // era 2: she is ready; the player stages the proposal
    FreeLife,          // era 2: just engaged; from here the game is free
};

struct ChapterInfo {
    Chapter id;
    const char* key;
    const char* title;
    const char* blurb;     // menu text: what the player starts right before (spoiler-light)
    int typicalPlayHours;  // where it falls in a story run
};

const std::vector<ChapterInfo>& chapters();
const ChapterInfo* findChapter(const std::string& key);

struct ChapterStart {
    uint64_t seed = 1;
    Chapter chapter = Chapter::Beginning;
    bool immortalFromPhoto = false;
    bool elfFromPhoto = false;
    int maxYears = 450;   // per attempt
    int attempts = 3;     // a history that never gets there is replayed from a derived seed
};

struct ChapterReport {
    uint64_t worldSeed = 0;  // the seed of the history that was kept
    int attempts = 0;
    int yearsSimulated = 0;
    bool reached = false;    // false: the last attempt ran out of years (should not happen; see tests)
};

// Builds the world for a chapter. `progress` (optional) is called once per simulated year, for a loading screen
// that writes the Chronicle while the history plays.
std::optional<Simulation> startAtChapter(const ChapterStart& start, ChapterReport* report = nullptr,
                                         const std::function<void(int year, const Simulation&)>& progress = {});

// True when the world stands right before the chapter's event.
bool atChapter(const Simulation& s, Chapter chapter);

}  // namespace radici::sim

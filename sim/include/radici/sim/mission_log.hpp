// What the world remembers of the missions played. Saved in the optional MISN chunk (see save.cpp).
#pragma once

#include "radici/sim/core.hpp"

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

namespace radici::sim {

struct MissionRecord {
    uint32_t mission = 0;   // contentId of the mission id ("E1-M01")
    uint32_t ending = 0;    // contentId of the ending id
    Tick tick = 0;          // when it ended
    uint32_t seconds = 0;   // real play time
    uint16_t setbacks = 0;
};

// Enough to resume a mission at the start of its current phase.
struct MissionCheckpoint {
    uint32_t mission = 0;   // 0 = no mission in progress
    uint32_t phase = 0;
    int32_t x = 0, y = 0;
    int32_t clockMs = 0, playedMs = 0;
    Fixed warmth = Fixed::one();
    uint32_t setbacks = 0, seen = 0;
    std::vector<std::pair<std::string, int32_t>> items;
    std::vector<int32_t> used;              // per entity instance
    std::vector<std::string> doneOptional, choices;
};

struct MissionLog {
    std::vector<MissionRecord> records;
    std::vector<std::pair<std::string, int32_t>> trust;  // roster id or "band" -> points, sorted by id
    std::vector<std::string> skills;
    MissionCheckpoint checkpoint;

    bool empty() const { return records.empty() && trust.empty() && skills.empty() && checkpoint.mission == 0; }
    bool played(uint32_t mission) const;
    int32_t trustOf(const std::string& who) const;
    void addTrust(const std::string& who, int32_t points);
};

}  // namespace radici::sim

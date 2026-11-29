// A stand-in Immortal that plays gently: used by the balancing runner and to generate the history of a world
// when a new game starts at a later chapter (chapters.hpp).
#pragma once

#include "radici/sim/simulation.hpp"

namespace radici::sim {

struct AutopilotOptions {
    bool influence = true;           // gift of fire, two demonstrations, inspire and calm (era 1 spec §12)
    bool guided = false;             // also teach the era's key ideas when the band lacks them (chapter starts)
    bool story = true;               // spend time with her, answer every Moment warmly, propose when she is ready
    bool propose = true;             // false: stop short of the proposal (the player stages it)
    uint32_t playMinutesPerYear = 20;  // real play time an in-game year stands for (the Meeting is at ~10 h)
};

class Autopilot {
public:
    explicit Autopilot(AutopilotOptions options = {}) : o_(options) {}
    // Call once per in-game day, before the simulation runs that day.
    void day(Simulation& s);

private:
    void yearly(Simulation& s, int year);
    AutopilotOptions o_;
    uint64_t days_ = 0;
};

}  // namespace radici::sim

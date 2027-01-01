// A simple player that can finish any mission script. Tests use it to prove that every mission can be played to
// its end; the game uses it for an unattended run of the real thing (-RadiciAutoplay).
#pragma once

#include "radici/sim/missions.hpp"

namespace radici::sim {

struct MissionBotStyle {
    bool careful = true;    // crouches near people and animals, goes back to cover when they come close
    bool curious = false;   // also does the optional objectives
    bool clumsy = false;    // tries every option of a choice, the wrong ones first
    int32_t option = 0;     // which of the options that work it picks
};

class MissionBot {
public:
    explicit MissionBot(MissionBotStyle style = {}) : style_(style) {}
    // Where the player should be `ms` from now and which keys are down. Answers choices by itself.
    MissionInput play(MissionRun& run, int32_t ms);

private:
    MissionPos cover(const MissionRun& run, MissionPos around, int32_t within, bool& found) const;
    MissionBotStyle style_;
};

}  // namespace radici::sim

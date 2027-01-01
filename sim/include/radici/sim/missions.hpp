// Playable missions (docs/05-missions.md): the script of a mission as data, and the runtime that plays it.
//
// The runtime is the referee. The game layer (Unreal) moves the player and draws the world; everything that
// decides a mission (who sees whom, warmth, items, objectives, checkpoints, endings) happens here, in whole
// numbers and fixed steps, so a mission can be played headless in a test and always ends the same way for the
// same seed and the same inputs.
#pragma once

#include "radici/sim/core.hpp"
#include "radici/sim/mission_log.hpp"

#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace radici::sim {

class Simulation;

// --- Time ------------------------------------------------------------------
// At x1 an in-game day lasts 20 real minutes, so one tick (1 in-game hour) is 50 real seconds.
constexpr int32_t kMissionStepMs = 100;
constexpr int32_t kMissionMsPerTick = 50'000;

// --- Script (loaded from data/missions/era1/*.json) --------------------------
struct MissionPos {
    int32_t x = 0, y = 0;  // centimetres
    friend constexpr bool operator==(MissionPos, MissionPos) = default;
};
int32_t missionDistance(MissionPos a, MissionPos b);  // centimetres, integer square root

using MissionItems = std::map<std::string, int32_t>;

struct MissionEntityDef {
    std::string id, kind;
    std::vector<MissionPos> points;  // one instance per point...
    int32_t count = 1;               // ...or `count` instances scattered within `spread` of the only point
    int32_t spread = 0;
    int32_t radius = 200;
    int32_t uses = 1;                // per instance; 0 = no limit
    int32_t warm = 0;                // percent of warmth gained per minute inside it
    bool cover = false;              // hides a player who does not run
    bool ordered = false;            // instances must be used in order (a trail)
    std::vector<std::string> phases; // present only in these phases; empty = always
};

enum class AgentBehaviour : uint8_t { Still, Patrol, Visit, Flee, Hide, Follow };
enum class AgentReaction : uint8_t { Ignore, Attack, Withdraw, Flee };

struct MissionAgentDef {
    std::string id, kind, character;  // character = roster id (C006), may be empty
    std::vector<MissionPos> path;     // path[0] = where it starts
    int32_t speed = 150;              // cm/s
    int32_t sight = 2000;             // cm
    AgentBehaviour behaviour = AgentBehaviour::Still;
    AgentReaction onSeen = AgentReaction::Ignore;
    std::vector<std::string> phases;
    std::map<std::string, AgentBehaviour> behaviourIn;  // phase id -> behaviour in that phase
};

enum class ObjectiveType : uint8_t { Reach, Use, Watch, Endure, Lead, Choose };

struct MissionOption {
    std::string id, text, say;
    bool ok = true;  // false: it does not work, the player may try another
};

struct MissionObjectiveDef {
    std::string id, text, target, agent, after, say;
    ObjectiveType type = ObjectiveType::Reach;
    int32_t count = 1;
    int32_t holdMs = 0;     // Use: how long the action takes
    int32_t ms = 0;         // Watch, Endure
    int32_t untilHour = -1; // Endure: mission hour (24 = the next midnight)
    int32_t within = 0;     // Watch: maximum distance, cm
    bool optional = false;
    MissionItems gives, takes;
    std::vector<MissionOption> options;
};

struct MissionPhaseDef {
    std::string id, title;
    int32_t travelMin = 0, playMin = 0, talkMin = 0, sceneMin = 0;
    int32_t setHour = -1;            // the clock jumps forward to this mission hour when the phase opens
    std::vector<std::string> say;    // lines spoken when the phase opens
    std::vector<MissionObjectiveDef> objectives;
};

struct MissionEndingDef {
    std::string id, text;
    int32_t beforeHour = -1;
    int32_t maxSetbacks = -1;
    int32_t maxSeen = -1;
    std::string done;                // an optional objective that must be done
    std::string choice;              // "objective:option"
    int32_t influencePct = 0, resistancePct = 0;
    std::map<std::string, int32_t> trust;  // roster id, or "band"
    std::vector<std::string> skills;
};

struct MissionWarmthDef {
    bool on = false;
    int32_t startPct = 100;
    int32_t drainPct = 0;       // per minute
    std::string layer;          // entity whose uses are layers of protection...
    int32_t layerPct = 0;       // ...each lowering the drain by this much
};

struct MissionDef {
    std::string id, title, filmBefore;
    std::vector<std::string> after;
    int32_t startHour = 6;
    int32_t halfSize = 20000;   // cm, the playable square is twice this
    MissionPos spawn;
    MissionWarmthDef warmth;
    std::vector<MissionEntityDef> entities;
    std::vector<MissionAgentDef> agents;
    std::vector<MissionPhaseDef> phases;
    std::vector<MissionEndingDef> endings;
    std::map<std::string, std::string> text;

    const std::string& line(const std::string& key) const;  // the key itself when missing
    int32_t budgetMinutes() const;
};

struct FilmShot {
    int32_t ms = 0;
    std::string id, look, sound, caption;
    std::string body;  // the Immortal in this shot: "" (not seen), lying, rising or standing
    int32_t from[3] = {0, 0, 0}, to[3] = {0, 0, 0};    // camera path, cm
    int32_t aimFrom[3] = {0, 0, 0}, aimTo[3] = {0, 0, 0};
    int32_t fadeInMs = 0, fadeOutMs = 0;
};
struct FilmDef {
    std::string id, title, summary;
    std::vector<FilmShot> shots;
    int32_t totalMs() const;
};

// Both return false and fill `error` instead of accepting a script with a mistake in it.
bool loadMission(std::string_view json, MissionDef& out, std::string& error);
bool loadFilm(std::string_view json, FilmDef& out, std::string& error);

// --- Runtime ---------------------------------------------------------------
enum class MissionEventKind : uint8_t {
    Say, PhaseOpened, ObjectiveDone, Checkpoint, Seen, Setback, Finished
};
struct MissionEvent {
    MissionEventKind kind;
    std::string key;  // text key, phase id, objective id, agent id or ending id
};

struct MissionInput {
    MissionPos at;
    bool crouch = false;
    bool use = false;   // the action key is held
};

struct MissionEntity {
    size_t def = 0;
    MissionPos at;
    int32_t used = 0;
};

enum class AgentMood : uint8_t { Calm, Alert, Chasing, Leaving, Away, Done };
struct MissionAgent {
    size_t def = 0;
    MissionPos at;
    size_t leg = 0;
    int32_t noticeMs = 0;
    int32_t waitMs = 0;
    AgentMood mood = AgentMood::Calm;
};

class MissionRun {
public:
    // A new run, or one resumed from the checkpoint in the log (when it belongs to this mission).
    MissionRun(const MissionDef& def, uint64_t worldSeed, const MissionCheckpoint* resume = nullptr);

    void advance(const MissionInput& input, int32_t ms);  // real milliseconds
    bool choose(const std::string& objective, size_t option);

    // --- What the game draws ---
    const MissionDef& def() const { return *def_; }
    const MissionPhaseDef& phase() const { return def_->phases[phase_]; }
    size_t phaseIndex() const { return phase_; }
    const std::vector<MissionEntity>& entities() const { return entities_; }
    const std::vector<MissionAgent>& agents() const { return agents_; }
    bool entityPresent(size_t i) const;
    bool agentPresent(size_t i) const;
    bool entityUsable(size_t i) const;                      // by an active objective, right now
    bool objectiveActive(size_t i) const;
    bool objectiveDone(size_t i) const { return objectives_[i].done; }
    int32_t objectiveProgress(size_t i) const { return objectives_[i].progress; }
    const MissionItems& items() const { return items_; }
    Fixed warmth() const { return warmth_; }
    bool hidden() const { return hidden_; }
    int32_t clockMs() const { return clockMs_; }            // mission clock; 0 = midnight before the start
    int32_t hour() const { return clockMs_ / kMissionMsPerTick; }
    int32_t playedMs() const { return playedMs_; }
    int32_t setbacks() const { return setbacks_; }
    int32_t timesSeen() const { return seen_; }
    MissionPos player() const { return player_; }           // at the last step
    MissionPos heading() const { return input_.at; }        // where the last input put the player
    bool teleported() { bool t = teleported_; teleported_ = false; return t; }  // put the player at player()
    size_t promptEntity() const { return promptEntity_; }   // SIZE_MAX = nothing to use here
    size_t promptObjective() const { return promptObjective_; }
    Fixed promptProgress() const;
    size_t choiceObjective() const;                         // SIZE_MAX = no choice open
    bool finished() const { return finished_; }
    const MissionEndingDef& ending() const { return def_->endings[ending_]; }
    size_t endingIndex() const { return ending_; }
    const MissionCheckpoint& checkpoint() const { return checkpoint_; }
    std::vector<MissionEvent> takeEvents() { return std::exchange(events_, {}); }

private:
    struct ObjectiveState {
        bool done = false;
        int32_t progress = 0;  // uses, or milliseconds
    };
    void step();
    void openPhase(size_t index, bool restored);
    void placeWorld(uint64_t seed);
    void stepAgent(size_t i);
    void stepObjectives();
    void finishObjective(size_t i);
    void setback(const std::string& why);
    void saveCheckpoint();
    void restore(const MissionCheckpoint& c);
    void finish();
    bool present(const std::vector<std::string>& phases) const;
    bool moveToward(MissionPos& from, MissionPos to, int32_t speed) const;  // true on arrival
    bool isNear(MissionPos p, const std::string& target, int32_t extra) const;
    const MissionAgent* agentById(const std::string& id) const;
    AgentBehaviour behaviourOf(size_t i) const;
    void emit(MissionEventKind k, std::string key) { events_.push_back({k, std::move(key)}); }

    const MissionDef* def_;
    size_t phase_ = 0;
    std::vector<MissionEntity> entities_;
    std::vector<MissionAgent> agents_;
    std::vector<ObjectiveState> objectives_;
    MissionItems items_;
    std::vector<std::string> doneOptional_, choices_;
    MissionInput input_;
    MissionPos player_, lastStep_;
    Fixed warmth_ = Fixed::one();
    int32_t clockMs_ = 0, playedMs_ = 0, pendingMs_ = 0, holdMs_ = 0;
    int32_t setbacks_ = 0, seen_ = 0;
    int32_t speed_ = 0;
    size_t promptEntity_ = SIZE_MAX, promptObjective_ = SIZE_MAX;
    size_t ending_ = 0;
    bool hidden_ = false, finished_ = false, teleported_ = false;
    MissionCheckpoint checkpoint_;
    std::vector<MissionEvent> events_;
};

// --- The opening as a chain of missions tied to the living world -------------
class MissionCampaign {
public:
    void add(MissionDef def) { missions_.push_back(std::move(def)); }
    const std::vector<MissionDef>& missions() const { return missions_; }
    // The next mission whose trigger is met and that was not played yet; nullptr when there is none.
    const MissionDef* next(const MissionLog& log) const;

    // Lets the world run to the mission's start hour (the Interlude), then opens the run, resuming a checkpoint.
    MissionRun begin(const MissionDef& def, Simulation& sim) const;
    // Call after every MissionRun::advance: steps the world one tick per mission hour and keeps the checkpoint.
    void sync(const MissionRun& run, Simulation& sim);
    // Writes the ending into the world: Influence, Resistance, trust, skills, the record. False if not finished.
    bool complete(const MissionRun& run, Simulation& sim);

private:
    std::vector<MissionDef> missions_;
    int32_t syncedHour_ = -1;
    uint32_t syncedMission_ = 0;
};

}  // namespace radici::sim

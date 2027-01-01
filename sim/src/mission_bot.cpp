#include "radici/sim/mission_bot.hpp"

#include <algorithm>

namespace radici::sim {

namespace {
constexpr int32_t kWalk = 300, kSneak = 150;  // cm/s, the same speeds as the game
constexpr int32_t kLead = 200;                // slow enough for a child to keep up
}  // namespace

// The hiding place closest to the player among those within `within` of `around` (any distance when 0).
MissionPos MissionBot::cover(const MissionRun& run, MissionPos around, int32_t within, bool& found) const {
    MissionPos best = run.player();
    int32_t bestDistance = INT32_MAX;
    found = false;
    for (size_t i = 0; i < run.entities().size(); ++i) {
        const MissionEntity& e = run.entities()[i];
        if (!run.def().entities[e.def].cover || !run.entityPresent(i)) continue;
        if (within > 0 && missionDistance(e.at, around) > within - 100) continue;
        const int32_t d = missionDistance(e.at, run.player());
        if (d < bestDistance) { bestDistance = d; best = e.at; found = true; }
    }
    return best;
}

MissionInput MissionBot::play(MissionRun& run, int32_t ms) {
    MissionInput in;
    in.at = run.heading();  // short frames add up even between two steps
    if (run.finished()) return in;

    const size_t open = run.choiceObjective();
    if (open != SIZE_MAX) {
        const MissionObjectiveDef& o = run.phase().objectives[open];
        if (style_.clumsy)
            for (size_t k = 0; k < o.options.size(); ++k)
                if (!o.options[k].ok) run.choose(o.id, k);
        int32_t skip = style_.option;
        size_t pick = SIZE_MAX;
        for (size_t k = 0; k < o.options.size(); ++k)
            if (o.options[k].ok && (pick == SIZE_MAX || skip-- > 0)) pick = k;
        run.choose(o.id, pick);
        return in;
    }

    // The first open objective; optional ones only for the curious.
    const MissionObjectiveDef* goal = nullptr;
    const auto& objectives = run.phase().objectives;
    for (size_t i = 0; i < objectives.size() && !goal; ++i)
        if (run.objectiveActive(i) && (style_.curious || !objectives[i].optional)) goal = &objectives[i];
    if (!goal) return in;

    auto placeOf = [&](const std::string& id, MissionPos& out) {
        for (size_t i = 0; i < run.agents().size(); ++i)
            if (run.def().agents[run.agents()[i].def].id == id && run.agentPresent(i)) { out = run.agents()[i].at; return true; }
        int32_t best = INT32_MAX;
        for (size_t i = 0; i < run.entities().size(); ++i) {
            const int32_t d = missionDistance(run.entities()[i].at, run.player());
            if (run.def().entities[run.entities()[i].def].id == id && run.entityPresent(i) && d < best) {
                best = d;
                out = run.entities()[i].at;
            }
        }
        return best != INT32_MAX;
    };

    MissionPos target = run.player();
    int32_t speed = kWalk, stopAt = 50;
    bool found = false;
    switch (goal->type) {
        case ObjectiveType::Use: {
            int32_t best = INT32_MAX;
            for (size_t i = 0; i < run.entities().size(); ++i) {
                const MissionEntity& e = run.entities()[i];
                const int32_t d = missionDistance(e.at, run.player());
                if (run.def().entities[e.def].id == goal->target && run.entityUsable(i) && d < best) { best = d; target = e.at; }
            }
            break;
        }
        case ObjectiveType::Watch: {
            MissionPos at;
            if (placeOf(goal->target, at)) target = cover(run, at, goal->within, found);
            // Out of sight for now: wait wherever it is safe.
            if (!found) target = cover(run, run.player(), 0, found);
            break;
        }
        case ObjectiveType::Endure: target = cover(run, run.player(), 0, found); break;
        case ObjectiveType::Lead: speed = kLead; [[fallthrough]];
        case ObjectiveType::Reach:
        case ObjectiveType::Choose: placeOf(goal->target, target); break;
    }

    if (style_.careful) {
        for (size_t i = 0; i < run.agents().size(); ++i) {
            if (!run.agentPresent(i)) continue;
            const MissionAgentDef& d = run.def().agents[run.agents()[i].def];
            const int32_t dist = missionDistance(run.agents()[i].at, run.player());
            const auto in_ = d.behaviourIn.find(run.phase().id);
            const AgentBehaviour b = in_ == d.behaviourIn.end() ? d.behaviour : in_->second;
            if (b == AgentBehaviour::Hide && dist < 1600) in.crouch = true;
            if (d.onSeen == AgentReaction::Attack && b != AgentBehaviour::Flee && dist < d.sight + 400) {
                in.crouch = true;
                if (dist < d.sight / 2 + 300) target = cover(run, run.player(), 0, found);
            }
        }
    }
    if (in.crouch) speed = std::min(speed, kSneak);

    const int32_t dist = missionDistance(in.at, target);
    const int32_t stride = static_cast<int32_t>(static_cast<int64_t>(speed) * ms / 1000);
    if (dist > stopAt) {
        const int32_t go = std::min(stride, dist);
        // Rounded, not cut: a slow step of 1 cm on a diagonal must still move.
        auto part = [&](int32_t d) {
            const int64_t v = static_cast<int64_t>(d) * go * 2;
            return static_cast<int32_t>((v + (v < 0 ? -dist : dist)) / (2 * static_cast<int64_t>(dist)));
        };
        in.at.x += part(target.x - in.at.x);
        in.at.y += part(target.y - in.at.y);
    } else {
        in.use = true;
    }
    return in;
}

}  // namespace radici::sim

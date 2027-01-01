#include "radici/sim/missions.hpp"

#include "radici/sim/simulation.hpp"

#include <algorithm>

namespace radici::sim {

namespace {

constexpr int32_t kReach = 150;            // cm beyond an entity's radius from which it can be used
constexpr int32_t kRunSpeed = 350;         // cm/s: faster than this is running, loud and visible
constexpr int32_t kNoticeMs = 1000;        // how long an agent must see the player before it reacts
constexpr int32_t kCatch = 150;            // cm
constexpr int32_t kFollowGap = 250;        // cm a follower keeps from the player
constexpr int32_t kFollowLost = 1500;      // cm beyond which a follower stops and waits
constexpr int32_t kStartle = 1200;         // cm at which someone hiding hears a player who does not crouch
constexpr int32_t kVisitWaitMs = 8000;
constexpr int32_t kVisitStayMs = 6000;

bool contains(const std::vector<std::string>& v, const std::string& s) {
    return std::find(v.begin(), v.end(), s) != v.end();
}

int32_t itemCount(const MissionItems& items, const std::string& id) {
    auto it = items.find(id);
    return it == items.end() ? 0 : it->second;
}

}  // namespace

int32_t missionDistance(MissionPos a, MissionPos b) {
    const int64_t dx = static_cast<int64_t>(a.x) - b.x, dy = static_cast<int64_t>(a.y) - b.y;
    uint64_t v = static_cast<uint64_t>(dx * dx + dy * dy), r = 0, bit = 1ull << 62;
    while (bit > v) bit >>= 2;
    for (; bit; bit >>= 2) {
        if (v >= r + bit) { v -= r + bit; r = (r >> 1) + bit; }
        else r >>= 1;
    }
    return static_cast<int32_t>(r);
}

const std::string& MissionDef::line(const std::string& key) const {
    auto it = text.find(key);
    return it == text.end() ? key : it->second;
}

int32_t MissionDef::budgetMinutes() const {
    int32_t sum = 0;
    for (const MissionPhaseDef& p : phases) sum += p.travelMin + p.playMin + p.talkMin + p.sceneMin;
    return sum;
}

int32_t FilmDef::totalMs() const {
    int32_t sum = 0;
    for (const FilmShot& s : shots) sum += s.ms;
    return sum;
}

// ---------------------------------------------------------------------------
// Log
// ---------------------------------------------------------------------------
bool MissionLog::played(uint32_t mission) const {
    return std::any_of(records.begin(), records.end(), [&](const MissionRecord& r) { return r.mission == mission; });
}

int32_t MissionLog::trustOf(const std::string& who) const {
    for (const auto& [id, points] : trust)
        if (id == who) return points;
    return 0;
}

void MissionLog::addTrust(const std::string& who, int32_t points) {
    auto it = std::lower_bound(trust.begin(), trust.end(), who,
                               [](const auto& entry, const std::string& id) { return entry.first < id; });
    if (it != trust.end() && it->first == who) it->second += points;
    else trust.insert(it, {who, points});
}

// ---------------------------------------------------------------------------
// Run
// ---------------------------------------------------------------------------
MissionRun::MissionRun(const MissionDef& def, uint64_t worldSeed, const MissionCheckpoint* resume) : def_(&def) {
    placeWorld(worldSeed);
    const bool restored = resume && resume->mission == contentId(def.id) && resume->phase < def.phases.size();
    if (restored) {
        restore(*resume);
    } else {
        player_ = def.spawn;
        clockMs_ = def.startHour * kMissionMsPerTick;
        warmth_ = Fixed::ratio(def.warmth.on ? def.warmth.startPct : 100, 100);
    }
    lastStep_ = player_;
    input_.at = player_;
    teleported_ = true;
    openPhase(restored ? resume->phase : 0, restored);
}

void MissionRun::placeWorld(uint64_t seed) {
    for (size_t d = 0; d < def_->entities.size(); ++d) {
        const MissionEntityDef& e = def_->entities[d];
        if (e.points.size() > 1 || e.spread == 0) {
            for (MissionPos p : e.points) entities_.push_back({d, p, 0});
            continue;
        }
        // Scattered things lie differently in every world, and always the same way in the same world.
        for (int32_t k = 0; k < e.count; ++k) {
            const uint64_t key = (static_cast<uint64_t>(contentId(def_->id)) << 32) | contentId(e.id);
            Pcg32 rng = stream(seed, SystemId::Mission, key, static_cast<uint64_t>(k));
            const uint32_t width = static_cast<uint32_t>(2 * e.spread + 1);
            const int32_t dx = static_cast<int32_t>(rng.below(width)) - e.spread;
            const int32_t dy = static_cast<int32_t>(rng.below(width)) - e.spread;
            entities_.push_back({d, {e.points[0].x + dx, e.points[0].y + dy}, 0});
        }
    }
    for (size_t d = 0; d < def_->agents.size(); ++d) {
        MissionAgent a;
        a.def = d;
        a.at = def_->agents[d].path[0];
        agents_.push_back(a);
    }
}

bool MissionRun::present(const std::vector<std::string>& phases) const {
    return phases.empty() || contains(phases, phase().id);
}
bool MissionRun::entityPresent(size_t i) const { return present(def_->entities[entities_[i].def].phases); }
bool MissionRun::agentPresent(size_t i) const {
    return present(def_->agents[agents_[i].def].phases) && agents_[i].mood != AgentMood::Away;
}

AgentBehaviour MissionRun::behaviourOf(size_t i) const {
    const MissionAgentDef& d = def_->agents[agents_[i].def];
    auto it = d.behaviourIn.find(phase().id);
    return it == d.behaviourIn.end() ? d.behaviour : it->second;
}

const MissionAgent* MissionRun::agentById(const std::string& id) const {
    for (size_t i = 0; i < agents_.size(); ++i)
        if (def_->agents[agents_[i].def].id == id) return agentPresent(i) ? &agents_[i] : nullptr;
    return nullptr;
}

bool MissionRun::isNear(MissionPos p, const std::string& target, int32_t extra) const {
    if (const MissionAgent* a = agentById(target)) return missionDistance(p, a->at) <= kReach + extra;
    for (size_t i = 0; i < entities_.size(); ++i) {
        const MissionEntityDef& d = def_->entities[entities_[i].def];
        if (d.id == target && entityPresent(i) && missionDistance(p, entities_[i].at) <= d.radius + extra) return true;
    }
    return false;
}

bool MissionRun::objectiveActive(size_t i) const {
    if (finished_ || objectives_[i].done) return false;
    const MissionObjectiveDef& o = phase().objectives[i];
    if (o.after.empty()) return true;
    for (size_t k = 0; k < phase().objectives.size(); ++k)
        if (phase().objectives[k].id == o.after) return objectives_[k].done;
    return false;
}

bool MissionRun::entityUsable(size_t i) const {
    const MissionEntityDef& d = def_->entities[entities_[i].def];
    if (!entityPresent(i) || (d.uses > 0 && entities_[i].used >= d.uses)) return false;
    if (d.ordered)
        for (size_t k = 0; k < i; ++k)
            if (entities_[k].def == entities_[i].def && entities_[k].used == 0) return false;
    for (size_t k = 0; k < phase().objectives.size(); ++k) {
        const MissionObjectiveDef& o = phase().objectives[k];
        if (o.type == ObjectiveType::Use && o.target == d.id && objectiveActive(k)) return true;
    }
    return false;
}

size_t MissionRun::choiceObjective() const {
    for (size_t i = 0; i < objectives_.size(); ++i) {
        const MissionObjectiveDef& o = phase().objectives[i];
        if (o.type == ObjectiveType::Choose && objectiveActive(i) && (o.target.empty() || isNear(player_, o.target, 200)))
            return i;
    }
    return SIZE_MAX;
}

Fixed MissionRun::promptProgress() const {
    if (promptObjective_ == SIZE_MAX) return Fixed::zero();
    const int32_t need = phase().objectives[promptObjective_].holdMs;
    return need <= 0 ? Fixed::zero() : clamp01(Fixed::ratio(holdMs_, need));
}

bool MissionRun::choose(const std::string& objective, size_t option) {
    const size_t i = choiceObjective();
    if (i == SIZE_MAX || phase().objectives[i].id != objective || option >= phase().objectives[i].options.size()) return false;
    const MissionOption& o = phase().objectives[i].options[option];
    if (!o.say.empty()) emit(MissionEventKind::Say, o.say);
    choices_.push_back(objective + ":" + o.id);
    if (o.ok) finishObjective(i);
    return true;
}

void MissionRun::openPhase(size_t index, bool restored) {
    phase_ = index;
    const MissionPhaseDef& p = phase();
    objectives_.assign(p.objectives.size(), {});
    promptEntity_ = promptObjective_ = SIZE_MAX;
    holdMs_ = 0;
    if (!restored && p.setHour >= 0) clockMs_ = std::max(clockMs_, p.setHour * kMissionMsPerTick);
    for (size_t i = 0; i < agents_.size(); ++i) {
        MissionAgent& a = agents_[i];
        const AgentBehaviour b = behaviourOf(i);
        // Someone who was already there carries on from where they stand; everyone else starts on their path.
        const bool stays = !restored && index > 0 && a.mood != AgentMood::Away &&
                           (b == AgentBehaviour::Flee || b == AgentBehaviour::Follow || b == AgentBehaviour::Still);
        if (!stays) { a.at = def_->agents[a.def].path[0]; a.leg = 0; }
        a.mood = AgentMood::Calm;
        a.noticeMs = 0;
        a.waitMs = b == AgentBehaviour::Visit ? kVisitWaitMs : 0;
    }
    if (restored) {
        // A follower resumes beside the player, not where the mission first placed them.
        for (size_t i = 0; i < agents_.size(); ++i)
            if (behaviourOf(i) == AgentBehaviour::Follow) agents_[i].at = {player_.x + kFollowGap, player_.y};
    }
    emit(MissionEventKind::PhaseOpened, p.id);
    for (const std::string& key : p.say) emit(MissionEventKind::Say, key);
    saveCheckpoint();
    emit(MissionEventKind::Checkpoint, p.id);
}

void MissionRun::saveCheckpoint() {
    MissionCheckpoint c;
    c.mission = contentId(def_->id);
    c.phase = static_cast<uint32_t>(phase_);
    c.x = player_.x;
    c.y = player_.y;
    c.clockMs = clockMs_;
    c.playedMs = playedMs_;
    c.warmth = warmth_;
    c.setbacks = static_cast<uint32_t>(setbacks_);
    c.seen = static_cast<uint32_t>(seen_);
    c.items.assign(items_.begin(), items_.end());
    for (const MissionEntity& e : entities_) c.used.push_back(e.used);
    c.doneOptional = doneOptional_;
    c.choices = choices_;
    checkpoint_ = std::move(c);
}

void MissionRun::restore(const MissionCheckpoint& c) {
    phase_ = c.phase;
    player_ = {c.x, c.y};
    clockMs_ = c.clockMs;
    playedMs_ = c.playedMs;
    warmth_ = clamp01(c.warmth);
    setbacks_ = static_cast<int32_t>(c.setbacks);
    seen_ = static_cast<int32_t>(c.seen);
    items_ = MissionItems(c.items.begin(), c.items.end());
    for (size_t i = 0; i < entities_.size() && i < c.used.size(); ++i) entities_[i].used = c.used[i];
    doneOptional_ = c.doneOptional;
    choices_ = c.choices;
}

// A mistake costs the phase, never the mission (missions doc §6): back to the last checkpoint.
// The clock and the minutes played keep running, and the setback is remembered.
void MissionRun::setback(const std::string& why) {
    const int32_t clock = clockMs_, played = playedMs_, count = setbacks_ + 1, seenCount = seen_;
    const MissionCheckpoint c = checkpoint_;
    restore(c);
    clockMs_ = clock;
    playedMs_ = played;
    setbacks_ = count;
    seen_ = seenCount;
    // Waking half warm again, or a cold checkpoint could never be survived.
    if (warmth_ < Fixed::ratio(1, 2)) warmth_ = Fixed::ratio(1, 2);
    lastStep_ = player_;
    input_.at = player_;
    speed_ = 0;
    teleported_ = true;
    emit(MissionEventKind::Setback, why);
    openPhase(c.phase, true);
}

void MissionRun::advance(const MissionInput& input, int32_t ms) {
    if (finished_ || ms <= 0) return;
    const MissionPos from = input_.at;
    input_ = input;
    // A hitch or a debugger pause must not fast-forward the mission.
    ms = std::min(ms, 1000);
    const int32_t before = pendingMs_;
    const int32_t setbacksBefore = setbacks_;
    const int32_t steps = (before + ms) / kMissionStepMs;
    pendingMs_ = before + ms - steps * kMissionStepMs;
    for (int32_t k = 1; k <= steps && !finished_; ++k) {
        // Where the player was at the moment of this step, so a walk is never mistaken for a run
        // because frames and steps don't line up.
        const int32_t at = k * kMissionStepMs - before;
        player_ = {from.x + static_cast<int32_t>(static_cast<int64_t>(input.at.x - from.x) * at / ms),
                   from.y + static_cast<int32_t>(static_cast<int64_t>(input.at.y - from.y) * at / ms)};
        step();
        if (setbacks_ != setbacksBefore) break;  // the rest of the move belongs to where the player was
    }
}

void MissionRun::step() {
    clockMs_ += kMissionStepMs;
    playedMs_ += kMissionStepMs;
    speed_ = missionDistance(player_, lastStep_) * 1000 / kMissionStepMs;
    lastStep_ = player_;

    bool inCover = false;
    int32_t warm = 0;
    for (size_t i = 0; i < entities_.size(); ++i) {
        const MissionEntityDef& d = def_->entities[entities_[i].def];
        if (!entityPresent(i) || missionDistance(player_, entities_[i].at) > d.radius) continue;
        inCover |= d.cover;
        warm = std::max(warm, d.warm);
    }
    hidden_ = inCover && speed_ <= kRunSpeed;

    if (def_->warmth.on) {
        int32_t layers = 0;
        // The wall only helps whoever sits behind it.
        if (isNear(player_, def_->warmth.layer, kReach))
            for (const MissionEntity& e : entities_)
                if (def_->entities[e.def].id == def_->warmth.layer) layers += e.used;
        const int32_t drain = std::max(0, def_->warmth.drainPct - layers * def_->warmth.layerPct);
        const int32_t perMinute = warm - drain;  // percent
        warmth_ = clamp01(warmth_ + Fixed::ratio(perMinute * kMissionStepMs, 100 * 60'000));
        if (warmth_ == Fixed::zero()) { setback("cold"); return; }
    }

    const int32_t before = setbacks_;
    for (size_t i = 0; i < agents_.size(); ++i) {
        stepAgent(i);
        if (setbacks_ != before) return;
    }
    stepObjectives();
}

bool MissionRun::moveToward(MissionPos& from, MissionPos to, int32_t speed) const {
    const int32_t dist = missionDistance(from, to);
    const int32_t stride = speed * kMissionStepMs / 1000;
    if (dist <= stride) { from = to; return true; }
    from.x += static_cast<int32_t>(static_cast<int64_t>(to.x - from.x) * stride / dist);
    from.y += static_cast<int32_t>(static_cast<int64_t>(to.y - from.y) * stride / dist);
    return false;
}

void MissionRun::stepAgent(size_t i) {
    if (!agentPresent(i)) return;
    MissionAgent& a = agents_[i];
    const MissionAgentDef& d = def_->agents[a.def];
    const AgentBehaviour b = behaviourOf(i);
    const int32_t dist = missionDistance(a.at, player_);

    // Seeing the player. Crouching halves the distance; cover hides completely.
    const bool watches = d.onSeen != AgentReaction::Ignore && b != AgentBehaviour::Flee && b != AgentBehaviour::Follow &&
                         a.mood != AgentMood::Leaving;
    const bool sees = watches && !hidden_ && dist <= (input_.crouch ? d.sight / 2 : d.sight);
    if (sees) {
        a.noticeMs += kMissionStepMs;
        if (a.mood == AgentMood::Calm) a.mood = AgentMood::Alert;
        if (a.noticeMs >= kNoticeMs && a.mood == AgentMood::Alert) {
            ++seen_;
            emit(MissionEventKind::Seen, d.id);
            a.mood = d.onSeen == AgentReaction::Attack ? AgentMood::Chasing : AgentMood::Leaving;
        }
    } else {
        a.noticeMs = std::max(0, a.noticeMs - kMissionStepMs);
        if (a.noticeMs == 0 && (a.mood == AgentMood::Alert || a.mood == AgentMood::Chasing)) a.mood = AgentMood::Calm;
    }

    if (a.mood == AgentMood::Chasing) {
        moveToward(a.at, player_, d.speed * 2);
        if (missionDistance(a.at, player_) <= kCatch) setback(d.id);
        return;
    }
    if (a.mood == AgentMood::Leaving) {
        if (!moveToward(a.at, d.path[0], d.speed * 2)) return;
        if (d.onSeen == AgentReaction::Flee) { a.mood = AgentMood::Away; return; }
        // Shy, not gone: they try again after a while.
        a.mood = AgentMood::Calm;
        a.leg = 0;
        a.noticeMs = 0;
        a.waitMs = kVisitWaitMs * 2;
        return;
    }
    if (a.mood == AgentMood::Alert && b != AgentBehaviour::Hide) return;  // stands still and looks
    if (a.waitMs > 0) { a.waitMs -= kMissionStepMs; return; }

    switch (b) {
        case AgentBehaviour::Still: break;
        case AgentBehaviour::Patrol:
            if (moveToward(a.at, d.path[a.leg], d.speed)) a.leg = (a.leg + 1) % d.path.size();
            break;
        case AgentBehaviour::Visit:
            // Out along the path, a pause at its end, and back again.
            if (moveToward(a.at, d.path[a.leg % d.path.size()], d.speed)) {
                if (a.leg + 1 == d.path.size()) { a.waitMs = kVisitStayMs; a.leg = 0; }
                else {
                    if (a.leg == 0 && a.mood == AgentMood::Done) { a.waitMs = kVisitWaitMs; a.mood = AgentMood::Calm; }
                    else ++a.leg;
                }
                if (a.waitMs == kVisitStayMs) a.mood = AgentMood::Done;
            }
            break;
        case AgentBehaviour::Flee:
            if (moveToward(a.at, d.path.back(), d.speed * 3)) a.mood = AgentMood::Away;
            break;
        case AgentBehaviour::Hide:
            // Hears a player who walks upright and slips to the next hiding place.
            if (!input_.crouch && speed_ > 0 && dist <= kStartle && a.leg + 1 < d.path.size()) {
                ++a.leg;
                ++seen_;
                emit(MissionEventKind::Seen, d.id);
            }
            moveToward(a.at, d.path[a.leg], d.speed * 2);
            break;
        case AgentBehaviour::Follow:
            if (dist > kFollowGap && dist <= kFollowLost) moveToward(a.at, player_, d.speed);
            break;
    }
}

void MissionRun::stepObjectives() {
    const MissionPhaseDef& p = phase();
    size_t bestEntity = SIZE_MAX, bestObjective = SIZE_MAX;
    int32_t bestDistance = INT32_MAX;

    for (size_t i = 0; i < p.objectives.size(); ++i) {
        if (!objectiveActive(i)) continue;
        const MissionObjectiveDef& o = p.objectives[i];
        ObjectiveState& s = objectives_[i];
        bool done = false;
        switch (o.type) {
            case ObjectiveType::Reach: done = isNear(player_, o.target, 0); break;
            case ObjectiveType::Watch: {
                const MissionAgent* a = agentById(o.target);
                // Watching counts only from hiding, and only while they are calm.
                const bool inRange = a ? missionDistance(player_, a->at) <= o.within : isNear(player_, o.target, o.within);
                if (inRange && hidden_ && (!a || a->mood == AgentMood::Calm || a->mood == AgentMood::Done))
                    s.progress += kMissionStepMs;
                done = s.progress >= o.ms;
                break;
            }
            case ObjectiveType::Endure:
                s.progress += kMissionStepMs;
                done = o.untilHour >= 0 ? clockMs_ >= o.untilHour * kMissionMsPerTick : s.progress >= o.ms;
                break;
            case ObjectiveType::Lead: {
                const MissionAgent* a = agentById(o.agent);
                done = a && isNear(player_, o.target, 0) && isNear(a->at, o.target, kFollowGap);
                break;
            }
            case ObjectiveType::Use:
                for (const auto& [item, n] : o.takes)
                    if (itemCount(items_, item) < n) goto next;
                for (size_t e = 0; e < entities_.size(); ++e) {
                    const MissionEntityDef& d = def_->entities[entities_[e].def];
                    if (d.id != o.target || !entityUsable(e)) continue;
                    const int32_t dist = missionDistance(player_, entities_[e].at);
                    if (dist <= d.radius + kReach && dist < bestDistance) {
                        bestDistance = dist;
                        bestEntity = e;
                        bestObjective = i;
                    }
                }
                break;
            case ObjectiveType::Choose: break;  // answered through choose()
        }
        if (done) finishObjective(i);
        if (finished_ || &p != &phase()) return;  // the phase changed under us
    next:;
    }

    if (bestEntity != promptEntity_ || bestObjective != promptObjective_ || !input_.use) holdMs_ = 0;
    promptEntity_ = bestEntity;
    promptObjective_ = bestObjective;
    if (bestEntity == SIZE_MAX || !input_.use || speed_ > kRunSpeed) return;
    holdMs_ += kMissionStepMs;
    const MissionObjectiveDef& o = p.objectives[bestObjective];
    if (holdMs_ < o.holdMs) return;
    holdMs_ = 0;
    ++entities_[bestEntity].used;
    for (const auto& [item, n] : o.takes) items_[item] -= n;
    for (const auto& [item, n] : o.gives) items_[item] += n;
    if (++objectives_[bestObjective].progress >= o.count) finishObjective(bestObjective);
}

void MissionRun::finishObjective(size_t i) {
    const MissionObjectiveDef& o = phase().objectives[i];
    objectives_[i].done = true;
    if (o.optional) doneOptional_.push_back(o.id);
    emit(MissionEventKind::ObjectiveDone, o.id);
    if (!o.say.empty()) emit(MissionEventKind::Say, o.say);
    for (size_t k = 0; k < objectives_.size(); ++k)
        if (!objectives_[k].done && !phase().objectives[k].optional) return;
    if (phase_ + 1 < def_->phases.size()) openPhase(phase_ + 1, false);
    else finish();
}

void MissionRun::finish() {
    finished_ = true;
    promptEntity_ = promptObjective_ = SIZE_MAX;
    ending_ = def_->endings.size() - 1;  // the last ending has no conditions (checked by the loader)
    for (size_t i = 0; i < def_->endings.size(); ++i) {
        const MissionEndingDef& e = def_->endings[i];
        if (e.beforeHour >= 0 && clockMs_ >= e.beforeHour * kMissionMsPerTick) continue;
        if (e.maxSetbacks >= 0 && setbacks_ > e.maxSetbacks) continue;
        if (e.maxSeen >= 0 && seen_ > e.maxSeen) continue;
        if (!e.done.empty() && !contains(doneOptional_, e.done)) continue;
        if (!e.choice.empty() && !contains(choices_, e.choice)) continue;
        ending_ = i;
        break;
    }
    emit(MissionEventKind::Finished, ending().id);
}

// ---------------------------------------------------------------------------
// Campaign
// ---------------------------------------------------------------------------
const MissionDef* MissionCampaign::next(const MissionLog& log) const {
    for (const MissionDef& m : missions_) {
        if (log.played(contentId(m.id))) continue;
        const bool ready = std::all_of(m.after.begin(), m.after.end(),
                                       [&](const std::string& id) { return log.played(contentId(id)); });
        if (ready) return &m;
    }
    return nullptr;
}

MissionRun MissionCampaign::begin(const MissionDef& def, Simulation& sim) const {
    const MissionCheckpoint& c = sim.missionLog().checkpoint;
    const bool resume = c.mission == contentId(def.id);
    if (!resume)
        while (static_cast<int32_t>(sim.world().tick % kTicksPerDay) != def.startHour % 24) sim.step();
    return MissionRun(def, sim.world().seed, resume ? &c : nullptr);
}

void MissionCampaign::sync(const MissionRun& run, Simulation& sim) {
    const uint32_t id = contentId(run.def().id);
    if (syncedMission_ != id || syncedHour_ > run.hour()) {
        syncedMission_ = id;
        syncedHour_ = run.hour();
    }
    for (; syncedHour_ < run.hour(); ++syncedHour_) sim.step();
    if (!run.finished()) sim.missionLog().checkpoint = run.checkpoint();
}

bool MissionCampaign::complete(const MissionRun& run, Simulation& sim) {
    const uint32_t id = contentId(run.def().id);
    MissionLog& log = sim.missionLog();
    if (!run.finished() || log.played(id)) return false;
    sync(run, sim);
    const MissionEndingDef& e = run.ending();
    for (const Band& b : sim.bands())
        if (b.isPlayerBand) { sim.missionReward(b.index, Fixed::ratio(e.influencePct, 100), Fixed::ratio(e.resistancePct, 100)); break; }
    for (const auto& [who, points] : e.trust) log.addTrust(who, points);
    for (const std::string& s : e.skills)
        if (!contains(log.skills, s)) log.skills.push_back(s);
    log.records.push_back({id, contentId(e.id), sim.world().tick, static_cast<uint32_t>(run.playedMs() / 1000),
                           static_cast<uint16_t>(std::min(run.setbacks(), 0xFFFF))});
    log.checkpoint = {};
    syncedHour_ = -1;
    return true;
}

}  // namespace radici::sim

// Reads mission and film scripts from JSON, and refuses any script with a mistake in it.
// The JSON reader is the character core's (character/src/json.cpp); scripts contain whole numbers only.
#include "radici/character/json.hpp"
#include "radici/sim/missions.hpp"

#include <algorithm>
#include <cmath>
#include <set>

namespace radici::sim {

namespace {

namespace json = radici::character::json;
using json::Value;

// Collects the first error instead of throwing: Unreal builds without exceptions.
struct Check {
    std::string& error;
    bool ok = true;
    void fail(const std::string& why) {
        if (ok) error = why;
        ok = false;
    }
};

std::string str(const Value& o, const char* key) {
    const Value* v = o.find(key);
    return v ? v->as_string() : std::string{};
}

int32_t whole(Check& c, const Value& v, const std::string& where) {
    const double d = v.as_number(0.5);
    if (!v.is_number() || d != std::floor(d) || d < -1'000'000.0 || d > 1'000'000.0) {
        c.fail(where + " must be a whole number");
        return 0;
    }
    return static_cast<int32_t>(d);
}

int32_t num(Check& c, const Value& o, const char* key, int32_t fallback, const std::string& where) {
    const Value* v = o.find(key);
    return v ? whole(c, *v, where + "." + key) : fallback;
}

bool flag(const Value& o, const char* key, bool fallback = false) {
    const Value* v = o.find(key);
    return v ? v->as_bool(fallback) : fallback;
}

std::vector<std::string> strings(const Value& o, const char* key) {
    std::vector<std::string> out;
    if (const Value* v = o.find(key))
        for (const Value& item : v->items()) out.push_back(item.as_string());
    return out;
}

const std::vector<Value>& list(const Value& o, const char* key) {
    static const std::vector<Value> kNone;
    const Value* v = o.find(key);
    return v && v->is_array() ? v->items() : kNone;
}

std::map<std::string, int32_t> counts(Check& c, const Value& o, const char* key, const std::string& where) {
    std::map<std::string, int32_t> out;
    if (const Value* v = o.find(key))
        for (size_t i = 0; i < v->keys().size(); ++i) out[v->keys()[i]] = whole(c, v->items()[i], where + "." + key);
    return out;
}

// Scripts give places in whole metres; the runtime works in centimetres.
MissionPos place(Check& c, const Value& v, const std::string& where) {
    if (!v.is_array() || v.items().size() != 2) { c.fail(where + " must be [x, y]"); return {}; }
    return {whole(c, v.items()[0], where) * 100, whole(c, v.items()[1], where) * 100};
}

template <class T, size_t N>
bool pick(const std::pair<const char*, T> (&table)[N], const std::string& name, T& out) {
    for (const auto& [key, value] : table)
        if (name == key) { out = value; return true; }
    return false;
}

constexpr std::pair<const char*, ObjectiveType> kTypes[] = {
    {"reach", ObjectiveType::Reach}, {"use", ObjectiveType::Use},   {"watch", ObjectiveType::Watch},
    {"endure", ObjectiveType::Endure}, {"lead", ObjectiveType::Lead}, {"choose", ObjectiveType::Choose}};
constexpr std::pair<const char*, AgentBehaviour> kBehaviours[] = {
    {"still", AgentBehaviour::Still}, {"patrol", AgentBehaviour::Patrol}, {"visit", AgentBehaviour::Visit},
    {"flee", AgentBehaviour::Flee},   {"hide", AgentBehaviour::Hide},     {"follow", AgentBehaviour::Follow}};
constexpr std::pair<const char*, AgentReaction> kReactions[] = {
    {"ignore", AgentReaction::Ignore}, {"attack", AgentReaction::Attack},
    {"withdraw", AgentReaction::Withdraw}, {"flee", AgentReaction::Flee}};

MissionEntityDef readEntity(Check& c, const Value& v) {
    MissionEntityDef e;
    e.id = str(v, "id");
    e.kind = str(v, "kind");
    const std::string where = "entity " + e.id;
    if (e.id.empty() || e.kind.empty()) c.fail(where + " needs id and kind");
    if (const Value* at = v.find("at")) e.points.push_back(place(c, *at, where + ".at"));
    for (const Value& p : list(v, "points")) e.points.push_back(place(c, p, where + ".points"));
    if (e.points.empty()) c.fail(where + " has no place");
    e.count = num(c, v, "count", 1, where);
    e.spread = num(c, v, "spread", 0, where) * 100;
    e.radius = num(c, v, "radius", 2, where) * 100;
    e.uses = num(c, v, "uses", 1, where);
    e.warm = num(c, v, "warm", 0, where);
    e.cover = flag(v, "cover");
    e.ordered = flag(v, "ordered");
    e.phases = strings(v, "phases");
    if (e.count < 1 || e.count > 200 || e.spread < 0 || e.radius <= 0 || e.uses < 0) c.fail(where + " has a bad number");
    if (e.count > 1 && e.spread == 0) c.fail(where + " needs spread for its count");
    return e;
}

MissionAgentDef readAgent(Check& c, const Value& v) {
    MissionAgentDef a;
    a.id = str(v, "id");
    a.kind = str(v, "kind");
    a.character = str(v, "character");
    const std::string where = "agent " + a.id;
    if (a.id.empty() || a.kind.empty()) c.fail(where + " needs id and kind");
    for (const Value& p : list(v, "path")) a.path.push_back(place(c, p, where + ".path"));
    if (a.path.empty()) c.fail(where + " has no path");
    a.speed = num(c, v, "speed_cm_s", 150, where);
    a.sight = num(c, v, "sight", 20, where) * 100;
    if (a.speed <= 0 || a.sight < 0) c.fail(where + " has a bad number");
    if (!pick(kBehaviours, str(v, "behaviour"), a.behaviour)) c.fail(where + " has an unknown behaviour");
    if (v.find("on_seen") && !pick(kReactions, str(v, "on_seen"), a.onSeen)) c.fail(where + " has an unknown on_seen");
    a.phases = strings(v, "phases");
    if (const Value* in = v.find("behaviour_in"))
        for (size_t i = 0; i < in->keys().size(); ++i)
            if (!pick(kBehaviours, in->items()[i].as_string(), a.behaviourIn[in->keys()[i]]))
                c.fail(where + " has an unknown behaviour in " + in->keys()[i]);
    return a;
}

MissionObjectiveDef readObjective(Check& c, const Value& v, const std::string& phase) {
    MissionObjectiveDef o;
    o.id = str(v, "id");
    const std::string where = phase + "/" + o.id;
    if (o.id.empty()) c.fail(phase + ": objective without id");
    if (!pick(kTypes, str(v, "type"), o.type)) c.fail(where + " has an unknown type");
    o.text = str(v, "text");
    o.target = str(v, "target");
    o.agent = str(v, "agent");
    o.after = str(v, "after");
    o.say = str(v, "say");
    o.count = num(c, v, "count", 1, where);
    o.holdMs = num(c, v, "hold", 0, where) * 1000;
    o.ms = num(c, v, "seconds", 0, where) * 1000;
    o.untilHour = num(c, v, "until_hour", -1, where);
    o.within = num(c, v, "within", 0, where) * 100;
    o.optional = flag(v, "optional");
    o.gives = counts(c, v, "gives", where);
    o.takes = counts(c, v, "takes", where);
    for (const Value& x : list(v, "options"))
        o.options.push_back({str(x, "id"), str(x, "text"), str(x, "say"), flag(x, "ok", true)});
    const bool needsTarget = o.type != ObjectiveType::Endure && o.type != ObjectiveType::Choose;
    if (needsTarget && o.target.empty()) c.fail(where + " needs a target");
    if (o.type == ObjectiveType::Use && o.count < 1) c.fail(where + " needs a count");
    if (o.type == ObjectiveType::Watch && (o.ms <= 0 || o.within <= 0)) c.fail(where + " needs seconds and within");
    if (o.type == ObjectiveType::Endure && o.ms <= 0 && o.untilHour < 0) c.fail(where + " needs seconds or until_hour");
    if (o.type == ObjectiveType::Lead && o.agent.empty()) c.fail(where + " needs an agent");
    if (o.type == ObjectiveType::Choose &&
        (o.options.size() < 2 || std::none_of(o.options.begin(), o.options.end(), [](const MissionOption& x) { return x.ok; })))
        c.fail(where + " needs two options, one of which works");
    return o;
}

// Everything a script names must exist, and every line must have its text.
void checkReferences(Check& c, const MissionDef& m) {
    std::set<std::string> things, agents, phases;
    for (const MissionEntityDef& e : m.entities)
        if (!things.insert(e.id).second) c.fail("duplicate entity " + e.id);
    for (const MissionAgentDef& a : m.agents)
        if (!agents.insert(a.id).second || things.count(a.id)) c.fail("duplicate agent " + a.id);
    for (const MissionPhaseDef& p : m.phases)
        if (!phases.insert(p.id).second) c.fail("duplicate phase " + p.id);
    auto line = [&](const std::string& key, const std::string& where) {
        if (key.empty() || !m.text.count(key)) c.fail(where + ": no text for '" + key + "'");
    };
    auto inPhases = [&](const std::vector<std::string>& names, const std::string& where) {
        for (const std::string& n : names)
            if (!phases.count(n)) c.fail(where + ": unknown phase " + n);
    };
    for (const MissionEntityDef& e : m.entities) inPhases(e.phases, "entity " + e.id);
    for (const MissionAgentDef& a : m.agents) {
        inPhases(a.phases, "agent " + a.id);
        for (const auto& entry : a.behaviourIn) inPhases({entry.first}, "agent " + a.id);
    }
    std::set<std::string> optional, choices;
    for (const MissionPhaseDef& p : m.phases) {
        line(p.title, p.id);
        for (const std::string& key : p.say) line(key, p.id);
        std::set<std::string> ids;
        bool required = false;
        for (const MissionObjectiveDef& o : p.objectives) {
            const std::string where = p.id + "/" + o.id;
            line(o.text, where);
            if (!o.say.empty()) line(o.say, where);
            if (!o.target.empty() && !things.count(o.target) && !agents.count(o.target)) c.fail(where + ": unknown target " + o.target);
            if (o.type == ObjectiveType::Use && !things.count(o.target)) c.fail(where + ": use needs an entity");
            if (!o.agent.empty() && !agents.count(o.agent)) c.fail(where + ": unknown agent " + o.agent);
            if (!o.after.empty() && !ids.count(o.after)) c.fail(where + ": 'after' must name an earlier objective");
            if (!ids.insert(o.id).second) c.fail(where + ": duplicate objective");
            if (o.optional) optional.insert(o.id);
            else required = true;
            for (const MissionOption& x : o.options) {
                line(x.text, where);
                if (!x.say.empty()) line(x.say, where);
                choices.insert(o.id + ":" + x.id);
            }
        }
        if (!required) c.fail(p.id + " needs an objective that is not optional");
    }
    for (const MissionEndingDef& e : m.endings) {
        line(e.text, "ending " + e.id);
        if (!e.done.empty() && !optional.count(e.done)) c.fail("ending " + e.id + ": " + e.done + " is not an optional objective");
        if (!e.choice.empty() && !choices.count(e.choice)) c.fail("ending " + e.id + ": unknown choice " + e.choice);
    }
    if (m.endings.empty()) { c.fail("no endings"); return; }
    const MissionEndingDef& last = m.endings.back();
    if (last.beforeHour >= 0 || last.maxSetbacks >= 0 || last.maxSeen >= 0 || !last.done.empty() || !last.choice.empty())
        c.fail("the last ending must have no conditions");
    if (m.warmth.on && !m.warmth.layer.empty() && !things.count(m.warmth.layer)) c.fail("warmth: unknown layer");
}

bool parseObject(std::string_view text, Value& root, std::string& error) {
    json::ParseResult parsed = json::parse(text);
    if (!parsed.ok) { error = parsed.error; return false; }
    if (!parsed.value.is_object()) { error = "not a JSON object"; return false; }
    root = std::move(parsed.value);
    return true;
}

}  // namespace

bool loadMission(std::string_view text, MissionDef& out, std::string& error) {
    Value root;
    if (!parseObject(text, root, error)) return false;
    Check c{error};
    MissionDef m;
    m.id = str(root, "id");
    m.title = str(root, "title");
    if (m.id.empty() || m.title.empty()) c.fail("id and title are required");
    if (const Value* t = root.find("trigger")) {
        m.after = strings(*t, "after");
        m.filmBefore = str(*t, "film");
        m.startHour = num(c, *t, "start_hour", 6, "trigger");
    }
    if (m.startHour < 0 || m.startHour > 23) c.fail("start_hour must be 0-23");
    m.halfSize = num(c, root, "half_size", 200, m.id) * 100;
    if (const Value* s = root.find("spawn")) m.spawn = place(c, *s, "spawn");
    if (const Value* w = root.find("warmth")) {
        m.warmth = {true, num(c, *w, "start", 100, "warmth"), num(c, *w, "drain", 0, "warmth"), str(*w, "layer"),
                    num(c, *w, "per_layer", 0, "warmth")};
        if (m.warmth.startPct < 1 || m.warmth.startPct > 100) c.fail("warmth.start must be 1-100");
    }
    for (const Value& v : list(root, "entities")) m.entities.push_back(readEntity(c, v));
    for (const Value& v : list(root, "agents")) m.agents.push_back(readAgent(c, v));
    for (const Value& v : list(root, "phases")) {
        MissionPhaseDef p;
        p.id = str(v, "id");
        p.title = str(v, "title");
        if (const Value* b = v.find("minutes")) {
            p.travelMin = num(c, *b, "travel", 0, p.id);
            p.playMin = num(c, *b, "play", 0, p.id);
            p.talkMin = num(c, *b, "talk", 0, p.id);
            p.sceneMin = num(c, *b, "scene", 0, p.id);
        }
        p.setHour = num(c, v, "set_hour", -1, p.id);
        p.say = strings(v, "say");
        for (const Value& o : list(v, "objectives")) p.objectives.push_back(readObjective(c, o, p.id));
        m.phases.push_back(std::move(p));
    }
    if (m.phases.empty()) c.fail("no phases");
    for (const Value& v : list(root, "endings")) {
        MissionEndingDef e;
        e.id = str(v, "id");
        e.text = str(v, "text");
        const std::string where = "ending " + e.id;
        if (const Value* w = v.find("when")) {
            e.beforeHour = num(c, *w, "before_hour", -1, where);
            e.maxSetbacks = num(c, *w, "max_setbacks", -1, where);
            e.maxSeen = num(c, *w, "max_seen", -1, where);
            e.done = str(*w, "done");
            e.choice = str(*w, "choice");
        }
        if (const Value* r = v.find("rewards")) {
            e.influencePct = num(c, *r, "influence", 0, where);
            e.resistancePct = num(c, *r, "resistance", 0, where);
            e.trust = counts(c, *r, "trust", where);
            e.skills = strings(*r, "skills");
        }
        m.endings.push_back(std::move(e));
    }
    if (const Value* t = root.find("text"))
        for (size_t i = 0; i < t->keys().size(); ++i) m.text[t->keys()[i]] = t->items()[i].as_string();
    if (c.ok) checkReferences(c, m);
    if (!c.ok) { error = m.id + ": " + error; return false; }
    out = std::move(m);
    return true;
}

bool loadFilm(std::string_view text, FilmDef& out, std::string& error) {
    Value root;
    if (!parseObject(text, root, error)) return false;
    Check c{error};
    FilmDef f;
    f.id = str(root, "id");
    f.title = str(root, "title");
    f.summary = str(root, "summary");
    if (f.id.empty() || f.title.empty() || f.summary.empty()) c.fail("id, title and summary are required");
    for (const Value& v : list(root, "shots")) {
        FilmShot s;
        s.id = str(v, "id");
        s.ms = num(c, v, "seconds", 0, s.id) * 1000;
        s.look = str(v, "look");
        s.sound = str(v, "sound");
        s.caption = str(v, "caption");
        s.body = str(v, "body");
        if (!s.body.empty() && s.body != "lying" && s.body != "rising" && s.body != "standing") c.fail("shot " + s.id + " has an unknown body");
        s.fadeInMs = num(c, v, "fade_in", 0, s.id) * 1000;
        s.fadeOutMs = num(c, v, "fade_out", 0, s.id) * 1000;
        if (s.ms <= 0) c.fail("shot " + s.id + " has no length");
        auto path = [&](const char* key, int32_t (&a)[3], int32_t (&b)[3]) {
            const auto& points = list(v, key);
            if (points.size() != 2 || points[0].items().size() != 3 || points[1].items().size() != 3) {
                c.fail("shot " + s.id + ": " + key + " must be two [x, y, z] points in centimetres");
                return;
            }
            for (size_t k = 0; k < 3; ++k) {
                a[k] = whole(c, points[0].items()[k], s.id);
                b[k] = whole(c, points[1].items()[k], s.id);
            }
        };
        path("camera", s.from, s.to);
        path("aim", s.aimFrom, s.aimTo);
        f.shots.push_back(std::move(s));
    }
    if (f.shots.empty()) c.fail("no shots");
    if (!c.ok) { error = f.id + ": " + error; return false; }
    out = std::move(f);
    return true;
}

}  // namespace radici::sim

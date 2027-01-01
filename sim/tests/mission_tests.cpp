// Tests for the playable missions: every opening mission is played to its end by a bot, without graphics.
#include "radici/sim/mission_bot.hpp"
#include "radici/sim/simulation.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iterator>
#include <optional>
#include <string>
#include <vector>

using namespace radici::sim;

namespace {

int g_failures = 0;
int g_checks = 0;
std::string g_folder;

#define CHECK(cond)                                                         \
    do {                                                                    \
        ++g_checks;                                                         \
        if (!(cond)) {                                                      \
            ++g_failures;                                                   \
            std::printf("  FAILED %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                   \
    } while (0)

struct TestCase {
    const char* name;
    std::function<void()> fn;
};
std::vector<TestCase>& registry() {
    static std::vector<TestCase> r;
    return r;
}
struct Register {
    Register(const char* n, std::function<void()> f) { registry().push_back({n, std::move(f)}); }
};
#define TEST(name)                    \
    void name();                      \
    Register reg_##name(#name, name); \
    void name()

const char* const kFiles[] = {"e1-m01-first-light", "e1-m02-the-cold-night", "e1-m03-tracks-in-the-mud",
                              "e1-m04-gifts-at-the-stone", "e1-m05-the-child-in-the-reeds"};

std::string readFile(const std::string& name) {
    std::ifstream in(g_folder + "/" + name + ".json", std::ios::binary);
    return {std::istreambuf_iterator<char>(in), {}};
}

MissionDef script(size_t i) {
    MissionDef def;
    std::string error;
    const bool ok = loadMission(readFile(kFiles[i]), def, error);
    if (!ok) {
        std::printf("  %s: %s\n", kFiles[i], error.c_str());
        std::exit(EXIT_FAILURE);  // nothing below makes sense without the scripts
    }
    return def;
}

MissionCampaign opening() {
    MissionCampaign c;
    for (size_t i = 0; i < std::size(kFiles); ++i) c.add(script(i));
    return c;
}

// Plays to the end, or for an hour of game time. `frame` is the length of a frame in milliseconds.
void playOut(MissionRun& run, MissionBotStyle style, int32_t frame = kMissionStepMs) {
    MissionBot bot(style);
    while (!run.finished() && run.playedMs() < 60 * 60'000) run.advance(bot.play(run, frame), frame);
}

std::string replaced(std::string text, const std::string& from, const std::string& to) {
    const size_t at = text.find(from);
    CHECK(at != std::string::npos);
    return at == std::string::npos ? text : text.replace(at, from.size(), to);
}

WorldConfig world(uint64_t seed) {
    WorldConfig c;
    c.seed = seed;
    return c;
}

// ---------------------------------------------------------------------------

TEST(every_mission_can_be_finished) {
    for (size_t i = 0; i < std::size(kFiles); ++i) {
        const MissionDef def = script(i);
        for (uint64_t seed : {1ull, 2ull, 3ull, 42ull, 2026ull})
            for (const MissionBotStyle style : {MissionBotStyle{true, false, false, 0}, MissionBotStyle{true, true, true, 1},
                                                MissionBotStyle{false, false, false, 0}}) {
                MissionRun run(def, seed);
                playOut(run, style);
                CHECK(run.finished());
                // The bot knows the way: even so it must need some time, and never more than the budget.
                CHECK(run.playedMs() > 2 * 60'000);
                CHECK(run.playedMs() <= def.budgetMinutes() * 60'000);
            }
    }
}

TEST(a_careful_player_is_never_set_back) {
    for (size_t i = 0; i < std::size(kFiles); ++i) {
        const MissionDef def = script(i);
        MissionRun run(def, 42);
        playOut(run, {});
        CHECK(run.setbacks() == 0);
    }
}

TEST(same_inputs_same_run) {
    for (size_t i = 0; i < std::size(kFiles); ++i) {
        const MissionDef def = script(i);
        MissionRun a(def, 7), b(def, 7);
        playOut(a, {});
        playOut(b, {});
        CHECK(a.playedMs() == b.playedMs());
        CHECK(a.player() == b.player());
        CHECK(a.warmth() == b.warmth());
        CHECK(a.endingIndex() == b.endingIndex());
    }
}

TEST(scattered_things_depend_on_the_world_seed) {
    const MissionDef def = script(0);
    MissionRun a(def, 1), b(def, 1), c(def, 2);
    bool same = true, differs = false;
    for (size_t i = 0; i < a.entities().size(); ++i) {
        same &= a.entities()[i].at == b.entities()[i].at;
        differs |= !(a.entities()[i].at == c.entities()[i].at);
    }
    CHECK(same);
    CHECK(differs);
}

TEST(any_frame_rate_works) {
    for (size_t i = 0; i < std::size(kFiles); ++i) {
        const MissionDef def = script(i);
        for (int32_t frame : {7, 16, 33, 250}) {
            MissionRun run(def, 42);
            playOut(run, {}, frame);
            if (!run.finished()) std::printf("  %s stuck in %s at %d ms frames\n", def.id.c_str(), run.phase().id.c_str(), frame);
            CHECK(run.finished());
        }
    }
}

TEST(every_phase_is_a_checkpoint_to_resume_from) {
    for (size_t i = 0; i < std::size(kFiles); ++i) {
        const MissionDef def = script(i);
        for (size_t phase = 1; phase < def.phases.size(); ++phase) {
            MissionRun run(def, 42);
            MissionBot bot;
            while (!run.finished() && run.phaseIndex() < phase) run.advance(bot.play(run, 100), 100);
            CHECK(run.checkpoint().phase == phase);
            MissionRun again(def, 42, &run.checkpoint());
            CHECK(again.phaseIndex() == phase);
            CHECK(again.items() == run.items());
            CHECK(again.clockMs() == run.checkpoint().clockMs);
            CHECK(run.clockMs() - again.clockMs() <= kMissionStepMs);  // an answer opens a phase between two steps
            CHECK(again.player() == run.player());
            playOut(again, {});
            CHECK(again.finished());
        }
    }
}

TEST(a_checkpoint_of_another_mission_is_ignored) {
    const MissionDef first = script(0), second = script(1);
    MissionRun run(first, 42);
    playOut(run, {});
    MissionRun other(second, 42, &run.checkpoint());
    CHECK(other.phaseIndex() == 0);
    CHECK(other.player() == second.spawn);
}

TEST(cold_costs_the_phase_not_the_mission) {
    const MissionDef def = script(1);
    MissionRun run(def, 42);
    // Stand in the open, away from everything, and freeze.
    MissionInput in;
    in.at = {def.spawn.x, -9000};
    while (run.setbacks() == 0 && run.playedMs() < 30 * 60'000) run.advance(in, 100);
    CHECK(run.setbacks() == 1);
    CHECK(!run.finished());
    CHECK(run.player() == def.spawn);
    CHECK(run.warmth() > Fixed::ratio(4, 10));
    playOut(run, {});
    CHECK(run.finished());
    CHECK(run.ending().id == "marked");
}

TEST(hyenas_catch_whoever_stands_in_the_open) {
    const MissionDef def = script(1);
    MissionRun run(def, 42);
    MissionBot bot;
    while (run.phaseIndex() == 0) run.advance(bot.play(run, 100), 100);
    const int32_t before = run.setbacks();
    MissionInput in;
    in.at = {2200, -1400};  // on the old hyena's path
    for (int k = 0; k < 3000 && run.setbacks() == before; ++k) run.advance(in, 100);
    CHECK(run.setbacks() == before + 1);
    CHECK(run.timesSeen() > 0);
    CHECK(run.phase().id == "eyes");
}

TEST(cover_hides_and_running_does_not) {
    const MissionDef def = script(3);
    MissionRun run(def, 42);
    MissionInput in;
    in.at = {13600, 2200};
    for (int k = 0; k < 5; ++k) run.advance(in, 100);
    CHECK(run.hidden());
    in.at = {13650, 2200};  // 50 cm in a tenth of a second: running
    run.advance(in, 100);
    CHECK(!run.hidden());
}

TEST(walking_is_never_mistaken_for_running) {
    const MissionDef def = script(3);
    for (int32_t frame : {7, 16, 33, 41, 250}) {
        MissionRun run(def, 42);
        MissionInput in;
        in.at = {13100, 2200};
        run.advance(in, 1000);
        bool hidden = true;
        // Walks through the reeds, 3 m/s for 3 s.
        for (int32_t t = frame; t <= 3000; t += frame) {
            in.at.x = 13100 + 300 * t / 1000;
            run.advance(in, frame);
            if (t > 500) hidden &= run.hidden();
        }
        CHECK(hidden);
    }
}

TEST(tracks_are_read_in_order) {
    const MissionDef def = script(2);
    MissionRun run(def, 42);
    MissionBot bot;
    while (!run.objectiveDone(0)) run.advance(bot.play(run, 100), 100);
    std::vector<size_t> usable;
    for (size_t i = 0; i < run.entities().size(); ++i)
        if (run.entityUsable(i)) usable.push_back(i);
    CHECK(usable.size() == 1);
}

TEST(choices_shape_the_ending) {
    const MissionDef def = script(3);
    MissionRun hands(def, 42), stick(def, 42);
    playOut(hands, {true, false, false, 0});
    playOut(stick, {true, false, false, 1});
    CHECK(hands.ending().id == "patient");
    CHECK(stick.ending().id == "gift_returned");
}

TEST(deadlines_can_be_met_and_missed) {
    for (size_t i : {size_t{0}, size_t{4}}) {
        const MissionDef def = script(i);
        MissionRun quick(def, 42), slow(def, 42);
        playOut(quick, {});
        CHECK(quick.endingIndex() + 1 < def.endings.size());
        MissionInput still;
        still.at = def.spawn;
        while (slow.hour() < 30) slow.advance(still, 1000);
        playOut(slow, {});
        CHECK(slow.finished());
        CHECK(slow.endingIndex() + 1 == def.endings.size());
    }
}

TEST(the_opening_plays_as_a_chain_and_changes_the_world) {
    const MissionCampaign rules = opening();
    MissionCampaign campaign = rules;
    Simulation sim(world(42));
    Fixed influence, resistance;
    for (const Band& b : sim.bands())
        if (b.isPlayerBand) { influence = b.influence; resistance = b.resistance; }
    size_t played = 0;
    while (const MissionDef* def = campaign.next(sim.missionLog())) {
        CHECK(def->id == rules.missions()[played].id);
        MissionRun run = campaign.begin(*def, sim);
        CHECK(static_cast<int32_t>(sim.world().tick % kTicksPerDay) == def->startHour);
        CHECK(!campaign.complete(run, sim));  // not finished yet
        const Tick start = sim.world().tick;
        const int32_t hour = run.hour();
        MissionBot bot;
        while (!run.finished() && run.playedMs() < 60 * 60'000) {
            run.advance(bot.play(run, 100), 100);
            campaign.sync(run, sim);
        }
        CHECK(campaign.complete(run, sim));
        CHECK(!campaign.complete(run, sim));  // rewards are given once
        CHECK(sim.world().tick - start == static_cast<Tick>(run.hour() - hour));
        if (++played > rules.missions().size()) break;
    }
    CHECK(played == 5);
    const MissionLog& log = sim.missionLog();
    CHECK(log.records.size() == 5);
    CHECK(log.checkpoint.mission == 0);
    CHECK(log.trustOf("C006") >= 2);  // Oru
    CHECK(log.trustOf("C026") >= 2);  // Hollo
    CHECK(!log.skills.empty());
    for (const Band& b : sim.bands())
        if (b.isPlayerBand) CHECK(b.influence >= influence && b.influence <= Fixed::one());
}

TEST(mission_progress_survives_a_save) {
    MissionCampaign campaign = opening();
    Simulation sim(world(42));
    const std::vector<uint8_t> untouched = sim.save();
    const std::string tag = "MISN";
    CHECK(std::search(untouched.begin(), untouched.end(), tag.begin(), tag.end()) == untouched.end());

    const MissionDef* first = campaign.next(sim.missionLog());
    MissionRun run = campaign.begin(*first, sim);
    MissionBot bot;
    while (run.phaseIndex() < 2) { run.advance(bot.play(run, 100), 100); campaign.sync(run, sim); }

    std::string error;
    std::optional<Simulation> restored = Simulation::load(sim.save(), &error);
    CHECK(restored.has_value());
    if (!restored) return;
    Simulation& loaded = *restored;
    CHECK(loaded.stateHash() == sim.stateHash());
    CHECK(loaded.missionLog().checkpoint.phase == 2);
    MissionCampaign fresh = opening();
    MissionRun resumed = fresh.begin(*fresh.next(loaded.missionLog()), loaded);
    CHECK(resumed.phaseIndex() == 2);
    CHECK(loaded.world().tick == sim.world().tick);  // resuming does not skip a day
    while (!resumed.finished()) { resumed.advance(bot.play(resumed, 100), 100); fresh.sync(resumed, loaded); }
    CHECK(fresh.complete(resumed, loaded));

    const std::optional<Simulation> again = Simulation::load(loaded.save(), &error);
    CHECK(again.has_value());
    if (!again) return;
    const Simulation& after = *again;
    CHECK(after.missionLog().records.size() == 1);
    CHECK(after.missionLog().skills == loaded.missionLog().skills);
    CHECK(fresh.next(after.missionLog())->id == "E1-M02");
}

TEST(the_film_is_two_minutes_and_has_a_summary) {
    FilmDef film;
    std::string error;
    CHECK(loadFilm(readFile("e1-f01-waking"), film, error));
    CHECK(film.totalMs() == 120'000);
    CHECK(!film.summary.empty());
    CHECK(script(0).filmBefore == film.id);
}

TEST(broken_scripts_are_refused) {
    const std::string good = readFile(kFiles[0]);
    MissionDef def;
    std::string error;
    auto refused = [&](const std::string& text) {
        error.clear();
        return !loadMission(text, def, error) && !error.empty();
    };
    CHECK(!refused(good));
    CHECK(refused(""));
    CHECK(refused("[]"));
    CHECK(refused(good.substr(0, good.size() / 2)));
    CHECK(refused(replaced(good, "\"target\": \"stream\"", "\"target\": \"river\"")));
    CHECK(refused(replaced(good, "\"type\": \"reach\"", "\"type\": \"fly\"")));
    CHECK(refused(replaced(good, "\"radius\": 3", "\"radius\": 3.5")));
    CHECK(refused(replaced(good, "\"text\": \"o_stone\"", "\"text\": \"o_missing\"")));
    CHECK(refused(replaced(good, "\"phases\": [\"hunger\"]", "\"phases\": [\"supper\"]")));
    CHECK(refused(replaced(good, "\"after\": \"find_water\"", "\"after\": \"drink\"")));
    CHECK(refused(replaced(good, "\"id\": \"after_dark\",", "\"id\": \"after_dark\", \"when\": {\"max_seen\": 1},")));
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) { std::puts("usage: radici_mission_tests <data/missions/era1> [filter]"); return EXIT_FAILURE; }
    g_folder = argv[1];
    const char* only = argc > 2 ? argv[2] : nullptr;
    for (const auto& t : registry()) {
        if (only && std::string(t.name).find(only) == std::string::npos) continue;
        const int before = g_failures;
        std::printf("[ RUN  ] %s\n", t.name);
        t.fn();
        std::printf("[ %s ] %s\n", g_failures == before ? " OK " : "FAIL", t.name);
    }
    std::printf("\n%d checks, %d failures\n", g_checks, g_failures);
    return g_checks > 0 && g_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

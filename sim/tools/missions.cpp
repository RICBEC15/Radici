// Plays the opening missions without graphics and prints what happened.
//   radici_missions data/missions/era1 [seed]
#include "radici/sim/mission_bot.hpp"
#include "radici/sim/simulation.hpp"

#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>

using namespace radici::sim;

int main(int argc, char** argv) {
    if (argc < 2) { std::puts("usage: radici_missions <data/missions/era1> [seed]"); return 2; }
    static const char* const kFiles[] = {"e1-m01-first-light", "e1-m02-the-cold-night", "e1-m03-tracks-in-the-mud",
                                         "e1-m04-gifts-at-the-stone", "e1-m05-the-child-in-the-reeds"};
    MissionCampaign campaign;
    for (const char* name : kFiles) {
        std::ifstream in(std::string(argv[1]) + "/" + name + ".json", std::ios::binary);
        const std::string text{std::istreambuf_iterator<char>(in), {}};
        MissionDef def;
        std::string error;
        if (!loadMission(text, def, error)) { std::printf("%s: %s\n", name, error.c_str()); return 1; }
        campaign.add(std::move(def));
    }
    WorldConfig config;
    config.seed = argc > 2 ? std::strtoull(argv[2], nullptr, 10) : 42;
    Simulation sim(config);
    while (const MissionDef* def = campaign.next(sim.missionLog())) {
        MissionRun run = campaign.begin(*def, sim);
        MissionBot bot({true, true, true, 1});
        std::printf("\n== %s %s (budget %d min)\n", def->id.c_str(), def->title.c_str(), def->budgetMinutes());
        while (!run.finished() && run.playedMs() < 60 * 60'000) {
            run.advance(bot.play(run, kMissionStepMs), kMissionStepMs);
            campaign.sync(run, sim);
            for (const MissionEvent& e : run.takeEvents()) {
                const int s = run.playedMs() / 1000;
                if (e.kind == MissionEventKind::Say) std::printf("  %2d:%02d  %s\n", s / 60, s % 60, def->line(e.key).c_str());
                if (e.kind == MissionEventKind::PhaseOpened) std::printf("  %2d:%02d  [%s] hour %d\n", s / 60, s % 60, e.key.c_str(), run.hour());
                if (e.kind == MissionEventKind::Seen || e.kind == MissionEventKind::Setback)
                    std::printf("  %2d:%02d  ! %s %s\n", s / 60, s % 60, e.kind == MissionEventKind::Seen ? "seen by" : "set back by", e.key.c_str());
            }
        }
        if (!campaign.complete(run, sim)) { std::puts("  NOT FINISHED"); return 1; }
        std::printf("  -> %s: %s\n", run.ending().id.c_str(), def->line(run.ending().text).c_str());
    }
    return 0;
}

// Headless runner for balancing (docs/eras/era-1-band.md §12, docs/eras/era-2-tribes-and-villages.md §12).
//
//   radici_headless [--seed N] [--runs R] [--years Y] [--assist] [--verbose] [--save FILE]
//   radici_headless --chapter KEY [--seed N] [--runs R]     (KEY: meeting, settlement, festival, engagement, free)
//
// Runs R worlds with seeds N..N+R-1 for Y in-game years and reports when the player's band lineage
// first held each meme, how often fire was lost, how often the band split, when era 2 began, and how the
// villages, raids and the personal story went.
// --assist plays a light-touch, warm Immortal (autopilot.hpp): gift of fire, two demonstrations, inspire and
// calm every five years, time with her every day, warm answers to every Moment, a proposal when she is ready.
// --chapter builds the world for a "Start at…" chapter and reports how long the history took to generate.
#include "radici/sim/autopilot.hpp"
#include "radici/sim/chapters.hpp"
#include "radici/sim/simulation.hpp"

#include <chrono>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <future>
#include <map>
#include <thread>
#include <string>
#include <vector>

using namespace radici::sim;

namespace {

struct RunResult {
    std::map<MemeId, int> firstYear;  // root meme -> year first known in the player lineage
    int fireOut = 0;          // the flame went out
    int fireForgotten = 0;    // the knowledge of keeping fire died out in a band of the lineage
    int splits = 0;
    int memesLost = 0;
    int taboos = 0;
    int era2Year = -1;        // era 2 conditions first met
    int settledYear = -1;     // the Immortal's band founds its village
    int meetingYear = -1;
    int engagedYear = -1;
    int raids = 0, wars = 0, famines = 0, peaces = 0, violentDeaths = 0;
    int momentsLived = 0, momentsMissed = 0;
    int finalPopulation = 0;
    int peakPopulation = 0;
    bool extinct = false;
};

RunResult runOne(uint64_t seed, int years, bool assist, bool verbose, const char* savePath) {
    WorldConfig cfg;
    cfg.seed = seed;
    Simulation s(cfg);
    RunResult r;
    size_t seenEvents = 0;
    AutopilotOptions o;
    o.influence = assist;
    o.story = assist;
    Autopilot pilot(o);
    auto inLineage = [&](const Simulation& sim, const std::string&, uint16_t band) { return sim.inPlayerLineage(band); };
    const std::string root;

    for (int y = 0; y < years; ++y) {
        for (int d = 0; d < static_cast<int>(kDaysPerYear); ++d) {
            pilot.day(s);
            s.runDays(1);
        }

        int pop = 0;
        for (const auto& b : s.bands()) {
            if (!inLineage(s, root, b.index)) continue;
            pop += static_cast<int>(s.bandSize(b.index));
            for (MemeId m : b.knownMemes)
                r.firstYear.emplace(m, y + 1);
            if (r.era2Year < 0 && s.era1Progress(b.index).ready()) r.era2Year = y + 1;
        }
        r.peakPopulation = std::max(r.peakPopulation, pop);
        r.finalPopulation = pop;

        for (; seenEvents < s.events().size(); ++seenEvents) {
            const Event& e = s.events()[seenEvents];
            if (!inLineage(s, root, e.band)) continue;
            switch (e.kind) {
                case EventKind::FireLost: ++r.fireOut; break;
                case EventKind::BandSplit: ++r.splits; break;
                case EventKind::MemeLost:
                    ++r.memesLost;
                    if (e.a == s.memes().byKey("tech.fire_keeping")) ++r.fireForgotten;
                    break;
                case EventKind::TabooFormed: ++r.taboos; break;
                case EventKind::Settled:
                    if (e.a == 1 && r.settledYear < 0) r.settledYear = y + 1;
                    break;
                case EventKind::Raid: ++r.raids; break;
                case EventKind::WarBegan: ++r.wars; break;
                case EventKind::PeaceMade: ++r.peaces; break;
                case EventKind::Famine: ++r.famines; break;
                case EventKind::Death:
                    if (e.a == static_cast<uint32_t>(DeathCause::Violence)) ++r.violentDeaths;
                    break;
                case EventKind::MomentLived:
                    ++r.momentsLived;
                    if ((e.a & 0xFFFF) == static_cast<uint32_t>(MomentId::TheMeeting)) r.meetingYear = y + 1;
                    break;
                case EventKind::MomentMissed: ++r.momentsMissed; break;
                case EventKind::Engaged: r.engagedYear = y + 1; break;
                case EventKind::Discovery:
                    if (verbose) {
                        for (const auto& d : s.discoveries())
                            if (d.id == e.a)
                                std::printf("  year %3d  %-8s discovers %s\n", y + 1, s.bands()[e.band].name.c_str(), d.key.c_str());
                    }
                    break;
                default: break;
            }
        }
        if (verbose && (y + 1) % 25 == 0) {
            std::printf("  year %3d  lineage population %d, bands %zu, world population %zu\n", y + 1, pop,
                        s.bands().size(), s.pop().size());
        }
        if (pop == 0) { r.extinct = true; break; }
    }
    if (savePath) {
        std::vector<uint8_t> bytes = s.save(1);
        std::ofstream(savePath, std::ios::binary).write(reinterpret_cast<const char*>(bytes.data()),
                                                        static_cast<std::streamsize>(bytes.size()));
        std::printf("saved %zu bytes to %s\n", bytes.size(), savePath);
    }
    return r;
}

int chapterMode(const char* key, uint64_t seed, int runs) {
    const ChapterInfo* info = findChapter(key);
    if (!info) { std::printf("unknown chapter %s\n", key); return 2; }
    std::printf("Start at \"%s\": %d worlds\n\n", info->title, runs);
    std::printf("%-6s %8s %9s %8s %7s %6s %5s  %s\n", "seed", "reached", "attempts", "years", "seconds", "people", "era", "bond (aff/trust/safety)");
    for (int k = 0; k < runs; ++k) {
        ChapterStart start;
        start.seed = seed + static_cast<uint64_t>(k);
        start.chapter = info->id;
        ChapterReport rep;
        const auto t0 = std::chrono::steady_clock::now();
        auto s = startAtChapter(start, &rep);
        const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        const Bond& b = s->story().bond;
        std::printf("%-6llu %8s %9d %8d %7.1f %6zu %5d  %.0f/%.0f/%.0f\n", static_cast<unsigned long long>(start.seed),
                    rep.reached ? "yes" : "NO", rep.attempts, rep.yearsSimulated, secs, s->pop().size(), s->world().era,
                    b.affection.toDouble(), b.trust.toDouble(), b.safety.toDouble());
    }
    return 0;
}

int median(std::vector<int> v) {
    if (v.empty()) return -1;
    std::sort(v.begin(), v.end());
    return v[v.size() / 2];
}

}  // namespace

int main(int argc, char** argv) {
    uint64_t seed = 1;
    int runs = 20, years = 300;
    bool assist = false, verbose = false;
    const char* savePath = nullptr;
    const char* chapter = nullptr;
    for (int k = 1; k < argc; ++k) {
        auto next = [&]() { return k + 1 < argc ? argv[++k] : "0"; };
        if (!std::strcmp(argv[k], "--seed")) seed = std::strtoull(next(), nullptr, 10);
        else if (!std::strcmp(argv[k], "--runs")) runs = std::atoi(next());
        else if (!std::strcmp(argv[k], "--years")) years = std::atoi(next());
        else if (!std::strcmp(argv[k], "--assist")) assist = true;
        else if (!std::strcmp(argv[k], "--verbose")) verbose = true;
        else if (!std::strcmp(argv[k], "--save")) savePath = next();
        else if (!std::strcmp(argv[k], "--chapter")) chapter = next();
        else { std::printf("unknown option %s\n", argv[k]); return 2; }
    }

    if (chapter) return chapterMode(chapter, seed, runs);

    MemeRegistry content;
    std::vector<RunResult> results;
    if (verbose) {
        for (int k = 0; k < runs; ++k) {
            std::printf("run %d (seed %llu)\n", k, static_cast<unsigned long long>(seed + k));
            results.push_back(runOne(seed + k, years, assist, verbose, k == 0 ? savePath : nullptr));
        }
    } else {
        // Worlds are independent: run them in parallel, one per core.
        const int lanes = static_cast<int>(std::max(1u, std::thread::hardware_concurrency()));
        for (int first = 0; first < runs; first += lanes) {
            std::vector<std::future<RunResult>> batch;
            for (int k = first; k < std::min(runs, first + lanes); ++k)
                batch.push_back(std::async(std::launch::async, runOne, seed + k, years, assist, false,
                                           k == 0 ? savePath : nullptr));
            for (auto& f : batch) results.push_back(f.get());
        }
    }

    std::printf("\nRadici era 1-2 balance report: %d runs x %d years%s\n\n", runs, years, assist ? " (assisted player)" : "");
    std::printf("%-26s %10s %12s\n", "meme", "reached", "median year");
    for (const auto& d : content.all()) {
        std::vector<int> ys;
        for (const auto& r : results) {
            auto it = r.firstYear.find(d.id);
            if (it != r.firstYear.end()) ys.push_back(it->second);
        }
        std::printf("%-26s %9d%% %12d\n", d.key.c_str(), static_cast<int>(100 * ys.size() / results.size()), median(ys));
    }
    auto pct = [&](auto pred) {
        int n = 0;
        for (const auto& r : results) n += pred(r) ? 1 : 0;
        return static_cast<int>(100 * n / static_cast<int>(results.size()));
    };
    std::vector<int> era2, pop, peak, lost, taboos;
    for (const auto& r : results) {
        if (r.era2Year > 0) era2.push_back(r.era2Year);
        pop.push_back(r.finalPopulation);
        peak.push_back(r.peakPopulation);
        lost.push_back(r.memesLost);
        taboos.push_back(r.taboos);
    }
    std::vector<int> outs;
    for (const auto& r : results) outs.push_back(r.fireOut);
    std::printf("\nfire went out (median)      %d times\n", median(outs));
    std::printf("fire knowledge lost         %d%% of runs\n", pct([](const RunResult& r) { return r.fireForgotten > 0; }));
    std::printf("band split at least once    %d%%\n", pct([](const RunResult& r) { return r.splits > 0; }));
    std::printf("lineage extinct             %d%%\n", pct([](const RunResult& r) { return r.extinct; }));
    std::printf("era 2 ready                 %d%% of runs, median year %d\n", static_cast<int>(100 * era2.size() / results.size()), median(era2));
    std::printf("memes lost (median)         %d\n", median(lost));
    std::printf("taboos formed (median)      %d\n", median(taboos));
    std::printf("lineage population          median final %d, median peak %d\n", median(pop), median(peak));
    auto stat = [&](const char* label, auto get) {
        std::vector<int> v;
        for (const auto& r : results)
            if (get(r) >= 0) v.push_back(get(r));
        std::printf("%-27s %d%% of runs, median %d\n", label, static_cast<int>(100 * v.size() / results.size()), median(v));
    };
    std::printf("\nEra 2\n");
    stat("Immortal's village founded", [](const RunResult& r) { return r.settledYear; });
    stat("raids (lineage, per run)", [](const RunResult& r) { return r.raids; });
    stat("wars", [](const RunResult& r) { return r.wars > 0 ? r.wars : -1; });
    stat("peace made", [](const RunResult& r) { return r.peaces > 0 ? r.peaces : -1; });
    stat("famines", [](const RunResult& r) { return r.famines > 0 ? r.famines : -1; });
    stat("violent deaths", [](const RunResult& r) { return r.violentDeaths; });
    if (assist) {
        std::printf("\nThe personal story (warm stand-in player)\n");
        stat("the Meeting (year)", [](const RunResult& r) { return r.meetingYear; });
        stat("engaged (year)", [](const RunResult& r) { return r.engagedYear; });
        stat("engaged, years after village", [](const RunResult& r) {
            return r.engagedYear >= 0 && r.settledYear >= 0 ? r.engagedYear - r.settledYear : -1; });
        stat("Moments lived", [](const RunResult& r) { return r.momentsLived; });
        stat("Moments missed", [](const RunResult& r) { return r.momentsMissed; });
    }
    return 0;
}

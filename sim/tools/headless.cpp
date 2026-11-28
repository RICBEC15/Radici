// Headless era 1 runner for balancing (docs/eras/era-1-band.md §12).
//
//   radici_headless [--seed N] [--runs R] [--years Y] [--assist] [--verbose] [--save FILE]
//
// Runs R worlds with seeds N..N+R-1 for Y in-game years and reports when the player's band lineage
// first held each meme, how often fire was lost, how often the band split, and when era 2 became possible.
// --assist simulates a light-touch player (gift of fire, two demonstrations).
#include "radici/sim/simulation.hpp"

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
    int era2Year = -1;
    int finalPopulation = 0;
    int peakPopulation = 0;
    bool extinct = false;
};

// The player's lineage: the starting band and every band that split from it (names "Ash", "Ash-3", "Ash-3-7"...).
bool inLineage(const Simulation& s, const std::string& root, uint16_t band) {
    const std::string& name = s.bands()[band].name;
    return name == root || name.rfind(root + "-", 0) == 0;
}

// The band the Immortal walks with: the largest band of the lineage.
int playerBand(const Simulation& s, const std::string& root) {
    int best = -1;
    size_t bestSize = 0;
    for (const auto& b : s.bands()) {
        size_t n = s.bandSize(b.index);
        if (inLineage(s, root, b.index) && n > bestSize) { best = b.index; bestSize = n; }
    }
    return best;
}

RunResult runOne(uint64_t seed, int years, bool assist, bool verbose, const char* savePath) {
    WorldConfig cfg;
    cfg.seed = seed;
    Simulation s(cfg);
    RunResult r;
    const MemeId flake = s.memes().byKey("tech.sharp_flake");
    const MemeId knapping = s.memes().byKey("tech.knapping");
    const std::string root = s.bands()[0].name;
    size_t seenEvents = 0;

    for (int y = 0; y < years; ++y) {
        const int pb = playerBand(s, root);
        if (assist && pb >= 0) {
            const uint16_t b = static_cast<uint16_t>(pb);
            if (y == 0) s.giftFire(b);
            if (y == 1) s.teach(b, flake);
            if (y == 3) s.teach(b, knapping);
            if (y % 5 == 4) {
                // Inspire the most curious adult of the band, then calm the band down.
                size_t best = SIZE_MAX;
                for (size_t i = 0; i < s.pop().size(); ++i) {
                    if (s.pop().band[i] != b || s.ageYears(i) < Fixed::fromInt(15)) continue;
                    if (best == SIZE_MAX || s.pop().genome[i].get(Curiosity) > s.pop().genome[best].get(Curiosity)) best = i;
                }
                if (best != SIZE_MAX) s.inspire(s.pop().id[best]);
                s.calm(b);
            }
        }
        s.runYears(1);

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
    for (int k = 1; k < argc; ++k) {
        auto next = [&]() { return k + 1 < argc ? argv[++k] : "0"; };
        if (!std::strcmp(argv[k], "--seed")) seed = std::strtoull(next(), nullptr, 10);
        else if (!std::strcmp(argv[k], "--runs")) runs = std::atoi(next());
        else if (!std::strcmp(argv[k], "--years")) years = std::atoi(next());
        else if (!std::strcmp(argv[k], "--assist")) assist = true;
        else if (!std::strcmp(argv[k], "--verbose")) verbose = true;
        else if (!std::strcmp(argv[k], "--save")) savePath = next();
        else { std::printf("unknown option %s\n", argv[k]); return 2; }
    }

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

    std::printf("\nRadici era 1 balance report: %d runs x %d years%s\n\n", runs, years, assist ? " (assisted player)" : "");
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
    return 0;
}

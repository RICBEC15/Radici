// C interface to the Era 1 simulation for the browser demo (compiled to WebAssembly by build.sh).
//
// The page never sees C++ types: state crosses the boundary as compact JSON text, saves as raw RDCS bytes.
// One world lives in this module at a time. All numbers in [0,1] are sent as integers in per mille.
#include "radici/sim/simulation.hpp"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#define RD_EXPORT(name) extern "C" __attribute__((export_name(#name)))

using namespace radici::sim;

// The wasm32 libc++ ships without the exception runtime. The few library paths that would throw
// (allocation failure, out of range) trap instead; the simulation itself never throws.
extern "C" void* __cxa_allocate_exception(std::size_t) { __builtin_trap(); }
extern "C" void __cxa_throw(void*, void*, void (*)(void*)) { __builtin_trap(); }

namespace {

std::optional<Simulation> g_sim;
std::string g_text;            // last JSON (or error) produced for the page
std::vector<uint8_t> g_bytes;  // save bytes, in either direction

constexpr uint32_t kBuildId = 1;  // stored in saves made by the demo

struct Json {
    std::string& s;
    void raw(std::string_view v) { s.append(v); }
    void num(int64_t v) { s.append(std::to_string(v)); }
    void str(std::string_view v) {
        s.push_back('"');
        for (char c : v) {
            if (static_cast<unsigned char>(c) < 0x20) continue;
            if (c == '"' || c == '\\') s.push_back('\\');
            s.push_back(c);
        }
        s.push_back('"');
    }
    void key(std::string_view k) { str(k); s.push_back(':'); }
    void kv(std::string_view k, int64_t v) { key(k); num(v); s.push_back(','); }
    void close(char c) {  // replaces a trailing comma with the closing bracket
        if (!s.empty() && s.back() == ',') s.back() = c;
        else s.push_back(c);
    }
};

int permille(Fixed f) { return static_cast<int>((static_cast<int64_t>(f.raw) * 1000) / Fixed::kOne); }
int permille(Unit16 u) { return permille(unitToFixed(u)); }

uint32_t finish(std::string& s) { return static_cast<uint32_t>(s.size()); }

bool recent(const Population& pop, size_t i, MemoryKind kind, Tick now, Tick window) {
    for (const Memory& m : pop.memories[i])
        if (m.kind == kind && m.tick + window >= now) return true;
    return false;
}

}  // namespace

// --- Buffers ----------------------------------------------------------------
RD_EXPORT(rd_text_ptr) const char* rd_text_ptr() { return g_text.data(); }
RD_EXPORT(rd_text_len) uint32_t rd_text_len() { return static_cast<uint32_t>(g_text.size()); }
RD_EXPORT(rd_bytes_ptr) uint8_t* rd_bytes_ptr() { return g_bytes.data(); }
RD_EXPORT(rd_bytes_len) uint32_t rd_bytes_len() { return static_cast<uint32_t>(g_bytes.size()); }
// Makes room for n bytes that the page writes before calling rd_load.
RD_EXPORT(rd_bytes_reserve) uint8_t* rd_bytes_reserve(uint32_t n) {
    g_bytes.assign(n, 0);
    return g_bytes.data();
}

// --- World lifecycle ----------------------------------------------------------
RD_EXPORT(rd_new) int rd_new(uint32_t seed, int bands, int foundersPerBand) {
    WorldConfig cfg;
    cfg.seed = seed;
    cfg.bands = bands < 1 ? 1 : bands > 8 ? 8 : bands;
    cfg.foundersPerBand = foundersPerBand < 8 ? 8 : foundersPerBand > 40 ? 40 : foundersPerBand;
    g_sim.emplace(cfg);
    return 1;
}

RD_EXPORT(rd_save) uint32_t rd_save() {
    if (!g_sim) return 0;
    g_bytes = g_sim->save(kBuildId);
    return static_cast<uint32_t>(g_bytes.size());
}

// Loads the bytes previously written into the buffer from rd_bytes_reserve. 1 on success; else the reason is in the text buffer.
RD_EXPORT(rd_load) int rd_load() {
    std::string error;
    auto loaded = Simulation::load(g_bytes, &error);
    if (!loaded) {
        g_text = error.empty() ? "unreadable save" : error;
        return 0;
    }
    g_sim.emplace(std::move(*loaded));
    return 1;
}

RD_EXPORT(rd_hash_lo) uint32_t rd_hash_lo() { return g_sim ? static_cast<uint32_t>(g_sim->stateHash()) : 0; }
RD_EXPORT(rd_hash_hi) uint32_t rd_hash_hi() { return g_sim ? static_cast<uint32_t>(g_sim->stateHash() >> 32) : 0; }

// --- Time -----------------------------------------------------------------------
RD_EXPORT(rd_run_days) int rd_run_days(int days) {
    if (!g_sim || days <= 0) return 0;
    g_sim->runDays(days);
    return days;
}

// Runs day by day until an event whose kind is in kindMask (bit = EventKind) happens in `band`
// (any band if band < 0), or maxDays pass. Returns the number of days run.
RD_EXPORT(rd_run_until) int rd_run_until(int maxDays, uint32_t kindMask, int band) {
    if (!g_sim) return 0;
    for (int d = 1; d <= maxDays; ++d) {
        const size_t before = g_sim->events().size();
        g_sim->runDays(1);
        const auto& ev = g_sim->events();
        for (size_t k = before; k < ev.size(); ++k)
            if ((kindMask & (1u << static_cast<uint32_t>(ev[k].kind))) && (band < 0 || ev[k].band == band)) return d;
    }
    return maxDays;
}

// --- The Immortal's influence -------------------------------------------------------
RD_EXPORT(rd_teach) int rd_teach(int band, uint32_t meme) { return g_sim && band >= 0 && g_sim->teach(static_cast<uint16_t>(band), meme); }
RD_EXPORT(rd_inspire) int rd_inspire(uint32_t life) { return g_sim && g_sim->inspire(life); }
RD_EXPORT(rd_calm) int rd_calm(int band) { return g_sim && band >= 0 && g_sim->calm(static_cast<uint16_t>(band)); }
RD_EXPORT(rd_gift_fire) int rd_gift_fire(int band) { return g_sim && band >= 0 && g_sim->giftFire(static_cast<uint16_t>(band)); }

// --- Read access (JSON into the text buffer; the return value is its length) -------------------

// World and bands: {"tick","seed","day","season","climate","lightning","memes","events","pop","bands":[...]}
RD_EXPORT(rd_state) uint32_t rd_state() {
    g_text.clear();
    if (!g_sim) return 0;
    const Simulation& sim = *g_sim;
    const WorldState& w = sim.world();
    const Population& pop = sim.pop();
    Json j{g_text};
    j.raw("{");
    j.kv("tick", static_cast<int64_t>(w.tick));
    j.kv("seed", static_cast<int64_t>(w.seed));
    j.kv("day", static_cast<int64_t>((w.tick - kHistoryStart) / kTicksPerDay));
    j.kv("season", static_cast<int>(seasonAt(w.tick)));
    j.kv("climate", permille(w.climateOffset));
    j.kv("lightning", w.naturalFireDaysLeft);
    j.kv("memes", static_cast<int64_t>(sim.memes().all().size()));
    j.kv("events", static_cast<int64_t>(sim.events().size()));
    j.kv("pop", static_cast<int64_t>(pop.size()));

    struct Tally { int n = 0, kids = 0, elders = 0; int64_t need[kNeedCount] = {}; };
    std::vector<Tally> tally(sim.bands().size());
    for (size_t i = 0; i < pop.size(); ++i) {
        Tally& t = tally[pop.band[i]];
        ++t.n;
        const int age = sim.ageYears(i).toInt();
        if (age < 12) ++t.kids;
        if (age >= 45) ++t.elders;
        for (int k = 0; k < kNeedCount; ++k) t.need[k] += permille(pop.needs[i][k]);
    }

    j.key("bands");
    j.raw("[");
    for (const Band& b : sim.bands()) {
        const Tally& t = tally[b.index];
        j.raw("{");
        j.kv("i", b.index);
        j.key("name"); j.str(b.name); j.raw(",");
        j.kv("n", t.n);
        j.kv("kids", t.kids);
        j.kv("elders", t.elders);
        j.kv("fire", b.hasFire ? 1 : 0);
        j.kv("inf", permille(b.influence));
        j.kv("res", permille(b.resistance));
        j.kv("mat", b.materials);
        j.kv("cond", b.conditions);
        j.kv("cw", b.contactWith);
        j.kv("cd", b.contactDaysLeft);
        j.key("need");
        j.raw("[");
        for (int k = 0; k < kNeedCount; ++k) { j.num(t.n ? t.need[k] / t.n : 0); j.raw(","); }
        j.close(']');
        j.raw(",");
        j.key("known");  // root ideas held by at least one member, with functional carriers (fidelity >= 0.3)
        j.raw("[");
        for (MemeId m : b.knownMemes) {
            j.raw("[");
            j.num(m);
            j.raw(",");
            j.num(sim.carriers(b.index, m));
            j.raw("],");
        }
        j.close(']');
        j.raw("},");
    }
    j.close(']');
    j.raw("}");
    return finish(g_text);
}

// People of one band: [{"id","born","sex","mate","mo","fa","preg","need":[4],"cur","wm","soc","lang","open","ext",
// "agr","neu","con","insp","grief","m":[[meme,fidelity],...]}]
RD_EXPORT(rd_people) uint32_t rd_people(int band) {
    g_text.clear();
    if (!g_sim) return 0;
    const Simulation& sim = *g_sim;
    const Population& pop = sim.pop();
    const Tick now = sim.world().tick;
    Json j{g_text};
    j.raw("[");
    for (size_t i = 0; i < pop.size(); ++i) {
        if (pop.band[i] != band) continue;
        const Genome& g = pop.genome[i];
        const Personality& p = pop.personality[i];
        j.raw("{");
        j.kv("id", static_cast<int64_t>(pop.id[i]));
        j.kv("born", static_cast<int64_t>(pop.born[i]));
        j.kv("sex", static_cast<int>(pop.sex[i]));
        j.kv("mate", static_cast<int64_t>(pop.mate[i]));
        j.kv("mo", static_cast<int64_t>(pop.mother[i]));
        j.kv("fa", static_cast<int64_t>(pop.father[i]));
        j.kv("preg", pop.pregnantUntil[i] != 0 ? 1 : 0);
        j.key("need");
        j.raw("[");
        for (int k = 0; k < kNeedCount; ++k) { j.num(permille(pop.needs[i][k])); j.raw(","); }
        j.close(']');
        j.raw(",");
        j.kv("cur", permille((g.get(Curiosity) + unitToFixed(p.openness)) * Fixed::ratio(1, 2)));
        j.kv("wm", permille(g.get(WorkingMemory)));
        j.kv("soc", permille(g.get(SocialLearning)));
        j.kv("lang", permille(g.get(LanguageAptitude)));
        j.kv("open", permille(p.openness));
        j.kv("ext", permille(p.extraversion));
        j.kv("agr", permille(p.agreeableness));
        j.kv("neu", permille(p.neuroticism));
        j.kv("con", permille(p.conscientiousness));
        j.kv("insp", recent(pop, i, MemoryKind::Inspired, now, 180 * kTicksPerDay) ? 1 : 0);
        j.kv("grief", recent(pop, i, MemoryKind::DeathOfKin, now, 30 * kTicksPerDay) ? 1 : 0);
        j.key("m");
        j.raw("[");
        for (const MemeHold& h : pop.memes[i]) {
            j.raw("[");
            j.num(h.meme);
            j.raw(",");
            j.num(permille(h.fidelity));
            j.raw("],");
        }
        j.close(']');
        j.raw("},");
    }
    j.close(']');
    return finish(g_text);
}

// Every idea the world knows of, content and runtime: [{"id","key","kind","cx","pre":[...],"root","rt","at"}]
RD_EXPORT(rd_memes) uint32_t rd_memes() {
    g_text.clear();
    if (!g_sim) return 0;
    Json j{g_text};
    j.raw("[");
    for (const MemeDef& d : g_sim->memes().all()) {
        j.raw("{");
        j.kv("id", d.id);
        j.key("key"); j.str(d.key); j.raw(",");
        j.kv("kind", static_cast<int>(d.kind));
        j.kv("cx", permille(d.complexity));
        j.key("pre");
        j.raw("[");
        for (MemeId m : d.prerequisites) { j.num(m); j.raw(","); }
        j.close(']');
        j.raw(",");
        j.kv("root", d.lineageRoot);
        j.kv("rt", d.runtime ? 1 : 0);
        j.kv("at", static_cast<int64_t>(d.createdAt));
        j.close('}');
        j.raw(",");
    }
    j.close(']');
    return finish(g_text);
}

// The discovery recipes: [{"id","key","res","cond","mat","need","thr","cur","wm","pre":[...],"ppm"}]
RD_EXPORT(rd_discoveries) uint32_t rd_discoveries() {
    g_text.clear();
    if (!g_sim) return 0;
    Json j{g_text};
    j.raw("[");
    for (const DiscoveryDef& d : g_sim->discoveries()) {
        j.raw("{");
        j.kv("id", d.id);
        j.key("key"); j.str(d.key); j.raw(",");
        j.kv("res", d.result);
        j.kv("cond", d.conditions);
        j.kv("mat", d.materialsAny);
        j.kv("need", d.needBit);
        j.kv("thr", permille(d.needThreshold));
        j.kv("cur", permille(d.minCuriosity));
        j.kv("wm", permille(d.minWorkingMemory));
        j.key("pre");
        j.raw("[");
        for (MemeId m : d.prerequisites) { j.num(m); j.raw(","); }
        j.close(']');
        j.raw(",");
        j.kv("ppm", d.basePpmPerDay);
        j.close('}');
        j.raw(",");
    }
    j.close(']');
    return finish(g_text);
}

// Events from index `from` (at most `max`): {"from","to","ev":[[tick,kind,band,life,a],...]}
RD_EXPORT(rd_events) uint32_t rd_events(uint32_t from, uint32_t max) {
    g_text.clear();
    if (!g_sim) return 0;
    const auto& ev = g_sim->events();
    const size_t begin = from < ev.size() ? from : ev.size();
    const size_t end = (ev.size() - begin) > max ? begin + max : ev.size();
    Json j{g_text};
    j.raw("{");
    j.kv("from", static_cast<int64_t>(begin));
    j.kv("to", static_cast<int64_t>(end));
    j.key("ev");
    j.raw("[");
    for (size_t k = begin; k < end; ++k) {
        const Event& e = ev[k];
        j.raw("[");
        j.num(static_cast<int64_t>(e.tick)); j.raw(",");
        j.num(static_cast<int>(e.kind)); j.raw(",");
        j.num(e.band); j.raw(",");
        j.num(static_cast<int64_t>(e.life)); j.raw(",");
        j.num(e.a);
        j.raw("],");
    }
    j.close(']');
    j.raw("}");
    return finish(g_text);
}

// Era 1 → era 2 readiness of one band: {"fire","grammar","rite","norms","surplus","ready"}
RD_EXPORT(rd_progress) uint32_t rd_progress(int band) {
    g_text.clear();
    if (!g_sim || band < 0 || static_cast<size_t>(band) >= g_sim->bands().size()) return 0;
    const Era1Progress p = g_sim->era1Progress(static_cast<uint16_t>(band));
    Json j{g_text};
    j.raw("{");
    j.kv("fire", p.fireMakingCarriers);
    j.kv("grammar", p.grammarCarriers);
    j.kv("rite", p.riteOrStoryCarriers);
    j.kv("norms", p.stableNorms);
    j.kv("surplus", p.surplus ? 1 : 0);
    j.kv("ready", p.ready() ? 1 : 0);
    j.close('}');
    return finish(g_text);
}

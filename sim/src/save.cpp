// RDCS save format (docs/02-technical-architecture.md §10).
//
//   Header   : magic "RDCS", u32 format version, u64 world seed, u64 tick, u32 build id, u32 chunk count
//   Table    : per chunk { fourcc, u32 chunk version, u32 compression, u64 offset, u64 stored size, u64 raw size }
//   Payloads : chunk bytes, in table order
//
// All integers little-endian. RNG state is not stored: streams derive from seed + tick.
// Compression: 0 = none. 1 = zstd is reserved and will be enabled once the Unreal build provides zstd.
#include "radici/sim/simulation.hpp"

#include <functional>
#include <map>

namespace radici::sim {

namespace {

constexpr uint32_t kFormatVersion = 1;

constexpr uint32_t fourcc(const char (&s)[5]) {
    return static_cast<uint32_t>(s[0]) | (static_cast<uint32_t>(s[1]) << 8) | (static_cast<uint32_t>(s[2]) << 16) |
           (static_cast<uint32_t>(s[3]) << 24);
}
constexpr uint32_t kMagic = fourcc("RDCS");  // bytes 'R' 'D' 'C' 'S' on disk
constexpr uint32_t kChunkWorld = fourcc("WRLD");
constexpr uint32_t kChunkLives = fourcc("LIFE");
constexpr uint32_t kChunkMemes = fourcc("MEME");
constexpr uint32_t kChunkEvents = fourcc("EVNT");
constexpr uint32_t kChunkMissions = fourcc("MISN");  // optional: written once a mission was started

// Current version of each chunk. Bump a chunk's version when its layout changes and add a migration below.
const std::map<uint32_t, uint32_t> kChunkVersions = {
    {kChunkWorld, 1}, {kChunkLives, 1}, {kChunkMemes, 1}, {kChunkEvents, 1}, {kChunkMissions, 1}};

class Writer {
public:
    std::vector<uint8_t> bytes;
    void u8(uint8_t v) { bytes.push_back(v); }
    void u16(uint16_t v) { for (int k = 0; k < 2; ++k) u8(static_cast<uint8_t>(v >> (8 * k))); }
    void u32(uint32_t v) { for (int k = 0; k < 4; ++k) u8(static_cast<uint8_t>(v >> (8 * k))); }
    void u64(uint64_t v) { for (int k = 0; k < 8; ++k) u8(static_cast<uint8_t>(v >> (8 * k))); }
    void fixed(Fixed f) { u32(static_cast<uint32_t>(f.raw)); }
    void str(const std::string& s) {
        u32(static_cast<uint32_t>(s.size()));
        bytes.insert(bytes.end(), s.begin(), s.end());
    }
};

class Reader {
public:
    Reader(const uint8_t* data, size_t size) : p_(data), end_(data + size) {}
    bool ok() const { return ok_; }
    bool atEnd() const { return p_ == end_; }
    uint8_t u8() {
        if (p_ >= end_) { ok_ = false; return 0; }
        return *p_++;
    }
    uint16_t u16() { uint16_t v = 0; for (int k = 0; k < 2; ++k) v |= static_cast<uint16_t>(u8()) << (8 * k); return v; }
    uint32_t u32() { uint32_t v = 0; for (int k = 0; k < 4; ++k) v |= static_cast<uint32_t>(u8()) << (8 * k); return v; }
    uint64_t u64() { uint64_t v = 0; for (int k = 0; k < 8; ++k) v |= static_cast<uint64_t>(u8()) << (8 * k); return v; }
    Fixed fixed() { return Fixed::fromRaw(static_cast<int32_t>(u32())); }
    std::string str() {
        uint32_t n = u32();
        if (static_cast<size_t>(end_ - p_) < n) { ok_ = false; return {}; }
        std::string s(reinterpret_cast<const char*>(p_), n);
        p_ += n;
        return s;
    }
    // Guard for counts read from the file, so a corrupt count can't allocate gigabytes.
    bool plausible(uint64_t count, size_t minBytesEach) {
        if (count > static_cast<uint64_t>(end_ - p_) / (minBytesEach ? minBytesEach : 1)) ok_ = false;
        return ok_;
    }

private:
    const uint8_t* p_;
    const uint8_t* end_;
    bool ok_ = true;
};

// Migration hook: upgrades a chunk payload from `from` to `from + 1`. Version 1 is the first format,
// so there are no steps yet. Example for the future:
//   if (id == kChunkLives && from == 1) { /* insert new column defaults */ }
bool migrateChunk(uint32_t /*id*/, uint32_t from, std::vector<uint8_t>& /*payload*/) {
    (void)from;
    return false;
}

}  // namespace

struct SaveCodec {
    static void writeWorld(const Simulation& s, Writer& w) {
        const WorldState& ws = s.world_;
        w.u64(ws.nextLifeId);
        w.u16(ws.naturalFireDaysLeft);
        w.fixed(ws.climateOffset);
        w.u32(ws.influenceSerial);
        w.u32(static_cast<uint32_t>(s.bands_.size()));
        for (const Band& b : s.bands_) {
            w.u16(b.index);
            w.str(b.name);
            w.u32(b.materials);
            w.u32(b.conditions);
            w.u8(b.hasFire ? 1 : 0);
            w.u16(b.contactDaysLeft);
            w.u16(b.contactWith);
            w.fixed(b.influence);
            w.fixed(b.resistance);
            w.u8(b.isPlayerBand ? 1 : 0);
            w.u32(static_cast<uint32_t>(b.knownMemes.size()));
            for (MemeId m : b.knownMemes) w.u32(m);
        }
    }

    static bool readWorld(Simulation& s, Reader& r) {
        WorldState& ws = s.world_;
        ws.nextLifeId = r.u64();
        ws.naturalFireDaysLeft = r.u16();
        ws.climateOffset = r.fixed();
        ws.influenceSerial = r.u32();
        uint32_t n = r.u32();
        if (!r.plausible(n, 20)) return false;
        s.bands_.resize(n);
        for (Band& b : s.bands_) {
            b.index = r.u16();
            b.name = r.str();
            b.materials = r.u32();
            b.conditions = r.u32();
            b.hasFire = r.u8() != 0;
            b.contactDaysLeft = r.u16();
            b.contactWith = r.u16();
            b.influence = r.fixed();
            b.resistance = r.fixed();
            b.isPlayerBand = r.u8() != 0;
            uint32_t k = r.u32();
            if (!r.plausible(k, 4)) return false;
            b.knownMemes.resize(k);
            for (MemeId& m : b.knownMemes) m = r.u32();
        }
        return r.ok();
    }

    static void writeLives(const Simulation& s, Writer& w) {
        const Population& p = s.pop_;
        w.u32(static_cast<uint32_t>(p.size()));
        for (size_t i = 0; i < p.size(); ++i) {
            w.u64(p.id[i]);
            w.u64(p.born[i]);
            w.u8(static_cast<uint8_t>(p.sex[i]));
            w.u16(p.band[i]);
            for (Unit16 g : p.genome[i].genes) w.u16(g);
            const Personality& q = p.personality[i];
            w.u16(q.openness); w.u16(q.conscientiousness); w.u16(q.extraversion); w.u16(q.agreeableness); w.u16(q.neuroticism);
            w.u64(p.mother[i]);
            w.u64(p.father[i]);
            w.u64(p.mate[i]);
            w.u64(p.pregnantUntil[i]);
            w.u64(p.pregnantBy[i]);
            for (Unit16 g : p.fetus[i].genes) w.u16(g);
            w.u64(p.lastBirth[i]);
            for (Unit16 n : p.needs[i]) w.u16(n);
            w.u32(static_cast<uint32_t>(p.memes[i].size()));
            for (const MemeHold& h : p.memes[i]) { w.u32(h.meme); w.u32(h.root); w.u16(h.fidelity); }
            for (const Memory& m : p.memories[i]) { w.u64(m.tick); w.u8(static_cast<uint8_t>(m.kind)); w.u32(m.subject); }
            w.u8(p.memoryHead[i]);
        }
    }

    static bool readLives(Simulation& s, Reader& r) {
        Population& p = s.pop_;
        uint32_t n = r.u32();
        if (!r.plausible(n, 64)) return false;
        p.reserve(n);
        for (uint32_t k = 0; k < n && r.ok(); ++k) {
            size_t i = p.add();
            p.id[i] = r.u64();
            p.born[i] = r.u64();
            p.sex[i] = static_cast<Sex>(r.u8() & 1);
            p.band[i] = r.u16();
            if (p.band[i] >= s.bands_.size()) return false;
            for (Unit16& g : p.genome[i].genes) g = r.u16();
            Personality& q = p.personality[i];
            q.openness = r.u16(); q.conscientiousness = r.u16(); q.extraversion = r.u16(); q.agreeableness = r.u16(); q.neuroticism = r.u16();
            p.mother[i] = r.u64();
            p.father[i] = r.u64();
            p.mate[i] = r.u64();
            p.pregnantUntil[i] = r.u64();
            p.pregnantBy[i] = r.u64();
            for (Unit16& g : p.fetus[i].genes) g = r.u16();
            p.lastBirth[i] = r.u64();
            for (Unit16& v : p.needs[i]) v = r.u16();
            uint32_t m = r.u32();
            if (!r.plausible(m, 10)) return false;
            p.memes[i].resize(m);
            for (MemeHold& h : p.memes[i]) { h.meme = r.u32(); h.root = r.u32(); h.fidelity = r.u16(); }
            for (Memory& mem : p.memories[i]) {
                mem.tick = r.u64();
                mem.kind = static_cast<MemoryKind>(r.u8());
                mem.subject = r.u32();
            }
            p.memoryHead[i] = static_cast<uint8_t>(r.u8() % kMemorySlots);
        }
        return r.ok();
    }

    static void writeMemes(const Simulation& s, Writer& w) {
        std::vector<MemeDef> vars = s.memes_.runtimeDefs();
        w.u32(s.memes_.nextVariantSerial());
        w.u32(static_cast<uint32_t>(vars.size()));
        for (const MemeDef& d : vars) {
            w.u32(d.id);
            w.str(d.key);
            w.u8(static_cast<uint8_t>(d.kind));
            w.fixed(d.complexity);
            w.u32(d.helps);
            w.u32(static_cast<uint32_t>(d.prerequisites.size()));
            for (MemeId m : d.prerequisites) w.u32(m);
            w.u32(d.parent);
            w.u32(d.lineageRoot);
            w.u64(d.createdAt);
        }
    }

    static bool readMemes(Simulation& s, Reader& r) {
        uint32_t next = r.u32();
        uint32_t n = r.u32();
        if (!r.plausible(n, 30)) return false;
        std::vector<MemeDef> vars(n);
        for (MemeDef& d : vars) {
            d.id = r.u32();
            d.key = r.str();
            d.kind = static_cast<MemeKind>(r.u8());
            d.complexity = r.fixed();
            d.helps = r.u32();
            uint32_t k = r.u32();
            if (!r.plausible(k, 4)) return false;
            d.prerequisites.resize(k);
            for (MemeId& m : d.prerequisites) m = r.u32();
            d.parent = r.u32();
            d.lineageRoot = r.u32();
            d.createdAt = r.u64();
        }
        if (!r.ok()) return false;
        s.memes_.restoreRuntime(std::move(vars), next);
        return true;
    }

    static void writeEvents(const Simulation& s, Writer& w) {
        w.u32(static_cast<uint32_t>(s.events_.size()));
        for (const Event& e : s.events_) {
            w.u64(e.tick);
            w.u8(static_cast<uint8_t>(e.kind));
            w.u16(e.band);
            w.u64(e.life);
            w.u32(e.a);
        }
    }

    static bool readEvents(Simulation& s, Reader& r) {
        uint32_t n = r.u32();
        if (!r.plausible(n, 23)) return false;
        s.events_.resize(n);
        for (Event& e : s.events_) {
            e.tick = r.u64();
            e.kind = static_cast<EventKind>(r.u8());
            e.band = r.u16();
            e.life = r.u64();
            e.a = r.u32();
        }
        return r.ok();
    }

    static void writeStrings(Writer& w, const std::vector<std::string>& v) {
        w.u32(static_cast<uint32_t>(v.size()));
        for (const std::string& s : v) w.str(s);
    }
    static bool readStrings(Reader& r, std::vector<std::string>& v) {
        const uint32_t n = r.u32();
        if (!r.plausible(n, 4)) return false;
        v.resize(n);
        for (std::string& s : v) s = r.str();
        return r.ok();
    }
    static void writeCounts(Writer& w, const std::vector<std::pair<std::string, int32_t>>& v) {
        w.u32(static_cast<uint32_t>(v.size()));
        for (const auto& [id, n] : v) { w.str(id); w.u32(static_cast<uint32_t>(n)); }
    }
    static bool readCounts(Reader& r, std::vector<std::pair<std::string, int32_t>>& v) {
        const uint32_t n = r.u32();
        if (!r.plausible(n, 8)) return false;
        v.resize(n);
        for (auto& [id, k] : v) { id = r.str(); k = static_cast<int32_t>(r.u32()); }
        return r.ok();
    }

    static void writeMissions(const Simulation& s, Writer& w) {
        const MissionLog& log = s.missionLog_;
        w.u32(static_cast<uint32_t>(log.records.size()));
        for (const MissionRecord& m : log.records) {
            w.u32(m.mission);
            w.u32(m.ending);
            w.u64(m.tick);
            w.u32(m.seconds);
            w.u16(m.setbacks);
        }
        writeCounts(w, log.trust);
        writeStrings(w, log.skills);
        const MissionCheckpoint& c = log.checkpoint;
        w.u32(c.mission);
        if (c.mission == 0) return;
        w.u32(c.phase);
        for (int32_t v : {c.x, c.y, c.clockMs, c.playedMs}) w.u32(static_cast<uint32_t>(v));
        w.fixed(c.warmth);
        w.u32(c.setbacks);
        w.u32(c.seen);
        writeCounts(w, c.items);
        w.u32(static_cast<uint32_t>(c.used.size()));
        for (int32_t v : c.used) w.u32(static_cast<uint32_t>(v));
        writeStrings(w, c.doneOptional);
        writeStrings(w, c.choices);
    }

    static bool readMissions(Simulation& s, Reader& r) {
        MissionLog& log = s.missionLog_;
        const uint32_t n = r.u32();
        if (!r.plausible(n, 22)) return false;
        log.records.resize(n);
        for (MissionRecord& m : log.records) {
            m.mission = r.u32();
            m.ending = r.u32();
            m.tick = r.u64();
            m.seconds = r.u32();
            m.setbacks = r.u16();
        }
        if (!readCounts(r, log.trust) || !readStrings(r, log.skills)) return false;
        MissionCheckpoint& c = log.checkpoint;
        c.mission = r.u32();
        if (c.mission == 0) return r.ok();
        c.phase = r.u32();
        for (int32_t* v : {&c.x, &c.y, &c.clockMs, &c.playedMs}) *v = static_cast<int32_t>(r.u32());
        c.warmth = r.fixed();
        c.setbacks = r.u32();
        c.seen = r.u32();
        if (!readCounts(r, c.items)) return false;
        const uint32_t used = r.u32();
        if (!r.plausible(used, 4)) return false;
        c.used.resize(used);
        for (int32_t& v : c.used) v = static_cast<int32_t>(r.u32());
        return readStrings(r, c.doneOptional) && readStrings(r, c.choices);
    }
};

std::vector<uint8_t> Simulation::save(uint32_t buildId) const {
    struct Chunk { uint32_t id; std::vector<uint8_t> payload; };
    std::vector<Chunk> chunks;
    auto make = [&](uint32_t id, const std::function<void(Writer&)>& fn) {
        Writer w;
        fn(w);
        chunks.push_back({id, std::move(w.bytes)});
    };
    make(kChunkWorld, [&](Writer& w) { SaveCodec::writeWorld(*this, w); });
    make(kChunkLives, [&](Writer& w) { SaveCodec::writeLives(*this, w); });
    make(kChunkMemes, [&](Writer& w) { SaveCodec::writeMemes(*this, w); });
    make(kChunkEvents, [&](Writer& w) { SaveCodec::writeEvents(*this, w); });
    if (!missionLog_.empty()) make(kChunkMissions, [&](Writer& w) { SaveCodec::writeMissions(*this, w); });

    Writer out;
    out.u32(kMagic);
    out.u32(kFormatVersion);
    out.u64(world_.seed);
    out.u64(world_.tick);
    out.u32(buildId);
    out.u32(static_cast<uint32_t>(chunks.size()));

    constexpr uint64_t kHeaderSize = 4 + 4 + 8 + 8 + 4 + 4;
    constexpr uint64_t kEntrySize = 4 + 4 + 4 + 8 + 8 + 8;
    uint64_t offset = kHeaderSize + kEntrySize * chunks.size();
    for (const Chunk& c : chunks) {
        out.u32(c.id);
        out.u32(kChunkVersions.at(c.id));
        out.u32(0);  // compression: none
        out.u64(offset);
        out.u64(c.payload.size());
        out.u64(c.payload.size());
        offset += c.payload.size();
    }
    for (const Chunk& c : chunks) out.bytes.insert(out.bytes.end(), c.payload.begin(), c.payload.end());
    return std::move(out.bytes);
}

std::optional<Simulation> Simulation::load(const std::vector<uint8_t>& bytes, std::string* error) {
    auto fail = [&](const char* why) -> std::optional<Simulation> {
        if (error) *error = why;
        return std::nullopt;
    };
    Reader r(bytes.data(), bytes.size());
    if (r.u32() != kMagic || !r.ok()) return fail("not a Radici save (bad magic)");
    const uint32_t version = r.u32();
    if (version > kFormatVersion) return fail("save is from a newer version of the game");

    Simulation s;
    s.world_.seed = r.u64();
    s.world_.tick = r.u64();
    (void)r.u32();  // build id: informational
    const uint32_t count = r.u32();
    if (!r.ok() || count > 1024) return fail("corrupt header");

    struct Entry { uint32_t id, version, compression; uint64_t offset, stored, raw; };
    std::vector<Entry> table(count);
    for (Entry& e : table) {
        e.id = r.u32(); e.version = r.u32(); e.compression = r.u32();
        e.offset = r.u64(); e.stored = r.u64(); e.raw = r.u64();
    }
    if (!r.ok()) return fail("corrupt chunk table");

    std::map<uint32_t, std::vector<uint8_t>> payloads;
    for (const Entry& e : table) {
        if (e.offset > bytes.size() || e.stored > bytes.size() - e.offset) return fail("chunk out of bounds");
        if (e.compression != 0) return fail("compressed chunks are not supported by this build");
        std::vector<uint8_t> payload(bytes.begin() + static_cast<std::ptrdiff_t>(e.offset),
                                     bytes.begin() + static_cast<std::ptrdiff_t>(e.offset + e.stored));
        auto known = kChunkVersions.find(e.id);
        if (known == kChunkVersions.end()) continue;  // unknown chunk from a newer minor build: skip
        if (e.version > known->second) return fail("chunk is from a newer version of the game");
        for (uint32_t v = e.version; v < known->second; ++v)
            if (!migrateChunk(e.id, v, payload)) return fail("no migration for an old chunk version");
        payloads[e.id] = std::move(payload);
    }
    for (uint32_t id : {kChunkWorld, kChunkLives, kChunkMemes, kChunkEvents})
        if (!payloads.count(id)) return fail("missing chunk");

    auto parse = [&](uint32_t id, bool (*fn)(Simulation&, Reader&)) {
        const auto& p = payloads[id];
        Reader cr(p.data(), p.size());
        return fn(s, cr) && cr.atEnd();
    };
    // Order matters: memes before lives (holds reference variants), world before lives (band count).
    if (!parse(kChunkWorld, &SaveCodec::readWorld)) return fail("corrupt world chunk");
    if (!parse(kChunkMemes, &SaveCodec::readMemes)) return fail("corrupt meme chunk");
    if (!parse(kChunkLives, &SaveCodec::readLives)) return fail("corrupt lives chunk");
    if (!parse(kChunkEvents, &SaveCodec::readEvents)) return fail("corrupt event chunk");
    if (payloads.count(kChunkMissions) && !parse(kChunkMissions, &SaveCodec::readMissions)) return fail("corrupt mission chunk");
    s.rebuildIndex();
    return s;
}

uint64_t Simulation::stateHash() const {
    const std::vector<uint8_t> bytes = save(0);
    uint64_t h = 1469598103934665603ull;
    for (uint8_t b : bytes) { h ^= b; h *= 1099511628211ull; }
    return h;
}

}  // namespace radici::sim

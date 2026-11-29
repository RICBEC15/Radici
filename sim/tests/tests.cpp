// Unit and soak tests for the Radici simulation core. No external test framework needed.
#include "radici/sim/chapters.hpp"
#include "radici/sim/simulation.hpp"

#include <cstdio>
#include <cstdlib>
#include <functional>
#include <set>
#include <string>
#include <vector>

using namespace radici::sim;

namespace {

int g_failures = 0;
int g_checks = 0;

#define CHECK(cond)                                                                 \
    do {                                                                            \
        ++g_checks;                                                                 \
        if (!(cond)) {                                                              \
            ++g_failures;                                                           \
            std::printf("  FAILED %s:%d: %s\n", __FILE__, __LINE__, #cond);         \
        }                                                                           \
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
#define TEST(name)                                         \
    void name();                                           \
    Register reg_##name(#name, name);                      \
    void name()

// ---------------------------------------------------------------------------

TEST(fixed_point_arithmetic) {
    CHECK(Fixed::ratio(1, 2).raw == 32768);
    CHECK((Fixed::ratio(1, 2) * Fixed::ratio(1, 2)) == Fixed::ratio(1, 4));
    CHECK((Fixed::fromInt(3) / Fixed::fromInt(4)) == Fixed::ratio(3, 4));
    CHECK((Fixed::fromInt(2) + Fixed::ratio(1, 2)).toInt() == 2);
    CHECK(clamp01(Fixed::fromInt(5)) == Fixed::one());
    CHECK(clamp01(Fixed::fromInt(-5)) == Fixed::zero());
    CHECK(fixedToUnit(Fixed::one()) == 0xFFFF);
    CHECK(fixedToUnit(Fixed::fromInt(-1)) == 0);
    CHECK(unitToFixed(fixedToUnit(Fixed::ratio(1, 4))) == Fixed::ratio(1, 4));
}

TEST(rng_streams_are_stateless_and_deterministic) {
    Pcg32 a = stream(7, SystemId::Mortality, 42, 1000);
    Pcg32 b = stream(7, SystemId::Mortality, 42, 1000);
    for (int k = 0; k < 100; ++k) CHECK(a.next() == b.next());

    // Changing any key changes the stream.
    uint32_t base = stream(7, SystemId::Mortality, 42, 1000).next();
    CHECK(stream(8, SystemId::Mortality, 42, 1000).next() != base);
    CHECK(stream(7, SystemId::Discovery, 42, 1000).next() != base);
    CHECK(stream(7, SystemId::Mortality, 43, 1000).next() != base);
    CHECK(stream(7, SystemId::Mortality, 42, 1001).next() != base);
    // Swapping entity and tick must not collide (plain XOR mixing would).
    CHECK(stream(7, SystemId::Mortality, 1000, 42).next() != base);
}

TEST(rng_ranges_and_uniformity) {
    Pcg32 r = stream(1, SystemId::World, 0, 0);
    int buckets[10] = {};
    for (int k = 0; k < 100000; ++k) {
        uint32_t v = r.below(10);
        CHECK(v < 10);
        ++buckets[v];
    }
    for (int b : buckets) CHECK(b > 9000 && b < 11000);
    for (int k = 0; k < 10000; ++k) {
        Fixed u = r.unit();
        CHECK(u >= Fixed::zero() && u < Fixed::one());
        Fixed s = r.signedUnit();
        CHECK(s >= Fixed::fromInt(-1) && s < Fixed::one());
    }
}

TEST(content_ids_are_stable) {
    CHECK(contentId("tech.fire_keeping") == contentId("tech.fire_keeping"));
    CHECK(contentId("tech.fire_keeping") != contentId("tech.fire_making"));
    CHECK((contentId("tech.fire_keeping") & kVariantBit) == 0);
    CHECK(contentId("") != 0);
}

TEST(meme_table_is_consistent) {
    MemeRegistry memes;
    std::set<MemeId> ids;
    for (const auto& d : memes.all()) {
        CHECK(ids.insert(d.id).second);                 // no collisions
        CHECK(d.lineageRoot == d.id);
        for (MemeId req : d.prerequisites) CHECK(memes.find(req) != nullptr);
    }
    for (const auto& d : era1Discoveries(memes)) {
        CHECK(d.result != kNoMeme);
        CHECK(memes.find(d.result) != nullptr);
        for (MemeId req : d.prerequisites) CHECK(memes.find(req) != nullptr);
    }
}

TEST(variants_keep_their_lineage) {
    MemeRegistry memes;
    MemeId words = memes.byKey("lang.proto_words");
    MemeDef v = *memes.find(words);
    v.parent = words;
    MemeId v1 = memes.addVariant(v);
    MemeDef v2def = *memes.find(v1);
    v2def.parent = v1;
    v2def.lineageRoot = kNoMeme;
    MemeId v2 = memes.addVariant(v2def);
    CHECK((v1 & kVariantBit) && (v2 & kVariantBit));
    CHECK(memes.find(v2)->lineageRoot == words);
}

TEST(genome_inheritance_stays_in_range_and_near_parents) {
    Pcg32 r = stream(3, SystemId::Genetics, 0, 0);
    Genome mother, father;
    mother.genes.fill(fixedToUnit(Fixed::ratio(8, 10)));
    father.genes.fill(fixedToUnit(Fixed::ratio(6, 10)));
    int64_t sum = 0;
    const int kids = 500;
    for (int k = 0; k < kids; ++k) {
        Genome c = Genome::inherit(mother, father, r);
        sum += c.genes[Curiosity];
    }
    Fixed mean = Fixed::fromRaw(static_cast<int32_t>(sum / kids));
    CHECK(mean > Fixed::ratio(65, 100) && mean < Fixed::ratio(75, 100));
}

TEST(same_seed_same_history) {
    WorldConfig cfg;
    cfg.seed = 1234;
    Simulation a(cfg), b(cfg);
    a.runYears(15);
    b.runYears(15);
    CHECK(a.stateHash() == b.stateHash());
    CHECK(a.events().size() == b.events().size());

    cfg.seed = 1235;
    Simulation c(cfg);
    c.runYears(15);
    CHECK(c.stateHash() != a.stateHash());
}

TEST(save_load_roundtrip_continues_identically) {
    WorldConfig cfg;
    cfg.seed = 99;
    Simulation a(cfg);
    a.runYears(12);
    a.giftFire(0);
    a.runDays(3);

    std::vector<uint8_t> bytes = a.save(7);
    std::string error;
    auto b = Simulation::load(bytes, &error);
    CHECK(b.has_value());
    if (!b) { std::printf("  load error: %s\n", error.c_str()); return; }
    CHECK(b->stateHash() == a.stateHash());

    a.runYears(10);
    b->runYears(10);
    CHECK(b->stateHash() == a.stateHash());
}

TEST(corrupt_saves_are_rejected) {
    WorldConfig cfg;
    Simulation a(cfg);
    a.runYears(1);
    std::vector<uint8_t> bytes = a.save();
    std::string error;

    auto badMagic = bytes;
    badMagic[0] = 'X';
    CHECK(!Simulation::load(badMagic, &error).has_value());

    auto truncated = bytes;
    truncated.resize(bytes.size() / 2);
    CHECK(!Simulation::load(truncated, &error).has_value());

    auto newer = bytes;
    newer[4] = 99;  // format version
    CHECK(!Simulation::load(newer, &error).has_value());

    std::vector<uint8_t> empty;
    CHECK(!Simulation::load(empty, &error).has_value());
}

TEST(population_invariants_over_a_century) {
    WorldConfig cfg;
    cfg.seed = 2024;
    Simulation s(cfg);
    s.runYears(100);
    const Population& p = s.pop();
    CHECK(p.size() > 0);

    std::set<LifeId> ids;
    for (size_t i = 0; i < p.size(); ++i) {
        CHECK(ids.insert(p.id[i]).second);              // LifeIds are unique
        CHECK(p.id[i] < s.world().nextLifeId);          // and never reused
        CHECK(p.band[i] < s.bands().size());
        CHECK(p.born[i] <= s.world().tick);
        CHECK(p.memes[i].size() < 64);
    }
    // Mates are reciprocal when both are alive.
    for (size_t i = 0; i < p.size(); ++i) {
        if (p.mate[i] == kNoLife) continue;
        for (size_t j = 0; j < p.size(); ++j)
            if (p.id[j] == p.mate[i]) CHECK(p.mate[j] == p.id[i]);
    }
    // Taboos are generated ideas, one per food, shared by every band that invents them.
    std::set<MemeId> taboos;
    for (const auto& e : s.events()) {
        if (e.kind != EventKind::TabooFormed) continue;
        const MemeDef* d = s.memes().find(e.a);
        CHECK(d != nullptr);
        if (!d) continue;
        CHECK(d->kind == MemeKind::Norm && d->runtime && (d->id & kVariantBit) == 0);
        CHECK(d->key.rfind("norm.taboo.food.", 0) == 0);
        taboos.insert(d->id);
    }
    CHECK(taboos.size() <= 6);
    // Each Life holds at most one variant per lineage.
    for (size_t i = 0; i < p.size(); ++i) {
        std::set<MemeId> roots;
        for (const auto& h : p.memes[i]) {
            CHECK(h.root == s.memes().find(h.meme)->lineageRoot);
            CHECK(roots.insert(h.root).second);
        }
    }
}

TEST(discoveries_respect_their_conditions) {
    WorldConfig cfg;
    cfg.seed = 77;
    cfg.bands = 4;
    Simulation s(cfg);
    s.runYears(60);
    int discoveries = 0;
    for (const auto& e : s.events()) {
        if (e.kind != EventKind::Discovery) continue;
        ++discoveries;
        for (const auto& d : s.discoveries()) {
            if (d.id != e.a) continue;
            if (d.materialsAny) CHECK((s.bands()[e.band].materials & d.materialsAny) != 0);
        }
    }
    CHECK(discoveries > 0);
}

TEST(influence_costs_and_resistance) {
    WorldConfig cfg;
    Simulation s(cfg);
    s.runDays(2);
    const MemeId flake = s.memes().byKey("tech.sharp_flake");
    int accepted = 0;
    for (int k = 0; k < 10; ++k) accepted += s.teach(0, flake) ? 1 : 0;
    CHECK(accepted == 5);  // influence 1.0, 0.2 each
    CHECK(s.bands()[0].resistance > Fixed::ratio(5, 10));
    CHECK(!s.giftFire(0));
    s.runDays(20);         // influence regenerates
    CHECK(s.giftFire(0));
    CHECK(s.bands()[0].hasFire);
    CHECK(s.carriers(0, flake, Fixed::zero()) > 0);  // somebody learned from watching

    s.runDays(40);
    const Fixed before = s.bands()[0].resistance;
    CHECK(s.calm(0));
    CHECK(s.bands()[0].resistance < before);
    size_t someone = SIZE_MAX;
    for (size_t i = 0; i < s.pop().size(); ++i)
        if (s.pop().band[i] == 0) someone = i;
    CHECK(someone != SIZE_MAX);
    if (someone != SIZE_MAX) CHECK(s.inspire(s.pop().id[someone]));
    CHECK(!s.inspire(kNoLife));
}

TEST(compile_time_ids_match_the_registry) {
    MemeRegistry memes;
    for (const auto& d : memes.all()) CHECK(memes.byKey(d.key) == contentId(d.key));
    CHECK(memeId("tech.cultivation") == memes.byKey("tech.cultivation"));
    CHECK(memeId("belief.planting_festival") == memes.byKey("belief.planting_festival"));
}

TEST(era2_content_is_consistent_and_needs_a_village) {
    MemeRegistry memes;
    for (const auto& d : era2Discoveries(memes)) {
        CHECK(d.result != kNoMeme && memes.find(d.result) != nullptr);
        for (MemeId req : d.prerequisites) CHECK(memes.find(req) != nullptr);
        CHECK((d.conditions & CondSettled) != 0);  // never fires in era 1
        CHECK(contentEra(memes, d.result) == 2);
    }
    CHECK(contentEra(memes, memes.byKey("tech.fire_keeping")) == 1);
}

namespace {
StoryState engagedStory() {
    StoryState st;
    st.stage = StoryStage::Engaged;
    st.bond.affection = Fixed::fromInt(85);
    st.bond.trust = Fixed::fromInt(80);
    st.bond.safety = Fixed::fromInt(80);
    st.bond.resentment = Fixed::zero();
    return st;
}
}  // namespace

TEST(the_meeting_waits_for_play_time_and_winter) {
    WorldConfig cfg;
    cfg.seed = 5;
    Simulation s(cfg);
    s.runYears(2);
    CHECK(s.story().pending == MomentId::None);  // no play time yet
    s.addPlayTime(600);
    bool offered = false;
    for (int d = 0; d < 400 && !offered; ++d) {
        s.runDays(1);
        offered = s.story().pending == MomentId::TheMeeting;
        if (offered) CHECK((s.bands()[static_cast<size_t>(s.playerBand())].conditions & CondCold) != 0);
    }
    CHECK(offered);
    CHECK(s.answerMoment(0));
    CHECK(s.story().stage == StoryStage::Trust);
    CHECK(s.story().livedMoment(MomentId::TheMeeting));
    CHECK(!s.answerMoment(0));  // nothing pending any more
    CHECK(s.propose(ProposalPlace::Sea, ProposalWords::Simple, ProposalGift::None) == ProposalAnswer::Unavailable);
    CHECK(s.askForIntimacy() == IntimacyAnswer::Unavailable);  // never before the engagement
}

TEST(the_engagement_needs_courtship_and_her_readiness) {
    WorldConfig cfg;
    Simulation s(cfg);
    StoryState st;
    st.stage = StoryStage::Courtship;
    st.bond.affection = Fixed::fromInt(90);
    st.bond.trust = Fixed::fromInt(90);
    st.bond.safety = Fixed::fromInt(90);
    s.setStoryForTesting(st);
    CHECK(!s.canPropose());  // festival and reconciliation not lived
    CHECK(s.propose(ProposalPlace::Grove, ProposalWords::Simple, ProposalGift::None) == ProposalAnswer::NotYet);
    CHECK(s.story().stage == StoryStage::Courtship);
    st.lived.push_back({MomentId::PlantingFestival, 1, 0});
    st.lived.push_back({MomentId::TheQuarrel, 1, 0});
    st.lived.push_back({MomentId::Reconciliation, 1, 0});
    st.bond.resentment = Fixed::fromInt(50);
    s.setStoryForTesting(st);
    CHECK(!s.canPropose());  // still hurt
    st.bond.resentment = Fixed::fromInt(10);
    s.setStoryForTesting(st);
    CHECK(s.canPropose());
    CHECK(s.propose(ProposalPlace::Grove, ProposalWords::HerLanguage, ProposalGift::CarvedStone) == ProposalAnswer::Yes);
    CHECK(s.story().free());
    // After the engagement the story is free: no scripted Moment is ever offered again.
    s.runYears(3);
    CHECK(s.story().pending == MomentId::None);
    for (const auto& e : s.events()) CHECK(e.kind != EventKind::MomentOffered);
}

TEST(consent_is_built_into_her_ai) {
    WorldConfig cfg;
    Simulation s(cfg);
    s.runDays(1);
    StoryState st = engagedStory();
    s.setStoryForTesting(st);
    s.spendTimeTogether();
    int yes = 0, no = 0;
    for (int d = 0; d < 60; ++d) {
        const IntimacyAnswer a = s.askForIntimacy();
        yes += a == IntimacyAnswer::Yes;
        no += a == IntimacyAnswer::NotTonight;
        s.runDays(1);
    }
    CHECK(yes > 0);
    CHECK(s.story().abuses == 0);  // asking on different days is not pressure

    // Low trust and safety: she says no, and asking again the same day counts as pressure.
    st.bond.affection = Fixed::fromInt(30);
    st.bond.trust = Fixed::fromInt(20);
    st.bond.safety = Fixed::fromInt(30);
    st.bond.resentment = Fixed::fromInt(40);
    s.setStoryForTesting(st);
    CHECK(s.askForIntimacy() == IntimacyAnswer::NotTonight);
    const Fixed safety = s.story().bond.safety;
    CHECK(s.askForIntimacy() == IntimacyAnswer::NotTonight);
    CHECK(s.story().abuses == 1);
    CHECK(s.story().bond.safety < safety);

    // A character made from a photo never appears in an intimate scene.
    st = engagedStory();
    s.setStoryForTesting(st);
    s.setPhotoCharacters(false, true);
    for (int d = 0; d < 30; ++d) {
        CHECK(s.askForIntimacy() != IntimacyAnswer::Yes);
        s.runDays(1);
    }
    s.setPhotoCharacters(false, false);
    CHECK(s.story().elfFromPhoto);  // the photo mark is never removed
}

TEST(abuse_makes_her_leave_and_the_way_back_is_long) {
    WorldConfig cfg;
    Simulation s(cfg);
    s.runDays(1);
    s.setStoryForTesting(engagedStory());
    s.harm(Harm::Hit);
    s.harm(Harm::Threaten);
    CHECK(!s.story().hasLeft());
    s.harm(Harm::Hit);
    s.harm(Harm::HarmHerPeople);
    CHECK(s.story().hasLeft());
    CHECK(s.askForIntimacy() == IntimacyAnswer::Unavailable);
    int days = 0;
    while (s.story().hasLeft() && days < 5 * 365) {
        s.atone();
        s.runDays(1);
        ++days;
    }
    CHECK(!s.story().hasLeft());
    CHECK(days >= 2 * 365);  // at least two years
    CHECK(s.story().bond.resentment > Fixed::fromInt(20));  // she remembers
}

TEST(neglect_makes_her_sad_never_gone) {
    WorldConfig cfg;
    Simulation s(cfg);
    s.runDays(1);
    StoryState st = engagedStory();
    st.stage = StoryStage::Trust;
    s.setStoryForTesting(st);
    s.runYears(3);
    CHECK(!s.story().hasLeft());
    CHECK(s.story().bond.affection < Fixed::fromInt(85));
    CHECK(s.story().bond.affection >= Fixed::fromInt(24));
}

TEST(chapter_start_before_the_meeting) {
    ChapterStart start;
    start.seed = 11;
    start.chapter = Chapter::TheMeeting;
    ChapterReport report;
    auto a = startAtChapter(start, &report);
    CHECK(a.has_value() && report.reached);
    if (!a) return;
    CHECK(atChapter(*a, Chapter::TheMeeting));
    CHECK(a->story().stage == StoryStage::NotMet);
    CHECK(a->pop().size() > 20);
    CHECK(report.yearsSimulated >= 15);
    // Same seed, same chapter: the same world.
    auto b = startAtChapter(start);
    CHECK(b && b->stateHash() == a->stateHash());
    // It saves and loads like any game.
    auto c = Simulation::load(a->save());
    CHECK(c && c->stateHash() == a->stateHash());
}

TEST(chapter_start_leaves_the_proposal_to_the_player) {
    ChapterStart start;
    start.seed = 3;
    start.chapter = Chapter::TheEngagement;
    ChapterReport report;
    auto s = startAtChapter(start, &report);
    CHECK(s.has_value() && report.reached);
    if (!s) return;
    CHECK(s->canPropose());
    CHECK(s->story().stage == StoryStage::Courtship);  // not engaged: the player asks the question
    CHECK(s->propose(ProposalPlace::Sea, ProposalWords::HerLanguage, ProposalGift::Flowers) == ProposalAnswer::Yes);
    CHECK(s->story().free());
}

TEST(chapter_start_at_the_settlement_then_era2_plays) {
    ChapterStart start;
    start.seed = 3;
    start.chapter = Chapter::TheSettlement;
    ChapterReport report;
    auto s = startAtChapter(start, &report);
    CHECK(s.has_value() && report.reached);
    if (!s) return;
    CHECK(s->transitionPending() >= 0);
    CHECK(s->story().stage == StoryStage::Trust);  // the Meeting and trust are behind
    CHECK(s->story().livedMoment(MomentId::TheMeeting));
    CHECK(s->settle(static_cast<uint16_t>(s->transitionPending())));
    CHECK(s->world().era == 2);
    s->runYears(25);

    int villages = 0;
    for (const auto& b : s->bands()) {
        CHECK(b.store >= Fixed::zero() && b.store <= Fixed::fromInt(2));
        CHECK(b.tension >= Fixed::zero() && b.tension <= Fixed::one());
        if (b.settled && s->bandSize(b.index) > 0) ++villages;
    }
    CHECK(villages >= 1);
    for (const auto& e : s->events()) {
        if (e.kind == EventKind::Raid) CHECK((e.a & 0xFFFF) < s->bands().size() && (e.a & 0xFFFF) != e.band);
        if (e.kind == EventKind::Discovery)
            for (const auto& d : s->discoveries())
                if (d.id == e.a && (d.conditions & CondSettled)) CHECK(s->bands()[e.band].settled);
    }
    // Village and story state survive a save.
    auto loaded = Simulation::load(s->save());
    CHECK(loaded && loaded->stateHash() == s->stateHash());
    if (loaded) {
        loaded->runYears(2);
        s->runYears(2);
        CHECK(loaded->stateHash() == s->stateHash());
    }
}

TEST(era1_saves_without_village_or_story_chunks_still_load) {
    WorldConfig cfg;
    cfg.seed = 8;
    Simulation a(cfg);
    a.runYears(3);
    std::vector<uint8_t> bytes = a.save();
    // Rebuild the file with only the four era 1 chunks (WRLD, LIFE, MEME, EVNT), as an older build wrote it.
    auto rd32 = [&](size_t at) { uint32_t v = 0; for (int k = 0; k < 4; ++k) v |= uint32_t(bytes[at + k]) << (8 * k); return v; };
    auto rd64 = [&](size_t at) { uint64_t v = 0; for (int k = 0; k < 8; ++k) v |= uint64_t(bytes[at + k]) << (8 * k); return v; };
    const size_t header = 32, entry = 36;
    CHECK(rd32(28) == 6);
    std::vector<uint8_t> old(bytes.begin(), bytes.begin() + header);
    old[28] = 4;
    const uint64_t shift = 2 * entry;
    std::vector<uint8_t> payloads;
    for (size_t k = 0; k < 4; ++k) {
        const size_t at = header + k * entry;
        std::vector<uint8_t> e(bytes.begin() + at, bytes.begin() + at + entry);
        uint64_t off = rd64(at + 12) - shift;
        for (int b = 0; b < 8; ++b) e[12 + b] = static_cast<uint8_t>(off >> (8 * b));
        old.insert(old.end(), e.begin(), e.end());
        const uint64_t o = rd64(at + 12), n = rd64(at + 20);
        payloads.insert(payloads.end(), bytes.begin() + static_cast<std::ptrdiff_t>(o), bytes.begin() + static_cast<std::ptrdiff_t>(o + n));
    }
    old.insert(old.end(), payloads.begin(), payloads.end());
    std::string error;
    auto b = Simulation::load(old, &error);
    CHECK(b.has_value());
    if (!b) { std::printf("  load error: %s\n", error.c_str()); return; }
    CHECK(b->world().era == 1 && b->story().stage == StoryStage::NotMet);
    CHECK(b->playerBand() == a.playerBand());
}

TEST(golden_hash_is_platform_independent) {
    // If this fails on one OS but passes on another, determinism is broken there.
    // If it fails everywhere after an intended change to the simulation, update kGolden.
    WorldConfig cfg;
    cfg.seed = 42;
    Simulation s(cfg);
    s.runYears(5);
    const uint64_t kGolden = 0xf3ffa0ddfb39c6a7ull;
    const uint64_t h = s.stateHash();
    if (h != kGolden) std::printf("  state hash: 0x%016llxull\n", static_cast<unsigned long long>(h));
    CHECK(h == kGolden);
    if (std::getenv("RADICI_TRACE")) {  // TEMP diagnostic: per-chunk hashes every 10 days
        Simulation t(cfg);
        for (int d = 0; d <= 5 * 365; d += 10) {
            const auto bytes = t.save(0);
            auto rd = [&](size_t o, int n) { uint64_t v = 0; for (int k = 0; k < n; ++k) v |= uint64_t(bytes[o + k]) << (8 * k); return v; };
            const uint32_t count = static_cast<uint32_t>(rd(28, 4));
            std::printf("T %d pop=%zu ev=%zu", d, t.pop().size(), t.events().size());
            for (uint32_t c = 0; c < count; ++c) {
                const size_t row = 32 + c * 36;
                const uint64_t off = rd(row + 12, 8), sz = rd(row + 20, 8);
                uint64_t ch = 1469598103934665603ull;
                for (uint64_t k = 0; k < sz && off + k < bytes.size(); ++k) { ch ^= bytes[off + k]; ch *= 1099511628211ull; }
                std::printf(" %08llx", static_cast<unsigned long long>(ch & 0xffffffffu));
            }
            std::printf("\n");
            t.runDays(10);
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* only = argc > 1 ? argv[1] : nullptr;
    for (const auto& t : registry()) {
        if (only && std::string(t.name).find(only) == std::string::npos) continue;
        int before = g_failures;
        std::printf("[ RUN  ] %s\n", t.name);
        t.fn();
        std::printf("[ %s ] %s\n", g_failures == before ? " OK " : "FAIL", t.name);
    }
    std::printf("\n%d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

// Tests for the character core. Run with the path to data/character/params.json.

#include "radici/character/body.hpp"
#include "radici/character/hair.hpp"
#include "radici/character/intimacy.hpp"
#include "radici/character/json.hpp"
#include "radici/character/params.hpp"

#include "../src/head.hpp"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <thread>
#include <tuple>
#include <vector>

using namespace radici::character;

namespace {

int g_failures = 0;
int g_checks = 0;

#define EXPECT(cond, ...)                                              \
    do {                                                               \
        ++g_checks;                                                    \
        if (!(cond)) {                                                 \
            ++g_failures;                                              \
            std::printf("FAIL %s:%d: %s ", __FILE__, __LINE__, #cond); \
            std::printf(__VA_ARGS__);                                  \
            std::printf("\n");                                         \
        }                                                              \
    } while (0)

ParallelFor pool() {
    const int threads = std::max(2u, std::thread::hardware_concurrency());
    return [threads](int count, const std::function<void(int)>& body) {
        std::atomic<int> next{0};
        std::vector<std::thread> workers;
        for (int t = 0; t < threads; ++t) {
            workers.emplace_back([&] {
                for (int i = next++; i < count; i = next++) body(i);
            });
        }
        for (std::thread& worker : workers) worker.join();
    };
}

void test_json() {
    json::ParseResult parsed = json::parse("\xEF\xBB\xBF{\"a\": [1, -2.5, 3e2, 0.0001], \"s\": \"x\\\"\\u00e8\\n\", \"t\": true, \"n\": null}");
    EXPECT(parsed.ok, "%s", parsed.error.c_str());
    const json::Value* a = parsed.value.find("a");
    EXPECT(a && a->items().size() == 4, "array size");
    if (a && a->items().size() == 4) {
        EXPECT(a->items()[1].as_number() == -2.5, "%f", a->items()[1].as_number());
        EXPECT(a->items()[2].as_number() == 300.0, "%f", a->items()[2].as_number());
        EXPECT(std::fabs(a->items()[3].as_number() - 0.0001) < 1e-12, "%g", a->items()[3].as_number());
    }
    const json::Value* s = parsed.value.find("s");
    EXPECT(s && s->as_string() == "x\"\xC3\xA8\n", "escapes");
    EXPECT(parsed.value.find("t") && parsed.value.find("t")->as_bool(), "true");

    json::ParseResult broken = json::parse("{\n  \"a\": 1,\n  \"b\": }");
    EXPECT(!broken.ok && broken.error.rfind("line 3", 0) == 0, "error was '%s'", broken.error.c_str());
    EXPECT(!json::parse("[1, 2,]").ok, "trailing comma accepted");
    EXPECT(!json::parse("{} x").ok, "text after the document accepted");

    EXPECT(json::format_number(178) == "178", "%s", json::format_number(178).c_str());
    EXPECT(json::format_number(-0.25) == "-0.25", "%s", json::format_number(-0.25).c_str());
    EXPECT(json::format_number(0.33333) == "0.3333", "%s", json::format_number(0.33333).c_str());
    EXPECT(json::format_number(-0.00001) == "0", "%s", json::format_number(-0.00001).c_str());
}

void test_table(const ParamTable& table) {
    EXPECT(table.sliders.size() >= 50, "only %zu sliders", table.sliders.size());
    const CharacterDef* immortal = table.character("immortal");
    const CharacterDef* elf = table.character("elf");
    EXPECT(immortal && !immortal->elf, "immortal");
    EXPECT(elf && elf->elf, "elf");
    if (!immortal || !elf) return;
    const int beard = table.slider_index("beard");
    const int ears = table.slider_index("ear_length");
    EXPECT(beard >= 0 && !elf->enabled[size_t(beard)] && immortal->enabled[size_t(beard)], "beard is for the Immortal only");
    EXPECT(ears >= 0 && elf->enabled[size_t(ears)] && !immortal->enabled[size_t(ears)], "long ears are for the elf only");
    // The Ctrl+S sliders.
    const int bust = table.slider_index("bust");
    const int penis = table.slider_index("penis_size");
    EXPECT(bust >= 0 && table.sliders[size_t(bust)].hidden && elf->enabled[size_t(bust)], "breast size is a hidden slider");
    EXPECT(penis >= 0 && table.sliders[size_t(penis)].hidden && table.sliders[size_t(penis)].nude_only, "penis size is hidden and nude only");
    EXPECT(penis >= 0 && immortal->enabled[size_t(penis)] && !elf->enabled[size_t(penis)], "penis size is for the Immortal only");
    // The elf is a woman and always an adult (design doc 9.1).
    const int base = table.slider_index("body_base");
    const int height = table.slider_index("height");
    EXPECT(elf->ranges[size_t(base)].min >= 0.7f, "elf body base can go to %f", elf->ranges[size_t(base)].min);
    EXPECT(elf->ranges[size_t(height)].min >= 160.0f, "elf can be %f cm", elf->ranges[size_t(height)].min);
    for (const CharacterDef& who : table.characters) {
        EXPECT(who.ranges[size_t(height)].min >= 150.0f, "%s can be %f cm", who.id.c_str(), who.ranges[size_t(height)].min);
    }

    // Broken tables are refused with a reason.
    EXPECT(!load_params("{\"schema\": 2}").ok, "schema 2 accepted");
    const LoadResult dup = load_params(R"({"schema":1,"groups":[{"id":"g"}],"sliders":[{"id":"a","group":"g","min":0,"max":1},{"id":"a","group":"g","min":0,"max":1}],"characters":[{"id":"c"}]})");
    EXPECT(!dup.ok && dup.error.find("twice") != std::string::npos, "%s", dup.error.c_str());
}

void test_presets(const ParamTable& table) {
    const CharacterDef& elf = *table.character("elf");
    Preset preset = default_preset(table, elf);
    EXPECT(preset.name == "Saelith", "name %s", preset.name.c_str());
    preset.values[size_t(table.slider_index("nose_size"))] = 0.375f;
    const std::string saved = write_preset(table, preset);
    PresetResult read = read_preset(table, saved);
    EXPECT(read.ok && read.warnings.empty(), "%s", read.error.c_str());
    EXPECT(read.preset.values == preset.values, "values changed through a save");
    EXPECT(!read.preset.from_photo(), "photo mark appeared");

    // Out-of-range values are pulled inside the adult limits; unknown sliders are reported.
    std::string edited = saved;
    const size_t at = edited.find("\"height\": ");
    edited.replace(at, edited.find(',', at) - at, "\"height\": 120");
    edited.insert(edited.find("\"values\": {") + 11, "\n    \"tail_length\": 2,");
    read = read_preset(table, edited);
    EXPECT(read.ok, "%s", read.error.c_str());
    EXPECT(read.preset.values[size_t(table.slider_index("height"))] == elf.ranges[size_t(table.slider_index("height"))].min,
           "height not clamped");
    EXPECT(read.warnings.size() == 2, "%zu warnings", read.warnings.size());

    // The photo mark survives editing, randomizing and saving (design doc 9.7).
    Preset photo = default_preset(table, elf);
    photo.mark_from_photo();
    randomize(table, elf, 7, photo);
    photo.values[0] = 0.9f;
    clamp_to_ranges(table, elf, photo);
    EXPECT(photo.from_photo(), "randomize cleared the photo mark");
    read = read_preset(table, write_preset(table, photo));
    EXPECT(read.ok && read.preset.from_photo(), "the photo mark was lost in a save");

    EXPECT(!read_preset(table, "{\"kind\": \"something.else\", \"schema\": 1}").ok, "foreign file accepted");
    EXPECT(!read_preset(table, "{\"kind\": \"radici.character\", \"schema\": 1, \"character\": \"dragon\"}").ok, "unknown character accepted");
}

void test_adult_limits(const ParamTable& table) {
    // Every corner and many random points of each character's ranges stay adult.
    for (const CharacterDef& who : table.characters) {
        for (int corner = 0; corner < 2; ++corner) {
            Preset preset = default_preset(table, who);
            for (size_t s = 0; s < table.sliders.size(); ++s) preset.values[s] = corner ? who.ranges[s].max : who.ranges[s].min;
            const ProportionCheck check = check_proportions(body_layout(table, preset));
            EXPECT(check.adult, "%s corner %d: %s", who.id.c_str(), corner, check.reason.c_str());
        }
        // The two sliders that most change how old a body looks, at their worst together.
        Preset small = default_preset(table, who);
        small.values[size_t(table.slider_index("height"))] = who.ranges[size_t(table.slider_index("height"))].min;
        small.values[size_t(table.slider_index("head_size"))] = who.ranges[size_t(table.slider_index("head_size"))].max;
        small.values[size_t(table.slider_index("leg_length"))] = who.ranges[size_t(table.slider_index("leg_length"))].min;
        const ProportionCheck worst = check_proportions(body_layout(table, small));
        EXPECT(worst.adult, "%s smallest body: %s", who.id.c_str(), worst.reason.c_str());
        EXPECT(worst.head_ratio < 1.0f / 7.0f, "%s head ratio 1/%.2f", who.id.c_str(), 1.0f / worst.head_ratio);
        for (uint64_t seed = 1; seed <= 300; ++seed) {
            Preset preset = default_preset(table, who);
            randomize(table, who, seed, preset);
            const ProportionCheck check = check_proportions(body_layout(table, preset));
            EXPECT(check.adult, "%s seed %llu: %s", who.id.c_str(), static_cast<unsigned long long>(seed), check.reason.c_str());
        }
    }
}

void test_joints(const ParamTable& table) {
    // Whoever moves the body trusts that the joints are in order and inside it.
    for (const CharacterDef& who : table.characters) {
        for (uint64_t seed = 1; seed <= 200; ++seed) {
            Preset preset = default_preset(table, who);
            randomize(table, who, seed, preset);
            const Layout layout = body_layout(table, preset);
            const Joints& j = layout.joints;
            EXPECT(0.0f < j.ankle.z && j.ankle.z < j.knee.z && j.knee.z < j.hip.z && j.hip.z < j.spine.z && j.pelvis.z < j.spine.z &&
                       j.spine.z < j.chest.z && j.chest.z < j.shoulder.z && j.shoulder.z < j.neck.z && j.neck.z < j.head.z && j.head.z < layout.height,
                   "%s seed %llu: joints out of order", who.id.c_str(), static_cast<unsigned long long>(seed));
            EXPECT(j.fingertips.z < j.wrist.z && j.wrist.z < j.elbow.z && j.elbow.z < j.shoulder.z && j.fingertips.z > j.knee.z,
                   "%s seed %llu: arm out of proportion", who.id.c_str(), static_cast<unsigned long long>(seed));
            EXPECT(j.shoulder.y > 0.0f && j.hip.y > 0.0f && j.toes.x > j.ankle.x, "%s seed %llu: not the left side", who.id.c_str(),
                   static_cast<unsigned long long>(seed));
        }
    }
}

struct MeshSummary {
    int triangles = 0;
    double volume = 0.0;
    int open_edges = 0;       // an edge with no partner: a crack in the surface
    int pinched_edges = 0;    // an edge shared by more than two triangles, where two surfaces touch
    int bad_numbers = 0;
    int bad_indices = 0;
    double checksum = 0.0;
    float open_lo = 1e9f;     // the heights between which the open edges lie
    float open_hi = -1e9f;
};

// Welds the body sections by exact position, then checks that every edge has as many partners
// running the other way (closed, consistently oriented) and that the volume is positive (outwards).
// Surface nets may pinch where two surfaces touch inside one cell (fingers, hair over the ears);
// that is harmless for drawing, so it is counted but not an error.
// The volume of a closed mesh is the same from wherever it is measured; that of an open one only makes
// sense from the height of its opening.
MeshSummary summarize(const BodyMesh& mesh, float volume_from = 0.0f) {
    MeshSummary summary;
    std::map<std::tuple<float, float, float>, uint32_t> weld;
    std::map<std::pair<uint32_t, uint32_t>, int> edges;
    std::vector<float> heights;  // of each welded point
    for (const MeshSection& section : mesh.sections) {
        const bool eye = section.surface == Surface::Sclera || section.surface == Surface::Iris || section.surface == Surface::Pupil;
        std::vector<uint32_t> ids(section.positions.size());
        for (size_t v = 0; v < section.positions.size(); ++v) {
            const Vec3 p = section.positions[v];
            const Vec3 n = section.normals[v];
            if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z) || !std::isfinite(n.x)) ++summary.bad_numbers;
            summary.checksum += double(p.x) * 1.3 + double(p.y) * 1.7 + double(p.z) * 1.9;
            if (eye) continue;
            const auto [place, added] = weld.emplace(std::make_tuple(p.x, p.y, p.z), uint32_t(weld.size()));
            if (added) heights.push_back(p.z);
            ids[v] = place->second;
        }
        for (size_t i = 0; i + 2 < section.indices.size(); i += 3) {
            const uint32_t a = section.indices[i];
            const uint32_t b = section.indices[i + 1];
            const uint32_t c = section.indices[i + 2];
            if (a >= section.positions.size() || b >= section.positions.size() || c >= section.positions.size()) {
                ++summary.bad_indices;
                continue;
            }
            ++summary.triangles;
            if (eye) continue;
            const Vec3 pa = section.positions[a] - Vec3{0.0f, 0.0f, volume_from};
            const Vec3 pb = section.positions[b] - Vec3{0.0f, 0.0f, volume_from};
            const Vec3 pc = section.positions[c] - Vec3{0.0f, 0.0f, volume_from};
            summary.volume += double(dot(pa, cross(pb, pc))) / 6.0;
            const uint32_t wa = ids[a], wb = ids[b], wc = ids[c];
            for (const auto& e : {std::make_pair(wa, wb), std::make_pair(wb, wc), std::make_pair(wc, wa)}) ++edges[e];
        }
    }
    for (const auto& [edge, count] : edges) {
        const auto back = edges.find({edge.second, edge.first});
        const int partners = back == edges.end() ? 0 : back->second;
        if (partners != count) {
            ++summary.open_edges;
            for (const uint32_t end : {edge.first, edge.second}) {
                summary.open_lo = std::min(summary.open_lo, heights[end]);
                summary.open_hi = std::max(summary.open_hi, heights[end]);
            }
        } else if (count > 1) {
            ++summary.pinched_edges;
        }
    }
    return summary;
}

// The sliders as they come, all at their lowest (0) or all at their highest (1).
Preset at_end(const ParamTable& table, const CharacterDef& who, int end) {
    Preset preset = default_preset(table, who);
    for (size_t s = 0; end >= 0 && s < table.sliders.size(); ++s) preset.values[s] = end ? who.ranges[s].max : who.ranges[s].min;
    return preset;
}

void test_mesh(const ParamTable& table) {
    for (const CharacterDef& who : table.characters) {
        const Preset preset = default_preset(table, who);
        BuildOptions options;
        options.cell = 1.0f;
        const BodyMesh serial = build_body(table, preset, options);
        options.parallel_for = pool();
        const BodyMesh parallel = build_body(table, preset, options);
        const MeshSummary a = summarize(serial);
        const MeshSummary b = summarize(parallel);
        EXPECT(serial.stats.missing_neighbors == 0, "%s: %d holes", who.id.c_str(), serial.stats.missing_neighbors);
        EXPECT(a.bad_numbers == 0 && a.bad_indices == 0, "%s: %d bad numbers, %d bad indices", who.id.c_str(), a.bad_numbers, a.bad_indices);
        EXPECT(a.open_edges == 0, "%s: %d open or flipped edges", who.id.c_str(), a.open_edges);
        EXPECT(a.pinched_edges < a.triangles / 500, "%s: %d pinched edges", who.id.c_str(), a.pinched_edges);
        // A plausible body volume (litres) also proves the triangles face outwards.
        const double litres = a.volume / 1000.0;
        EXPECT(litres > 40.0 && litres < 140.0, "%s: volume %.1f litres", who.id.c_str(), litres);
        EXPECT(a.triangles == b.triangles && a.checksum == b.checksum, "%s: threads changed the mesh", who.id.c_str());
        bool has_eyes = false, has_cloth = false, has_hair = false;
        for (const MeshSection& section : serial.sections) {
            has_eyes = has_eyes || section.surface == Surface::Iris;
            has_cloth = has_cloth || section.surface == Surface::Cloth;
            has_hair = has_hair || section.surface == Surface::Hair;
        }
        EXPECT(has_eyes && has_cloth && has_hair, "%s: eyes %d cloth %d hair %d", who.id.c_str(), has_eyes, has_cloth, has_hair);
    }
}

// The body for a host that dresses it: two grids, every point painted, and no open edge but the seam
// at the bottom of the neck.
void test_painted_body(const ParamTable& table) {
    for (const CharacterDef& who : table.characters) {
        for (int end = -1; end < 2; ++end) {
            const Preset preset = at_end(table, who, end);
            BuildOptions options;
            options.cell = 1.0f;
            options.parallel_for = pool();
            const MeshSummary plain = summarize(build_body(table, preset, options));
            options.head_cell = 0.4f;
            const BodyMesh mesh = build_body(table, preset, options);
            const float neck = mesh.layout.joints.neck.z;
            const MeshSummary painted = summarize(mesh, neck);
            EXPECT(painted.bad_numbers == 0 && painted.bad_indices == 0, "%s %d: %d bad numbers, %d bad indices", who.id.c_str(), end,
                   painted.bad_numbers, painted.bad_indices);
            EXPECT(painted.open_edges > 0 && painted.open_lo > neck - 4.0f && painted.open_hi < neck + 3.0f,
                   "%s %d: %d open edges from %.1f to %.1f cm, the neck is at %.1f", who.id.c_str(), end, painted.open_edges, double(painted.open_lo),
                   double(painted.open_hi), double(neck));
            // Without the solid hair and beard it is a little smaller than the plain body, never much.
            EXPECT(painted.volume > 0.95 * plain.volume && painted.volume < 1.02 * plain.volume, "%s %d: %.1f litres painted, %.1f plain",
                   who.id.c_str(), end, painted.volume / 1000.0, plain.volume / 1000.0);
            int bad_colors = 0;
            for (const MeshSection& section : mesh.sections) {
                EXPECT(section.surface != Surface::Hair, "%s %d: solid hair on a painted body", who.id.c_str(), end);
                EXPECT(section.colors.size() == section.positions.size(), "%s %d: %zu colors for %zu points", who.id.c_str(), end,
                       section.colors.size(), section.positions.size());
                for (const LinearColor& c : section.colors) {
                    for (const float part : {c.r, c.g, c.b}) bad_colors += std::isfinite(part) && part >= 0.0f && part <= 1.5f ? 0 : 1;
                }
            }
            EXPECT(bad_colors == 0, "%s %d: %d bad colors", who.id.c_str(), end, bad_colors);
        }
    }
}

// Long ears are the thinnest thing on a head: the grid must not cut their tips.
void test_ears(const ParamTable& table) {
    for (const CharacterDef& who : table.characters) {
        if (!who.elf) continue;
        for (int end = -1; end < 2; ++end) {
            const Preset preset = at_end(table, who, end);
            float top[2] = {0.0f, 0.0f};
            for (int pass = 0; pass < 2; ++pass) {
                BuildOptions options;
                options.cell = 1.0f;
                options.head_cell = pass ? 0.10f : 0.22f;
                options.parallel_for = pool();
                const BodyMesh mesh = build_body(table, preset, options);
                const Vec3 tip_way = normalized(Vec3{-0.35f, 0.25f, 0.90f});
                float best = -1e9f;
                for (const MeshSection& section : mesh.sections) {
                    if (section.surface != Surface::Skin) continue;
                    for (const Vec3& p : section.positions) {
                        if (p.y > 0.30f * mesh.layout.head_height && p.z > mesh.layout.joints.neck.z) best = std::max(best, dot(p, tip_way));
                    }
                }
                top[pass] = best;
            }
            EXPECT(std::fabs(top[0] - top[1]) < 0.12f, "%s %d: the tip of an ear is at %.2f cm, and at %.2f cm in a finer grid", who.id.c_str(), end,
                   double(top[0]), double(top[1]));
        }
    }
}

float strand_length(const Hair& hair, const Strand& strand) {
    float sum = 0.0f;
    for (int k = 1; k < strand.count; ++k) sum += length(hair.points[size_t(strand.first + k)].at - hair.points[size_t(strand.first + k - 1)].at);
    return sum;
}

int count_kind(const Hair& hair, StrandKind kind) {
    int count = 0;
    for (const Strand& strand : hair.strands) count += strand.kind == kind ? 1 : 0;
    return count;
}

void test_hair(const ParamTable& table) {
    for (const CharacterDef& who : table.characters) {
        for (int end = -1; end < 2; ++end) {
            const Preset preset = at_end(table, who, end);
            HairOptions options;
            const Hair serial = grow_hair(table, preset, options);
            options.parallel_for = pool();
            const Hair hair = grow_hair(table, preset, options);
            bool same = serial.strands.size() == hair.strands.size() && serial.points.size() == hair.points.size();
            for (size_t p = 0; same && p < hair.points.size(); ++p) same = length(serial.points[p].at - hair.points[p].at) == 0.0f;
            EXPECT(same, "%s %d: threads changed the hair", who.id.c_str(), end);

            // Strands are whole, outside of the body, and leave the eyes and the mouth free.
            const HairGround ground(table, preset);
            const Head& head = ground.head();
            int broken = 0, inside = 0, over_face = 0;
            for (const Strand& strand : hair.strands) {
                if (strand.count < 2 || strand.first < 0 || size_t(strand.first + strand.count) > hair.points.size() || !(strand.width > 0.0f)) {
                    ++broken;
                    continue;
                }
                if (strand.kind != StrandKind::Scalp && strand.kind != StrandKind::Beard) continue;
                for (int k = 0; k < strand.count; ++k) {
                    const StrandPoint& point = hair.points[size_t(strand.first + k)];
                    if (!std::isfinite(point.at.x + point.at.y + point.at.z + point.out.x + point.out.y + point.out.z)) ++broken;
                    if (ground.distance(point.at) < -0.25f) ++inside;
                    const Vec3 q = head.to_local(point.at);
                    const bool eye = q.x > 5.0f && std::fabs(std::fabs(q.y) - head.eye_y) < 1.3f && std::fabs(q.z - 0.3f) < 0.8f;
                    over_face += eye || head.mouth(q) > 0.5f ? 1 : 0;
                }
            }
            EXPECT(broken == 0, "%s %d: %d broken strands", who.id.c_str(), end, broken);
            EXPECT(inside == 0, "%s %d: %d points inside the body", who.id.c_str(), end, inside);
            EXPECT(over_face == 0, "%s %d: %d points over the eyes or the mouth", who.id.c_str(), end, over_face);
            EXPECT(count_kind(hair, StrandKind::Scalp) > 500 && count_kind(hair, StrandKind::Brow) > 100 && count_kind(hair, StrandKind::Lash) > 60,
                   "%s %d: %d on the head, %d brows, %d lashes", who.id.c_str(), end, count_kind(hair, StrandKind::Scalp),
                   count_kind(hair, StrandKind::Brow), count_kind(hair, StrandKind::Lash));
            EXPECT((count_kind(hair, StrandKind::Beard) > 300) == (!who.elf && end != 0), "%s %d: %d strands of beard", who.id.c_str(), end,
                   count_kind(hair, StrandKind::Beard));

            // Coarse hair keeps its strands where they are, only fewer.
            options.sparse = 3;
            const Hair sparse = grow_hair(table, preset, options);
            const double part = double(count_kind(sparse, StrandKind::Scalp)) / double(count_kind(hair, StrandKind::Scalp));
            EXPECT(part > 0.2 && part < 0.5, "%s %d: every third strand gives %.2f of them", who.id.c_str(), end, part);
            int moved = 0;
            size_t next = 0;
            for (const Strand& strand : sparse.strands) {
                const Vec3 root = sparse.points[size_t(strand.first)].at;
                while (next < hair.strands.size() && length(hair.points[size_t(hair.strands[next].first)].at - root) > 0.0f) ++next;
                moved += next == hair.strands.size() ? 1 : 0;
            }
            EXPECT(moved == 0, "%s %d: %d strands moved", who.id.c_str(), end, moved);
        }

        // The slider makes the hair longer, and long hair stays out of the clothes.
        float before = 0.0f;
        for (const float slider : {0.0f, 0.25f, 0.5f, 0.75f, 1.0f}) {
            Preset preset = default_preset(table, who);
            preset.values[size_t(table.slider_index("hair_length"))] = slider;
            HairOptions options;
            options.parallel_for = pool();
            const float shoulders = body_layout(table, preset).joints.shoulder.z + 4.0f;
            options.clear_of_clothes = [shoulders](Vec3 p) {
                const float from_middle = std::sqrt(p.x * p.x + p.y * p.y);
                if (p.z > shoulders || from_middle > 24.0f || from_middle < 0.01f) return p;
                return Vec3{p.x * 24.0f / from_middle, p.y * 24.0f / from_middle, p.z};
            };
            const Hair hair = grow_hair(table, preset, options);
            float longest = 0.0f;
            int in_clothes = 0;
            for (const Strand& strand : hair.strands) {
                if (strand.kind != StrandKind::Scalp) continue;
                longest = std::max(longest, strand_length(hair, strand));
                for (int k = 0; k < strand.count; ++k) {
                    const Vec3 p = hair.points[size_t(strand.first + k)].at;
                    in_clothes += p.z < shoulders && p.x * p.x + p.y * p.y < 23.9f * 23.9f ? 1 : 0;
                }
            }
            EXPECT(longest > before * 1.2f && longest < 90.0f, "%s: %.1f cm at %.2f, %.1f before", who.id.c_str(), double(longest), double(slider),
                   double(before));
            EXPECT(in_clothes == 0, "%s: %d points of hair in the clothes at %.2f", who.id.c_str(), in_clothes, double(slider));
            before = longest;
        }
    }
}

// Every slider a character can use must change the body or its colors, at one end of the body
// base or the other (the bust does nothing on a fully masculine body, for example).
void test_every_slider_matters(const ParamTable& table) {
    const size_t base = size_t(table.slider_index("body_base"));
    for (const CharacterDef& who : table.characters) {
        for (size_t s = 0; s < table.sliders.size(); ++s) {
            // nude_only sliders shape the body of Explicit scenes, which the underwear body doesn't show.
            if (!who.enabled[s] || table.sliders[s].nude_only) continue;
            bool matters = false;
            for (const float body_base : {who.ranges[base].min, who.ranges[base].max}) {
                Preset lo = default_preset(table, who);
                lo.values[base] = body_base;
                Preset hi = lo;
                lo.values[s] = who.ranges[s].min;
                hi.values[s] = who.ranges[s].max;
                BuildOptions options;
                options.cell = 1.0f;
                options.parallel_for = pool();
                const BodyMesh a = build_body(table, lo, options);
                const BodyMesh b = build_body(table, hi, options);
                const MeshSummary sa = summarize(a);
                const MeshSummary sb = summarize(b);
                for (const MeshSection& x : a.sections) {
                    for (const MeshSection& y : b.sections) {
                        if (x.surface == y.surface && (x.color.r != y.color.r || x.color.g != y.color.g || x.color.b != y.color.b)) matters = true;
                    }
                }
                matters = matters || sa.triangles != sb.triangles || std::fabs(sa.checksum - sb.checksum) > 1.0;
                EXPECT(sa.open_edges == 0 && sb.open_edges == 0, "%s: cracks at the ends of '%s' (%d, %d)", who.id.c_str(),
                       table.sliders[s].id.c_str(), sa.open_edges, sb.open_edges);
            }
            EXPECT(matters, "%s: slider '%s' changes nothing", who.id.c_str(), table.sliders[s].id.c_str());
        }
    }
}

void test_intimacy(const ParamTable& table) {
    const CharacterDef* immortal_def = table.character("immortal");
    const CharacterDef* elf_def = table.character("elf");
    if (!immortal_def || !elf_def) return;
    const Preset immortal = default_preset(table, *immortal_def);
    const Preset elf = default_preset(table, *elf_def);

    ContentSettings settings;
    EXPECT(!can_show_hidden_sliders(settings), "Ctrl+S before the 18+ confirmation");
    settings.level = ContentLevel::Explicit;
    EXPECT(allowed_level(settings) == ContentLevel::FadeToBlack, "Explicit without the 18+ confirmation");
    EXPECT(check_intimacy_shortcut(table, settings, true, immortal, elf).block == ShortcutBlock::NotAdultConfirmed, "no 18+");
    settings.adult_confirmed = true;
    EXPECT(can_show_hidden_sliders(settings), "Ctrl+S after the 18+ confirmation");

    EXPECT(check_intimacy_shortcut(table, settings, false, immortal, elf).block == ShortcutBlock::CreationNotFinished, "before the story");
    const ShortcutResult open = check_intimacy_shortcut(table, settings, true, immortal, elf);
    EXPECT(open.allowed, "Ctrl+D refused: %s", open.reason.c_str());
    EXPECT(!check_intimacy_shortcut(table, settings, true, elf, immortal).allowed, "characters swapped");

    settings.level = ContentLevel::FadeToBlack;
    EXPECT(check_intimacy_shortcut(table, settings, true, immortal, elf).block == ShortcutBlock::LevelFadeToBlack, "fade");
    settings.level = ContentLevel::Off;
    EXPECT(check_intimacy_shortcut(table, settings, true, immortal, elf).block == ShortcutBlock::LevelOff, "off");
    settings.level = ContentLevel::Explicit;

    // A photo mark blocks it, on either side and whatever the settings.
    Preset photo_elf = elf;
    photo_elf.mark_from_photo();
    EXPECT(check_intimacy_shortcut(table, settings, true, immortal, photo_elf).block == ShortcutBlock::FromPhoto, "photo elf");
    Preset photo_immortal = immortal;
    photo_immortal.mark_from_photo();
    EXPECT(check_intimacy_shortcut(table, settings, true, photo_immortal, elf).block == ShortcutBlock::FromPhoto, "photo immortal");

    // Every random pair of bodies inside the ranges may open it (they are all adult).
    for (uint64_t seed = 0; seed < 50; ++seed) {
        Preset a = immortal;
        Preset b = elf;
        randomize(table, *immortal_def, seed, a);
        randomize(table, *elf_def, seed + 1000, b);
        EXPECT(check_intimacy_shortcut(table, settings, true, a, b).allowed, "seed %llu refused", static_cast<unsigned long long>(seed));
    }

    // Consent: nothing plays until she says yes; a no ends it; either can stop; skip always works.
    EXPECT(her_answer({0.9f, 0.9f}) == HerAnswer::Yes, "yes");
    EXPECT(her_answer({0.9f, 0.2f}) == HerAnswer::NotNow, "no desire");
    EXPECT(her_answer({0.2f, 0.9f}) == HerAnswer::NotNow, "not at ease");
    int declines = 0;
    for (uint64_t seed = 0; seed < 2000; ++seed) declines += her_answer(shortcut_mood(seed)) == HerAnswer::NotNow ? 1 : 0;
    EXPECT(declines > 250 && declines < 550, "she declined %d times in 2000", declines);

    IntimateScene declined(ContentLevel::Explicit);
    declined.finish();
    EXPECT(declined.phase() == IntimateScene::Phase::Asking, "played before she answered");
    declined.answer(HerAnswer::NotNow);
    EXPECT(declined.ending() == IntimateScene::Ending::SheDeclined, "a no must end it");
    declined.answer(HerAnswer::Yes);
    EXPECT(declined.phase() == IntimateScene::Phase::Ended, "a no is final for the moment");

    IntimateScene stopped(ContentLevel::Explicit);
    stopped.answer(HerAnswer::Yes);
    EXPECT(stopped.phase() == IntimateScene::Phase::Playing, "yes plays");
    stopped.she_stops();
    EXPECT(stopped.ending() == IntimateScene::Ending::SheStopped, "she can stop");

    IntimateScene skipped(ContentLevel::Explicit);
    skipped.skip();
    EXPECT(skipped.ending() == IntimateScene::Ending::Skipped, "skip while asking");

    // Hidden sliders still keep their values inside the ranges on load.
    Preset big = immortal;
    big.values[size_t(table.slider_index("penis_size"))] = 9.0f;
    const PresetResult reread = read_preset(table, write_preset(table, big));
    EXPECT(reread.ok && value_of(table, reread.preset, "penis_size") <= 1.0f, "penis size not clamped");
}

// Skipping blocks far from the surface must not lose any triangle.
void test_block_skipping(const ParamTable& table) {
    for (const CharacterDef& who : table.characters) {
        for (const uint64_t seed : {11ull, 12ull}) {
            Preset preset = default_preset(table, who);
            randomize(table, who, seed, preset);
            BuildOptions options;
            options.cell = 1.0f;
            options.parallel_for = pool();
            const MeshSummary skipped = summarize(build_body(table, preset, options));
            options.skip_far_blocks = false;
            const MeshSummary full = summarize(build_body(table, preset, options));
            EXPECT(skipped.triangles == full.triangles && skipped.checksum == full.checksum,
                   "%s seed %llu: %d triangles with skipping, %d without", who.id.c_str(), static_cast<unsigned long long>(seed),
                   skipped.triangles, full.triangles);
        }
    }
}

}  // namespace

int main(int argc, char** argv) {
    const char* path = argc > 1 ? argv[1] : "data/character/params.json";
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::printf("cannot read %s\n", path);
        return 1;
    }
    std::stringstream buffer;
    buffer << in.rdbuf();
    const LoadResult loaded = load_params(buffer.str());
    if (!loaded.ok) {
        std::printf("FAIL loading %s: %s\n", path, loaded.error.c_str());
        return 1;
    }
    test_json();
    test_table(loaded.table);
    test_presets(loaded.table);
    test_adult_limits(loaded.table);
    test_joints(loaded.table);
    test_mesh(loaded.table);
    test_painted_body(loaded.table);
    test_ears(loaded.table);
    test_hair(loaded.table);
    test_every_slider_matters(loaded.table);
    test_block_skipping(loaded.table);
    test_intimacy(loaded.table);
    std::printf("%d checks, %d failures\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}

// Builds the placeholder body for a character and writes it as a small binary mesh file, for the
// preview renderer and for timing. Usage:
//   radici_char_mesh --params data/character/params.json --character elf [--preset file.json]
//                    [--random SEED] [--cell 0.5] [--threads N] [--out mesh.bin] [--repeat N]

#include "radici/character/body.hpp"
#include "radici/character/params.hpp"

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

using namespace radici::character;

namespace {

bool read_file(const std::string& path, std::string& out) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    std::stringstream buffer;
    buffer << in.rdbuf();
    out = buffer.str();
    return true;
}

ParallelFor thread_pool(int threads) {
    if (threads <= 1) return {};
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

// Format: "RDCM" u32 version=1, u32 sections; per section: u32 surface, f32 r g b, u32 vertices,
// u32 indices, then positions (f32 x3), normals (f32 x3), indices (u32).
bool write_mesh(const std::string& path, const BodyMesh& mesh) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    const auto u32 = [&](uint32_t v) { out.write(reinterpret_cast<const char*>(&v), 4); };
    const auto f32 = [&](float v) { out.write(reinterpret_cast<const char*>(&v), 4); };
    out.write("RDCM", 4);
    u32(1);
    u32(uint32_t(mesh.sections.size()));
    for (const MeshSection& section : mesh.sections) {
        u32(uint32_t(section.surface));
        f32(section.color.r);
        f32(section.color.g);
        f32(section.color.b);
        u32(uint32_t(section.positions.size()));
        u32(uint32_t(section.indices.size()));
        for (const Vec3& p : section.positions) {
            f32(p.x);
            f32(p.y);
            f32(p.z);
        }
        for (const Vec3& n : section.normals) {
            f32(n.x);
            f32(n.y);
            f32(n.z);
        }
        for (const uint32_t v : section.indices) u32(v);
    }
    return bool(out);
}

}  // namespace

int main(int argc, char** argv) {
    std::string params_path = "data/character/params.json";
    std::string character = "immortal";
    std::string preset_path;
    std::string out_path;
    uint64_t random_seed = 0;
    bool random = false;
    float cell = 0.5f;
    int threads = int(std::thread::hardware_concurrency());
    int repeat = 1;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        const auto next = [&]() -> std::string { return i + 1 < argc ? argv[++i] : std::string(); };
        if (arg == "--params") params_path = next();
        else if (arg == "--character") character = next();
        else if (arg == "--preset") preset_path = next();
        else if (arg == "--out") out_path = next();
        else if (arg == "--cell") cell = std::strtof(next().c_str(), nullptr);
        else if (arg == "--threads") threads = std::atoi(next().c_str());
        else if (arg == "--repeat") repeat = std::max(1, std::atoi(next().c_str()));
        else if (arg == "--random") {
            random = true;
            random_seed = std::strtoull(next().c_str(), nullptr, 10);
        } else {
            std::fprintf(stderr, "unknown option %s\n", arg.c_str());
            return 2;
        }
    }

    std::string text;
    if (!read_file(params_path, text)) {
        std::fprintf(stderr, "cannot read %s\n", params_path.c_str());
        return 1;
    }
    const LoadResult loaded = load_params(text);
    if (!loaded.ok) {
        std::fprintf(stderr, "%s\n", loaded.error.c_str());
        return 1;
    }
    const ParamTable& table = loaded.table;
    Preset preset;
    if (!preset_path.empty()) {
        std::string preset_text;
        if (!read_file(preset_path, preset_text)) {
            std::fprintf(stderr, "cannot read %s\n", preset_path.c_str());
            return 1;
        }
        PresetResult parsed = read_preset(table, preset_text);
        if (!parsed.ok) {
            std::fprintf(stderr, "%s\n", parsed.error.c_str());
            return 1;
        }
        for (const std::string& warning : parsed.warnings) std::fprintf(stderr, "warning: %s\n", warning.c_str());
        preset = parsed.preset;
    } else {
        const CharacterDef* who = table.character(character);
        if (!who) {
            std::fprintf(stderr, "unknown character %s\n", character.c_str());
            return 1;
        }
        preset = default_preset(table, *who);
        if (random) randomize(table, *who, random_seed, preset);
    }

    BuildOptions options;
    options.cell = cell;
    options.parallel_for = thread_pool(threads);
    BodyMesh mesh;
    double best_ms = 1e9;
    for (int r = 0; r < repeat; ++r) {
        const auto start = std::chrono::steady_clock::now();
        mesh = build_body(table, preset, options);
        const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        if (ms < best_ms) best_ms = ms;
    }
    const ProportionCheck proportions = check_proportions(mesh.layout);
    std::printf("%s: %d shapes, %d/%d blocks, %d vertices, %d triangles, %d missing, %.1f ms (cell %.2f cm, %d threads)\n",
                preset.character.c_str(), mesh.stats.shapes, mesh.stats.blocks_active, mesh.stats.blocks_total,
                mesh.stats.vertices, mesh.stats.triangles, mesh.stats.missing_neighbors, best_ms, cell, threads);
    std::printf("height %.1f cm, head ratio 1/%.2f, leg ratio %.3f, adult %s\n", mesh.layout.height, 1.0 / proportions.head_ratio,
                proportions.leg_ratio, proportions.adult ? "yes" : ("NO: " + proportions.reason).c_str());
    for (const MeshSection& section : mesh.sections) {
        std::printf("  %-7s %7zu vertices %7zu triangles\n", surface_name(section.surface), section.positions.size(),
                    section.indices.size() / 3);
    }
    if (!out_path.empty() && !write_mesh(out_path, mesh)) {
        std::fprintf(stderr, "cannot write %s\n", out_path.c_str());
        return 1;
    }
    return 0;
}

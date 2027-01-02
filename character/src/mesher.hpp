#pragma once

// Turns the signed distance shapes into a triangle mesh (surface nets on a sparse block grid).
// Only blocks near the surface are evaluated, and each block works on its own, so a host can run
// the blocks in parallel.

#include "radici/character/body.hpp"
#include "sdf.hpp"

#include <cstdint>
#include <functional>
#include <vector>

namespace radici::character::mesher {

struct Input {
    const sdf::Prim* prims = nullptr;
    size_t prim_count = 0;
    Vec3 lo{};           // the box to mesh; a surface that leaves it ends there with an open edge
    Vec3 hi{};
    float cell = 0.5f;   // grid spacing in cm
    // Spacing in cm at a place along x (0), y (1) or z (2), for a grid that is finer where it matters.
    // Empty = `cell` everywhere.
    std::function<float(int axis, float at)> spacing;
    bool skip_far_blocks = true;  // off only in tests, to check that skipping loses nothing
    ParallelFor parallel_for;     // may be empty (runs serially)
    // Final surface id for each quad from the sample at its edge crossing. Empty = sample.surface.
    std::function<uint8_t(const sdf::Sample&, Vec3)> classify;
};

struct Output {
    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    std::vector<uint32_t> indices;     // three per triangle; (v1 - v0) x (v2 - v0) points outwards
    std::vector<uint8_t> tri_surface;  // one per triangle
    int blocks_total = 0;
    int blocks_active = 0;
    int missing_neighbors = 0;  // quads dropped because a neighbor cell had no vertex (should be 0)
};

Output run(const Input& input);

}  // namespace radici::character::mesher

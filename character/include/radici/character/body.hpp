#pragma once

// Builds the body mesh from a preset: a figure made of simple shapes that melt into each other, so
// every slider changes something visible and any body the sliders allow comes out whole.
//
// A host can take it plain, as one closed body, or painted: with a finer head, a color on every point
// and no hair, ready for clothes and for the strands of hair.hpp. If sculpted base characters arrive
// (architecture doc section 12), they replace build_body(); the sliders, presets and limits stay.

#include "radici/character/math.hpp"
#include "radici/character/params.hpp"

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace radici::character {

// Runs body(0) .. body(count - 1), possibly in parallel. Empty = serial.
using ParallelFor = std::function<void(int count, const std::function<void(int)>& body)>;

enum class Surface : uint8_t { Skin, Lips, Hair, Cloth, Sclera, Iris, Pupil, Count };

const char* surface_name(Surface surface);

struct LinearColor {
    float r = 1.0f;
    float g = 1.0f;
    float b = 1.0f;
};

struct MeshSection {
    Surface surface = Surface::Skin;
    LinearColor color;
    std::vector<Vec3> positions;
    std::vector<Vec3> normals;
    std::vector<LinearColor> colors;  // one per position when the body is painted, otherwise empty
    std::vector<uint32_t> indices;    // triangles; (v1 - v0) x (v2 - v0) points outwards
};

// Where the body bends, for whoever makes it move. The limbs are the left ones (+y); mirror y for the right.
struct Joints {
    Vec3 pelvis{}, spine{}, chest{}, neck{}, head{};
    Vec3 shoulder{}, elbow{}, wrist{}, fingertips{};
    Vec3 hip{}, knee{}, ankle{}, toes{};
};

// Key points of the generated body, for framing the camera and for the proportion checks.
struct Layout {
    float height = 0.0f;       // top of the head, cm
    float head_height = 0.0f;  // top of the head to the chin
    float leg_length = 0.0f;   // floor to the crotch
    Vec3 head_center{};
    Vec3 body_center{};
    Vec3 eye_left{};
    Vec3 eye_right{};
    float eye_radius = 0.0f;
    Joints joints;
};

struct BuildOptions {
    float cell = 0.5f;  // grid spacing in cm: smaller = finer and slower
    // For a host that dresses the body and grows its hair (hair.hpp): the head gets a grid of its own
    // with this spacing on the face, every point of it is painted, and the solid hair is left out. The
    // two grids meet in an open seam at the bottom of the neck, which the clothes have to cover.
    // 0 = one plain closed body with everything on it.
    float head_cell = 0.0f;
    ParallelFor parallel_for;
    bool skip_far_blocks = true;  // the tests turn this off to prove that skipping loses nothing
};

struct BuildStats {
    int blocks_total = 0;
    int blocks_active = 0;
    int vertices = 0;
    int triangles = 0;
    int missing_neighbors = 0;
    int shapes = 0;
};

struct BodyMesh {
    std::vector<MeshSection> sections;  // only the surfaces that have triangles
    Layout layout;
    BuildStats stats;
};

BodyMesh build_body(const ParamTable& table, const Preset& preset, const BuildOptions& options);

// The body's key points without building a mesh (fast).
Layout body_layout(const ParamTable& table, const Preset& preset);

// Adult-only check on the generated proportions (design doc 9.1). The slider ranges are set so this
// always passes; the tests sweep the ranges to prove it.
struct ProportionCheck {
    bool adult = true;
    float head_ratio = 0.0f;  // head height / body height (adults about 1/7.5; children 1/4 to 1/6)
    float leg_ratio = 0.0f;   // leg length / body height (adults about 0.47)
    std::string reason;       // why it failed, empty when adult
};

ProportionCheck check_proportions(const Layout& layout);

}  // namespace radici::character

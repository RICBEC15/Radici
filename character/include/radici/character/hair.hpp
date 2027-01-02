#pragma once

// Hair, beard, brows and lashes as separate strands: narrow ribbons that start on the skin, follow the
// head, fall with their weight and stay outside of the body. The host draws them.
//
// A strand keeps its place on the head whatever the sliders do, so the hair does not jump while a
// slider moves, and the same settings always give the same hair.

#include "radici/character/body.hpp"

#include <cstdint>
#include <functional>
#include <vector>

namespace radici::character {

enum class StrandKind : uint8_t { Scalp, Beard, Brow, Lash, Count };

struct StrandPoint {
    Vec3 at{};
    Vec3 out{};  // away from what the strand lies on: the flat side of the ribbon looks there
};

struct Strand {
    StrandKind kind = StrandKind::Scalp;
    float width = 0.5f;  // cm, where it is widest
    float shade = 1.0f;  // times the color: no two locks are alike
    int first = 0;       // its points in Hair::points, from the root to the tip
    int count = 0;
};

struct Hair {
    std::vector<Strand> strands;
    std::vector<StrandPoint> points;
    LinearColor colors[size_t(StrandKind::Count)];
};

struct HairOptions {
    int sparse = 1;  // grow one strand in so many, each wider to make up for it: quicker and coarser
    ParallelFor parallel_for;
    // Moves a point out of whatever the character wears, for long hair that falls over the clothes.
    // Called from many threads at once. Empty = no clothes.
    std::function<Vec3(Vec3)> clear_of_clothes;
};

Hair grow_hair(const ParamTable& table, const Preset& preset, const HairOptions& options);

// How wide a ribbon is along its length, as a part of its width: along goes from 0 at the root to 1 at the tip.
inline float strand_taper(float along) {
    const float body = along < 0.20f ? 0.36f + 3.2f * along : 1.0f;
    return body * (1.0f - 0.94f * along * along * along);
}

}  // namespace radici::character

#pragma once

// Signed distance shapes for the body.
//
// The body is a list of simple solids (ellipsoids, rounded cones, rounded boxes) combined in order
// with smooth unions and subtractions. Negative distance = inside. The list is evaluated in order,
// so later shapes (eye sockets, hair) apply on top of earlier ones.

#include "radici/character/math.hpp"

#include <cstddef>
#include <cstdint>

namespace radici::character::sdf {

enum class Shape : uint8_t { Ellipsoid, RoundCone, RoundBox };
// Union and Subtract combine the shape with what came before. Grow is different: inside its own
// shape (and its cut), it pushes the surface built so far outwards by `thickness` and paints the
// grown layer with its surface, the way a beard follows the face under it.
enum class Op : uint8_t { Union, Subtract, Grow };

struct Prim {
    Shape shape = Shape::Ellipsoid;
    Op op = Op::Union;
    uint8_t surface = 0;  // what it looks like (skin, hair, ...), see body.hpp
    uint8_t region = 0;   // which part of the body it belongs to, for clothing
    float blend = 0.0f;   // smooth blend radius in cm; 0 = hard edge
    float thickness = 0.0f;  // Grow only

    // Ellipsoid and rounded box: a center and three orthonormal axes.
    Vec3 center{};
    Vec3 axis_x{1.0f, 0.0f, 0.0f};
    Vec3 axis_y{0.0f, 1.0f, 0.0f};
    Vec3 axis_z{0.0f, 0.0f, 1.0f};
    Vec3 radii{1.0f, 1.0f, 1.0f};  // ellipsoid radii or box half sizes
    float rounding = 0.0f;         // box corner radius

    // Rounded cone: a capsule whose radius goes from ra at a to rb at b.
    Vec3 a{};
    Vec3 b{};
    float ra = 1.0f;
    float rb = 1.0f;

    // Optional cut: keep only the part where dot(p, clip_normal) <= clip_offset.
    bool clipped = false;
    Vec3 clip_normal{0.0f, 0.0f, 1.0f};
    float clip_offset = 0.0f;
    float clip_blend = 0.0f;  // rounds the cut edge

    // Filled by finalize().
    Vec3 bound_center{};
    float bound_radius = 0.0f;
    Vec3 ba{};
    float l2 = 0.0f;
    float rr = 0.0f;
    float a2 = 0.0f;
    float il2 = 0.0f;
};

// Computes the bounding sphere and cached terms. Call once after filling a Prim.
void finalize(Prim& prim);

// Distance from p to one shape (negative inside), including its cut.
float distance(const Prim& prim, Vec3 p);

struct Sample {
    float d = 1e9f;
    uint8_t surface = 0;
    uint8_t region = 0;
};

// Evaluates the shapes prims[order[0..count)] in that order.
Sample evaluate(const Prim* prims, const uint16_t* order, size_t count, Vec3 p);

// The distance alone, for whoever asks about one place at a time: shapes too far away to change the
// answer are passed over.
float distance_to_all(const Prim* prims, size_t count, Vec3 p);

// Smooth minimum and maximum (polynomial, radius k).
inline float smooth_min(float a, float b, float k) {
    if (k <= 0.0f) return a < b ? a : b;
    const float diff = a > b ? a - b : b - a;
    const float h = (k - diff > 0.0f ? k - diff : 0.0f) / k;
    return (a < b ? a : b) - h * h * k * 0.25f;
}

inline float smooth_max(float a, float b, float k) { return -smooth_min(-a, -b, k); }

}  // namespace radici::character::sdf

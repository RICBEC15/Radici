#include "sdf.hpp"

#include <algorithm>
#include <cmath>

namespace radici::character::sdf {

namespace {

float sign_of(float v) { return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : 0.0f); }

Vec3 to_local(const Prim& prim, Vec3 p) {
    const Vec3 rel = p - prim.center;
    return {dot(rel, prim.axis_x), dot(rel, prim.axis_y), dot(rel, prim.axis_z)};
}

// Inigo Quilez's ellipsoid bound: close to the true distance near the surface.
float ellipsoid(Vec3 q, Vec3 r) {
    const Vec3 qr{q.x / r.x, q.y / r.y, q.z / r.z};
    const Vec3 qrr{q.x / (r.x * r.x), q.y / (r.y * r.y), q.z / (r.z * r.z)};
    const float k0 = length(qr);
    const float k1 = length(qrr);
    if (k1 < 1e-9f) return -std::min(r.x, std::min(r.y, r.z));
    return k0 * (k0 - 1.0f) / k1;
}

float round_box(Vec3 q, Vec3 half, float rounding) {
    const Vec3 d{std::fabs(q.x) - half.x + rounding, std::fabs(q.y) - half.y + rounding,
                 std::fabs(q.z) - half.z + rounding};
    const Vec3 outside{std::max(d.x, 0.0f), std::max(d.y, 0.0f), std::max(d.z, 0.0f)};
    const float inside = std::min(std::max(d.x, std::max(d.y, d.z)), 0.0f);
    return length(outside) + inside - rounding;
}

// Inigo Quilez's exact rounded cone, with the shape-only terms cached in the prim.
float round_cone(const Prim& prim, Vec3 p) {
    const Vec3 pa = p - prim.a;
    const float y = dot(pa, prim.ba);
    const float z = y - prim.l2;
    const Vec3 side = pa * prim.l2 - prim.ba * y;
    const float x2 = dot(side, side);
    const float y2 = y * y * prim.l2;
    const float z2 = z * z * prim.l2;
    const float k = sign_of(prim.rr) * prim.rr * prim.rr * x2;
    if (sign_of(z) * prim.a2 * z2 > k) return std::sqrt(x2 + z2) * prim.il2 - prim.rb;
    if (sign_of(y) * prim.a2 * y2 < k) return std::sqrt(x2 + y2) * prim.il2 - prim.ra;
    return (std::sqrt(x2 * prim.a2 * prim.il2) + y * prim.rr) * prim.il2 - prim.ra;
}

}  // namespace

void finalize(Prim& prim) {
    switch (prim.shape) {
        case Shape::Ellipsoid:
            prim.bound_center = prim.center;
            prim.bound_radius = std::max(prim.radii.x, std::max(prim.radii.y, prim.radii.z));
            break;
        case Shape::RoundBox:
            prim.bound_center = prim.center;
            prim.bound_radius = length(prim.radii);
            break;
        case Shape::RoundCone: {
            Vec3 axis = prim.b - prim.a;
            float len = length(axis);
            if (len < 1e-3f) {
                prim.b = prim.a + Vec3{0.0f, 0.0f, 1e-3f};
                axis = prim.b - prim.a;
                len = 1e-3f;
            }
            // The formula needs neither end sphere to swallow the other.
            const float max_diff = len * 0.95f;
            if (prim.ra - prim.rb > max_diff) prim.rb = prim.ra - max_diff;
            if (prim.rb - prim.ra > max_diff) prim.ra = prim.rb - max_diff;
            prim.ba = axis;
            prim.l2 = dot(axis, axis);
            prim.rr = prim.ra - prim.rb;
            prim.a2 = prim.l2 - prim.rr * prim.rr;
            prim.il2 = 1.0f / prim.l2;
            const Vec3 mid = (prim.a + prim.b) * 0.5f;
            prim.bound_center = mid;
            prim.bound_radius = len * 0.5f + std::max(prim.ra, prim.rb);
            break;
        }
    }
}

float distance(const Prim& prim, Vec3 p) {
    float d = 0.0f;
    switch (prim.shape) {
        case Shape::Ellipsoid: d = ellipsoid(to_local(prim, p), prim.radii); break;
        case Shape::RoundBox: d = round_box(to_local(prim, p), prim.radii, prim.rounding); break;
        case Shape::RoundCone: d = round_cone(prim, p); break;
    }
    if (prim.clipped) d = smooth_max(d, dot(p, prim.clip_normal) - prim.clip_offset, prim.clip_blend);
    return d;
}

Sample evaluate(const Prim* prims, const uint16_t* order, size_t count, Vec3 p) {
    Sample sample;
    for (size_t i = 0; i < count; ++i) {
        const Prim& prim = prims[order[i]];
        const float d = distance(prim, p);
        if (prim.op == Op::Union) {
            if (d < sample.d) {
                sample.surface = prim.surface;
                sample.region = prim.region;
            }
            sample.d = smooth_min(sample.d, d, prim.blend);
        } else if (prim.op == Op::Subtract) {
            sample.d = smooth_max(sample.d, -d, prim.blend);
        } else {
            const float grown = smooth_max(sample.d - prim.thickness, d, prim.blend);
            if (grown < sample.d) {
                sample.surface = prim.surface;
                sample.d = grown;
            }
        }
    }
    return sample;
}

float distance_to_all(const Prim* prims, size_t count, Vec3 p) {
    float d = 1e9f;
    for (size_t i = 0; i < count; ++i) {
        const Prim& prim = prims[i];
        const float at_least = length(p - prim.bound_center) - prim.bound_radius;
        if (prim.op == Op::Union) {
            if (at_least < d + prim.blend) d = smooth_min(d, distance(prim, p), prim.blend);
        } else if (prim.op == Op::Subtract) {
            if (at_least < prim.blend - d) d = smooth_max(d, -distance(prim, p), prim.blend);
        } else if (at_least < d) {
            d = std::min(d, smooth_max(d - prim.thickness, distance(prim, p), prim.blend));
        }
    }
    return d;
}

}  // namespace radici::character::sdf

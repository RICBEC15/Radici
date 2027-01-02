#include "head.hpp"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace radici::character {

namespace {

constexpr float kToDegrees = 180.0f / 3.14159265f;

LinearColor mixed(const LinearColor& a, const LinearColor& b, float t) {
    return {lerp1(a.r, b.r, t), lerp1(a.g, b.g, t), lerp1(a.b, b.b, t)};
}

LinearColor times(const LinearColor& c, float r, float g, float b) { return {c.r * r, c.g * g, c.b * b}; }
LinearColor times(const LinearColor& c, float by) { return times(c, by, by, by); }

// A soft spot: 1 in the middle, about 0.37 at the given distance.
float spot(float dx, float dy, float size) { return std::exp(-(dx * dx + dy * dy) / (size * size)); }

// 1 between lo and hi, fading to 0 over `soft` on both sides.
float band(float v, float lo, float hi, float soft) {
    return smoothstep01(lo - soft, lo + soft, v) * (1.0f - smoothstep01(hi - soft, hi + soft, v));
}

}  // namespace

float Head::scalp(Vec3 q) const {
    // Seen from inside the skull: how far down from the top the hair goes, on each side of the head.
    const Vec3 from = q - Vec3{-1.0f, 0.0f, 2.3f};
    const float far_away = std::max(length(from), 1e-3f);
    const float down = std::acos(clamp1(from.z / far_away, -1.0f, 1.0f)) * kToDegrees;
    const float turn = std::atan2(std::fabs(from.y), from.x) * kToDegrees;  // 0 = the forehead, 180 = the nape
    struct Key {
        float turn, masculine, feminine;
    };
    static const Key kEdge[] = {{0.0f, 58.0f, 60.0f},   {18.0f, 57.5f, 60.0f},  {38.0f, 54.0f, 58.5f},  {54.0f, 63.0f, 64.0f},
                                {66.0f, 82.0f, 76.0f},  {76.0f, 101.0f, 86.0f}, {85.0f, 99.0f, 86.0f},  {93.0f, 84.0f, 83.0f},
                                {106.0f, 82.0f, 82.0f}, {118.0f, 92.0f, 92.0f}, {130.0f, 117.0f, 117.0f}, {145.0f, 130.0f, 131.0f},
                                {180.0f, 134.0f, 136.0f}};
    float edge = lerp1(kEdge[0].masculine, kEdge[0].feminine, fem);
    for (size_t key = 1; key < std::size(kEdge); ++key) {
        const Key& a = kEdge[key - 1];
        const Key& b = kEdge[key];
        if (turn < a.turn) break;
        edge = lerp1(lerp1(a.masculine, a.feminine, fem), lerp1(b.masculine, b.feminine, fem), smoothstep01(a.turn, b.turn, turn));
    }
    // No hairline is a clean curve.
    edge += 1.1f * std::sin(q.y * 1.7f + 0.7f) + 0.7f * std::sin(q.y * 4.1f + q.z * 1.9f);
    float here = 1.0f - smoothstep01(edge - 5.5f, edge + 4.5f, down);
    // The ears stand away from the skull, and have no hair.
    if (from.z > -5.0f) {
        const float out = length(Vec3{from.x / 9.6f, from.y / 7.4f, from.z / 9.2f});
        here *= 1.0f - smoothstep01(1.06f, 1.13f, out);
    }
    return here;
}

float Head::mouth(Vec3 q) const {
    if (q.x < 5.5f) return 0.0f;
    const float across = q.y / mouth_half;
    // A small dip in the middle of the upper lip.
    const float half = (0.28f + 0.56f * lips) * (q.z > -6.6f ? 1.0f - 0.16f * std::exp(-across * across * 34.0f) : 1.0f);
    const float up = (q.z + 6.62f) / half;
    return (1.0f - smoothstep01(0.74f, 1.04f, std::sqrt(across * across + up * up))) * smoothstep01(5.8f, 6.6f, q.x);
}

float Head::beard_area(Vec3 q) const {
    const float aside = std::fabs(q.y);
    // Cheeks and jaw: under a line from the ear to the corner of the mouth, and not down the neck.
    const float line = -2.3f - 0.52f * q.x + 0.25f * std::sin(aside * 2.1f);
    float here = 1.0f - smoothstep01(line - 0.5f, line + 0.35f, q.z);
    here *= smoothstep01(-2.2f, -0.4f, q.x + 0.35f * (q.z + 6.0f));
    here *= smoothstep01(-12.2f, -10.2f, q.z + 0.50f * std::max(q.x - 2.0f, 0.0f));
    // In front of the ears it goes up to meet the hair.
    here = std::max(here, band(q.x, -0.1f, 2.0f, 0.5f) * band(q.z, -5.0f, 1.2f, 0.8f) * smoothstep01(4.8f, 5.8f, aside));
    // The moustache, and its way down beside the mouth.
    if (q.x > 5.0f) {
        const float over = band(q.z, -6.3f, -5.0f - 0.10f * aside, 0.25f) * (1.0f - smoothstep01(mouth_half + 0.2f, mouth_half + 1.0f, aside));
        const float beside = band(aside, mouth_half - 0.1f, mouth_half + 1.2f, 0.35f) * band(q.z, -8.5f, -5.6f, 0.4f);
        here = std::max({here, over, beside});
        // The lips stay free, and a little skin under them.
        const float gap = spot((q.y) / 1.6f, (q.z + 7.9f) / 0.45f, 0.9f);
        here *= (1.0f - mouth(q)) * (1.0f - 0.75f * gap);
        // Nothing grows on the nose.
        here *= 1.0f - smoothstep01(-5.0f, -4.5f, q.z) * smoothstep01(7.0f, 7.8f, q.x);
    }
    return here;
}

Vec3 Head::brow_line(float along, float side) {
    return {7.9f - 2.3f * along * along, side * (0.95f + 4.15f * along), 2.5f + 0.85f * along - 0.85f * along * along};
}

float Head::brow(Vec3 q) const {
    if (q.x < 4.3f) return 0.0f;
    const float along = (std::fabs(q.y) - 0.95f) / 4.15f;
    if (along < -0.08f || along > 1.05f) return 0.0f;
    const float half = brow_half * (1.0f - 0.52f * clamp1(along, 0.0f, 1.0f));
    const float off = std::fabs(q.z - brow_line(along, 1.0f).z) / half;
    return (1.0f - smoothstep01(0.55f, 1.15f, off)) * smoothstep01(-0.06f, 0.10f, along) * (1.0f - smoothstep01(0.82f, 1.03f, along));
}

Vec3 Head::lid(float along, bool upper, float side) const {
    const float u = clamp1(along, -1.0f, 1.0f);
    const float open = lid_half * std::sqrt(std::max(1.0f - u * u, 0.0f)) * (upper ? 1.0f : -1.0f);
    // The outer corner sits a little higher.
    const float across = 1.22f * eye_radius * u;
    const float tilt = 0.1219f;
    const float y = across - open * tilt;
    const float z = open + across * tilt;
    const float shell = 1.10f * eye_radius;
    const float x = std::sqrt(std::max(shell * shell - y * y * 0.72f - z * z, 0.0f));
    return {6.15f + x, side * (eye_y + y), 0.3f + z};
}

LinearColor paint_head(const Head& head, const Looks& looks, Vec3 q, float open, float ear) {
    const LinearColor& skin = looks.skin;
    const float aside = std::fabs(q.y);
    LinearColor c = skin;

    // Blood under thin skin: cheeks, nose, ears, and a little on the chin.
    const LinearColor red = times(skin, 1.06f, 0.76f, 0.70f);
    const float front = smoothstep01(2.0f, 5.5f, q.x);
    float flush = 0.55f * spot(aside - 4.1f, q.z + 2.9f, 2.0f) * front;
    flush = std::max(flush, 0.60f * std::exp(-dot(q - Vec3{9.6f, 0.0f, -3.6f}, q - Vec3{9.6f, 0.0f, -3.6f}) / 3.2f));
    flush = std::max(flush, 0.22f * spot(q.y, q.z + 9.6f, 1.6f) * front);
    flush = std::max(flush, 0.55f * smoothstep01(6.7f, 8.0f, aside) * (1.0f - smoothstep01(0.5f, 2.0f, q.x)) * smoothstep01(-6.5f, -5.0f, q.z));
    c = mixed(c, red, flush);

    // Around the eyes the skin is thinner and darker; the edge of the lids carries the lashes.
    const float ey = aside - head.eye_y;
    const float ez = q.z - 0.3f;
    if (q.x > 4.0f) {
        const LinearColor shade = times(skin, 0.66f, 0.50f, 0.48f);
        c = mixed(c, shade, 0.20f * spot(ey / 1.5f, (ez - 1.15f) / 0.62f, 1.0f));
        c = mixed(c, shade, 0.20f * spot((ey + 0.5f) / 1.5f, (ez + 1.15f) / 0.60f, 1.0f));
        const float tilt = 0.1219f;
        const float across = (ey + ez * tilt) / (1.22f * head.eye_radius);
        const float up = (ez - ey * tilt) / head.lid_half;
        const float rim = (std::sqrt(across * across + up * up) - 1.0f) * head.lid_half;
        const float lash = (1.0f - smoothstep01(0.03f, up > 0.0f ? 0.24f : 0.14f, rim)) * smoothstep01(5.9f, 6.5f, q.x);
        c = mixed(c, times(skin, 0.20f, 0.13f, 0.12f), (up > 0.0f ? 0.90f : 0.55f) * lash);
    }

    // The mouth, with the dark line between the lips.
    const float lips = head.mouth(q);
    c = mixed(c, looks.lips, 0.88f * lips);
    const float line = q.z + 6.62f - 0.05f * q.y * q.y;
    c = mixed(c, times(skin, 0.24f, 0.11f, 0.11f),
              0.85f * std::exp(-line * line / 0.012f) * (1.0f - smoothstep01(head.mouth_half * 0.70f, head.mouth_half * 0.98f, aside)) *
                  smoothstep01(5.8f, 6.6f, q.x));

    // It is dark inside the nose, whatever the light.
    const Vec3 hole = head.nostril();
    const Vec3 size = head.nostril_size();
    const float in = length(Vec3{(q.x - hole.x) / size.x, (aside - hole.y) / size.y, (q.z - hole.z) / size.z});
    c = mixed(c, times(skin, 0.10f, 0.05f, 0.04f), 1.0f - smoothstep01(1.0f, 1.5f, in));

    // Where hair grows the skin shows through the roots, darker.
    const LinearColor roots = mixed(times(looks.hair, 0.66f), skin, 0.05f);
    c = mixed(c, times(looks.hair, 0.80f), 0.62f * head.brow(q));
    // Long hair leaves a line of skin free where it is parted, and is thin where it begins.
    const float flowing = smoothstep01(0.30f, 0.60f, head.hair_length);
    const float off = (q.y - head.parting()) / 0.36f;
    const float parted = std::exp(-off * off) * smoothstep01(6.5f, 8.5f, q.z) * smoothstep01(-5.5f, -2.5f, q.x);
    const float grown = head.scalp(q);
    c = mixed(c, roots, 0.97f * (1.0f - ear) * lerp1(grown, smoothstep01(0.40f, 1.0f, grown) * (1.0f - 0.65f * parted), flowing));
    if (head.beard > 0.01f) c = mixed(c, roots, (0.25f + 0.62f * smoothstep01(0.0f, 0.30f, head.beard)) * smoothstep01(0.0f, 0.06f, head.beard) * head.beard_area(q) * (1.0f - ear));

    // Hollows see less of the sky, and what light they get is red from the skin around.
    const float dark = 1.0f - open;
    return times(c, 1.0f - 0.46f * dark, 1.0f - 0.58f * dark, 1.0f - 0.62f * dark);
}

LinearColor paint_eye(const Looks& looks, Vec3 away, float side) {
    const float from_middle = std::acos(clamp1(away.x, -1.0f, 1.0f)) * kToDegrees;
    const float ring = std::atan2(away.z, away.y);
    // White, a little red towards the corners, and in the shade of the upper lid.
    const float to_nose = clamp1(-away.y * side, 0.0f, 1.0f);
    LinearColor c = mixed({0.60f, 0.57f, 0.53f}, {0.52f, 0.28f, 0.23f}, 0.75f * smoothstep01(0.62f, 0.95f, to_nose) + 0.30f * smoothstep01(38.0f, 65.0f, from_middle));
    // The iris: darker at its edge, paler around the pupil, streaked.
    const float streak = 0.5f + 0.5f * std::sin(ring * 23.0f + 1.7f * std::sin(ring * 7.0f));
    LinearColor iris = times(looks.iris, 0.55f + 0.60f * streak);
    iris = mixed(iris, times(looks.iris, 1.7f, 1.45f, 1.1f), 0.50f * (1.0f - smoothstep01(15.0f, 23.0f, from_middle)));
    iris = mixed(iris, times(looks.iris, 0.12f), smoothstep01(23.0f, 30.5f, from_middle));
    c = mixed(iris, c, smoothstep01(29.0f, 32.5f, from_middle));
    c = mixed({0.003f, 0.003f, 0.003f}, c, smoothstep01(12.0f, 16.0f, from_middle));
    const float shade = smoothstep01(-0.02f, 0.40f, away.z);
    return times(c, 1.0f - 0.62f * shade);
}

}  // namespace radici::character

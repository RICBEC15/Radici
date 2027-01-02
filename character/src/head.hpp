#pragma once

// A head in its own measures: a 23 cm head, x forward from the ears, y to the side, z up from the
// middle. It knows where the hair, the beard, the brows, the lips and the lids are on any face the
// sliders can make, so the skin can be painted and the hair can grow in the right places.

#include "radici/character/body.hpp"
#include "radici/character/math.hpp"

namespace radici::character {

inline float smoothstep01(float edge_lo, float edge_hi, float v) {
    const float t = clamp1((v - edge_lo) / (edge_hi - edge_lo), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

struct Head {
    Vec3 origin{};
    float scale = 1.0f;
    float width = 1.0f;

    float fem = 0.0f;
    bool elf = false;
    float eye_y = 3.15f;       // from the middle of the face to an eye
    float eye_radius = 1.2f;
    float lid_half = 0.48f;    // half the height of the open eye
    float brow_half = 0.4f;    // half the height of an eyebrow where it is thickest
    float nose = 1.0f;         // how big it is
    float nose_width = 1.0f;
    float nose_out = 0.0f;     // how far the tip stands out, and turns up
    float nose_up = 0.0f;
    float mouth_half = 2.3f;   // half the width of the mouth
    float lips = 1.0f;         // how full they are
    float beard = 0.0f;
    float hair_length = 0.0f;
    float hair_volume = 0.0f;
    Vec3 ear_root{-1.3f, 7.2f, -1.6f};  // the left ear; the hair lies flat under it
    Vec3 ear_tip{-1.9f, 7.7f, 1.6f};

    Vec3 to_world(Vec3 q) const { return origin + Vec3{q.x * scale, q.y * scale * width, q.z * scale}; }
    Vec3 to_local(Vec3 p) const {
        const Vec3 q = (p - origin) * (1.0f / scale);
        return {q.x, q.y / width, q.z};
    }

    // How much a place on the skin belongs to something, 0 to 1. The places are in the head's own measures.
    float scalp(Vec3 q) const;
    float beard_area(Vec3 q) const;
    float brow(Vec3 q) const;
    float mouth(Vec3 q) const;
    // The edge of the open eye: along goes from -1 at the nose to 1 at the temple.
    Vec3 lid(float along, bool upper, float side) const;
    // The left nostril, a small ball pressed into the nose: its middle, and from there to its edge.
    Vec3 nostril() const { return {8.95f + 0.7f * nose_out, 0.66f * nose_width * nose, -4.72f + 0.8f * nose_up}; }
    Vec3 nostril_size() const { return Vec3{0.62f, 0.34f * nose_width, 0.42f} * nose; }
    // Where long hair is parted: the y of the line.
    float parting() const { return elf || fem > 0.5f ? 0.0f : 1.7f; }
    // The middle line of an eyebrow, 0 at the nose to 1 at the temple; x is only a guess.
    static Vec3 brow_line(float along, float side);
};

// The colors of one character, in linear light.
struct Looks {
    LinearColor skin, lips, hair, iris;
};
Looks looks_of(const ParamTable& table, const Preset& preset);

// The color of the skin at a place on the head: flushed cheeks, lips, the shade of the lids, the roots
// of hair and beard. Open is how much sky the place sees, 0 to 1; ear is 1 on the ears, where no hair grows.
LinearColor paint_head(const Head& head, const Looks& looks, Vec3 q, float open, float ear);

// The color of an eyeball in the direction away from its middle (x looks forward).
LinearColor paint_eye(const Looks& looks, Vec3 away, float side);

// The head of a character, and the shapes the hair lies on: everything but the ears and the hair.
class HairGround {
public:
    HairGround(const ParamTable& table, const Preset& preset);
    ~HairGround();
    HairGround(const HairGround&) = delete;
    HairGround& operator=(const HairGround&) = delete;

    const Head& head() const;
    const Layout& layout() const;
    float distance(Vec3 p) const;
    Vec3 away(Vec3 p) const;  // the direction straight out of the surface

private:
    struct Shapes;
    Shapes* shapes_;
};

}  // namespace radici::character

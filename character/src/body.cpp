#include "radici/character/body.hpp"

#include "head.hpp"
#include "mesher.hpp"
#include "sdf.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <iterator>

namespace radici::character {

const char* surface_name(Surface surface) {
    switch (surface) {
        case Surface::Skin: return "skin";
        case Surface::Lips: return "lips";
        case Surface::Hair: return "hair";
        case Surface::Cloth: return "cloth";
        case Surface::Sclera: return "sclera";
        case Surface::Iris: return "iris";
        case Surface::Pupil: return "pupil";
        case Surface::Count: break;
    }
    return "unknown";
}

namespace {

constexpr float kDegrees = 3.14159265f / 180.0f;

enum Region : uint8_t { kHead = 1, kNeck, kChest, kBelly, kPelvis, kArm, kHand, kLeg, kFoot, kEar };

uint8_t surface_id(Surface surface) { return static_cast<uint8_t>(surface); }

// Reads sliders by id; unknown ids read as the table default.
struct Look {
    const ParamTable& table;
    const Preset& preset;
    float operator()(const char* id) const { return value_of(table, preset, id); }
};

// Everything the shapes and the clothing need, computed once from the sliders.
struct Figure {
    Layout layout;
    float stature = 175.0f;
    float fem = 0.0f;
    bool elf = false;
    float crotch_z = 0.0f;
    float hip_half = 0.0f;
    float bust_z = 0.0f;
    float navel_z = 0.0f;
    bool top_garment = false;
    Head face;
    Vec3 head(Vec3 local) const { return face.to_world(local); }
};

class ShapeList {
public:
    std::vector<sdf::Prim> prims;

    sdf::Prim& ellipsoid(Vec3 center, Vec3 radii, float blend, uint8_t region, Surface surface = Surface::Skin) {
        sdf::Prim prim;
        prim.shape = sdf::Shape::Ellipsoid;
        prim.center = center;
        prim.radii = radii;
        prim.blend = blend;
        prim.region = region;
        prim.surface = surface_id(surface);
        prims.push_back(prim);
        return prims.back();
    }

    sdf::Prim& cone(Vec3 a, Vec3 b, float ra, float rb, float blend, uint8_t region, Surface surface = Surface::Skin) {
        sdf::Prim prim;
        prim.shape = sdf::Shape::RoundCone;
        prim.a = a;
        prim.b = b;
        prim.ra = ra;
        prim.rb = rb;
        prim.blend = blend;
        prim.region = region;
        prim.surface = surface_id(surface);
        prims.push_back(prim);
        return prims.back();
    }

    sdf::Prim& box(Vec3 center, Vec3 half, float rounding, float blend, uint8_t region) {
        sdf::Prim prim;
        prim.shape = sdf::Shape::RoundBox;
        prim.center = center;
        prim.radii = half;
        prim.rounding = rounding;
        prim.blend = blend;
        prim.region = region;
        prim.surface = surface_id(Surface::Skin);
        prims.push_back(prim);
        return prims.back();
    }
};

// Orients a prim so that its local z runs along `along` and its local x is as close to `hint` as possible.
void orient(sdf::Prim& prim, Vec3 along, Vec3 hint) {
    const Vec3 z = normalized(along);
    Vec3 x = hint - z * dot(hint, z);
    if (length(x) < 1e-4f) x = cross(z, Vec3{0.0f, 1.0f, 0.0f});
    x = normalized(x);
    prim.axis_z = z;
    prim.axis_x = x;
    prim.axis_y = cross(z, x);
}

void clip(sdf::Prim& prim, Vec3 normal, Vec3 through, float rounding = 0.0f) {
    prim.clipped = true;
    prim.clip_normal = normalized(normal);
    prim.clip_offset = dot(prim.clip_normal, through);
    prim.clip_blend = rounding;
}

Vec3 on_side(Vec3 left, float side) { return {left.x, left.y * side, left.z}; }

// The arms hang in a relaxed A pose, the legs stand straight under the hips.
Joints place_joints(const Figure& fig, const Look& look) {
    const float stature = fig.stature;
    const auto mf = [&fig](float masculine, float feminine) { return lerp1(masculine, feminine, fig.fem); };
    const float frame = 1.0f + 0.06f * look("frame");
    const float fat_g = 1.0f + 0.35f * (look("body_fat") - 0.3f);
    const float shoulder_z = stature - fig.layout.head_height - stature * 0.045f * (1.0f + 0.25f * look("neck_length"));
    const auto along = [&](float t) { return fig.crotch_z + (shoulder_z - fig.crotch_z) * t; };
    const float shoulder_half = stature * mf(0.1175f, 0.110f) * frame * (1.0f + 0.08f * look("shoulder_width"));
    const float hip_half = fig.hip_half * frame * (1.0f + 0.08f * look("hip_width")) * std::pow(fat_g, 0.8f);
    const float arm_scale = 1.0f + 0.04f * look("arm_length");
    const float foot_len = stature * 0.152f * (1.0f + 0.05f * look("foot_size"));

    Joints j;
    j.pelvis = {-0.004f * stature, 0.0f, along(0.17f)};
    j.spine = {0.0f, 0.0f, along(0.42f)};
    j.chest = {0.0f, 0.0f, along(0.66f)};
    j.neck = {-0.012f * stature, 0.0f, along(1.02f)};
    j.head = fig.head({-2.0f, 0.0f, -7.2f});
    j.shoulder = {-0.010f * stature, shoulder_half - 0.02f * stature, along(0.93f)};
    j.elbow = j.shoulder + normalized({0.06f, std::sin(27.0f * kDegrees), -std::cos(27.0f * kDegrees)}) * (stature * 0.186f * arm_scale);
    j.wrist = j.elbow + normalized({0.16f, std::sin(21.0f * kDegrees), -std::cos(21.0f * kDegrees)}) * (stature * 0.146f * arm_scale);
    j.fingertips = j.wrist + normalized({0.10f, std::sin(18.0f * kDegrees), -std::cos(18.0f * kDegrees)}) *
                                 (stature * 0.108f * (1.0f + 0.06f * look("hand_size")));
    j.hip = {0.0f, hip_half * 0.50f, fig.crotch_z + 0.045f * stature};
    j.knee = {0.006f * stature, hip_half * 0.42f, fig.crotch_z * 0.605f};
    j.ankle = {-0.004f * stature, hip_half * 0.40f, stature * 0.045f};
    j.toes = {j.ankle.x + foot_len * 0.79f, hip_half * 0.40f + 0.004f * stature, 0.0f};
    return j;
}

Figure make_figure(const Look& look, const CharacterDef* who) {
    Figure fig;
    fig.elf = who && who->elf;
    const float stature = look("height");
    const float fem = clamp1(look("body_base"), 0.0f, 1.0f);
    const auto mf = [fem](float masculine, float feminine) { return lerp1(masculine, feminine, fem); };
    fig.stature = stature;
    fig.fem = fem;

    const float head_h = stature * 0.130f * (1.0f + 0.05f * look("head_size"));
    const float chin_z = stature - head_h;
    const float neck_drop = stature * 0.045f * (1.0f + 0.25f * look("neck_length"));
    const float shoulder_z = chin_z - neck_drop;
    const float crotch_z = stature * (0.470f + 0.015f * look("leg_length"));
    const float torso = shoulder_z - crotch_z;

    fig.crotch_z = crotch_z;
    fig.navel_z = crotch_z + 0.40f * torso;
    fig.bust_z = crotch_z + 0.74f * torso;
    fig.hip_half = stature * mf(0.096f, 0.104f);

    Head& face = fig.face;
    face.scale = head_h / 23.0f;
    face.width = 1.0f + 0.06f * look("head_width");
    face.origin = {0.3f, 0.0f, stature - head_h * 0.5f};
    face.fem = fem;
    face.elf = fig.elf;
    face.eye_y = 3.15f * (1.0f + 0.07f * look("eye_spacing"));
    face.eye_radius = 1.2f * (1.0f + 0.08f * look("eye_size") + 0.04f * fem);
    face.lid_half = face.eye_radius * (0.40f + 0.09f * look("eye_opening") + 0.03f * fem);
    face.brow_half = 0.42f * (1.0f + 0.45f * look("brow_thickness")) * (1.0f - 0.15f * fem);
    face.nose = 1.0f + 0.15f * look("nose_size") + 0.06f * (1.0f - fem) - 0.12f * fem;
    face.nose_width = 1.0f + 0.15f * look("nose_width") - 0.06f * fem;
    face.nose_out = 0.6f * look("nose_projection");
    face.nose_up = 0.5f * look("nose_tip") + 0.45f * fem;
    face.mouth_half = 2.3f * (1.0f + 0.12f * look("mouth_width"));
    face.lips = 1.0f + 0.25f * look("lip_fullness") + 0.16f * fem;
    face.beard = fig.elf ? 0.0f : clamp1(look("beard"), 0.0f, 1.0f);
    face.hair_length = clamp1(look("hair_length"), 0.0f, 1.0f);
    face.hair_volume = look("hair_volume");
    if (fig.elf) {
        const float lean = (42.0f - 24.0f * look("ear_tip_angle")) * kDegrees;
        const float ear_length = (7.0f + 8.0f * look("ear_length")) * (1.0f + 0.10f * look("ear_size"));
        face.ear_root = {-1.2f, 7.2f, -1.6f};
        face.ear_tip = face.ear_root + normalized({-std::sin(lean), 0.25f + 0.12f * look("ear_protrusion"), std::cos(lean)}) * ear_length;
    }

    Layout& layout = fig.layout;
    layout.height = stature;
    layout.head_height = head_h;
    layout.leg_length = crotch_z;
    layout.head_center = face.origin;
    layout.body_center = {0.0f, 0.0f, stature * 0.55f};
    layout.eye_radius = face.eye_radius * face.scale;
    layout.eye_left = fig.head({6.15f, face.eye_y, 0.3f});
    layout.eye_right = fig.head({6.15f, -face.eye_y, 0.3f});
    fig.top_garment = fem >= 0.5f;
    layout.joints = place_joints(fig, look);
    return fig;
}

void add_torso(ShapeList& shapes, const Figure& fig, const Look& look) {
    const float stature = fig.stature;
    const float fem = fig.fem;
    const float masc = 1.0f - fem;
    const auto mf = [fem](float masculine, float feminine) { return lerp1(masculine, feminine, fem); };
    const float fat = look("body_fat");
    const float muscle = look("muscle");
    const float frame = 1.0f + 0.06f * look("frame");
    const float fat_g = 1.0f + 0.35f * (fat - 0.3f);
    const float muscle_g = 1.0f + 0.30f * (muscle - 0.35f);

    const float head_h = fig.layout.head_height;
    const float chin_z = stature - head_h;
    const float shoulder_z = chin_z - stature * 0.045f * (1.0f + 0.25f * look("neck_length"));
    const float crotch_z = fig.crotch_z;
    const float torso = shoulder_z - crotch_z;
    const auto along = [&](float t) { return crotch_z + torso * t; };

    const float shoulder_half = stature * mf(0.1175f, 0.110f) * frame * (1.0f + 0.08f * look("shoulder_width"));
    const float chest_half = stature * mf(0.088f, 0.080f) * frame * (1.0f + 0.08f * look("chest_width")) * std::sqrt(fat_g);
    const float chest_depth = stature * mf(0.064f, 0.058f) * (1.0f + 0.10f * look("chest_depth")) * std::pow(fat_g, 0.8f);
    const float waist_half = stature * mf(0.080f, 0.069f) * (1.0f + 0.10f * look("waist_width")) * std::pow(fat_g, 1.3f);
    const float waist_depth = stature * mf(0.056f, 0.052f) * std::pow(fat_g, 1.5f);
    const float hip_half = fig.hip_half * frame * (1.0f + 0.08f * look("hip_width")) * std::pow(fat_g, 0.8f);
    const float hip_depth = stature * mf(0.060f, 0.066f) * fat_g;
    const float blend_body = stature * 0.05f;

    // Core masses, bottom to top.
    shapes.ellipsoid({-0.004f * stature, 0.0f, along(0.17f)}, {hip_depth, hip_half * 0.92f, stature * 0.072f}, 0.0f, kPelvis);
    shapes.ellipsoid({0.004f * stature, 0.0f, along(0.42f)}, {waist_depth, waist_half, stature * 0.085f}, blend_body, kBelly);
    shapes.ellipsoid({0.0f, 0.0f, along(0.68f)}, {chest_depth, chest_half, stature * 0.112f}, blend_body, kChest);
    // Back muscles widen the upper torso.
    shapes.ellipsoid({-chest_depth * 0.30f, 0.0f, along(0.74f)},
                     {chest_depth * 0.78f, chest_half * (1.02f + 0.08f * muscle), stature * 0.085f}, stature * 0.04f, kChest);
    // Shoulder girdle.
    shapes.ellipsoid({-0.010f * stature, 0.0f, along(0.92f)}, {chest_depth * 0.70f, shoulder_half * 0.90f, stature * 0.048f},
                     stature * 0.04f, kChest);

    // Trapezius from the neck base to each shoulder.
    const float neck_r = stature * mf(0.034f, 0.029f) * (1.0f + 0.12f * look("neck_thickness")) *
                         (1.0f + 0.15f * (muscle - 0.35f)) * std::pow(fat_g, 0.3f);
    const Vec3 neck_base{-0.012f * stature, 0.0f, along(1.02f)};
    for (const float side : {1.0f, -1.0f}) {
        const Vec3 acromion{-0.012f * stature, side * (shoulder_half - 0.012f * stature), along(0.965f)};
        shapes.cone(neck_base, acromion, neck_r * (0.85f + 0.15f * masc), stature * 0.022f, stature * 0.03f, kChest);
    }

    // Chest: pectorals for everyone, a bust that grows with the feminine base and the bust slider.
    const float pec = (masc * (0.45f + muscle) + fem * 0.25f) * muscle_g;
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid({chest_depth * 0.48f, side * stature * 0.043f, fig.bust_z + 0.012f * stature},
                         Vec3{stature * 0.026f, stature * 0.050f, stature * 0.036f} * clamp1(pec, 0.2f, 1.6f),
                         stature * 0.03f, kChest);
    }
    const float bust = look("bust") * fem;
    if (bust > 0.02f) {
        const float r = stature * (0.020f + 0.034f * bust) * std::pow(fat_g, 0.6f);
        for (const float side : {1.0f, -1.0f}) {
            sdf::Prim& prim = shapes.ellipsoid({chest_depth * 0.62f, side * chest_half * 0.46f, fig.bust_z},
                                               {r * 0.92f, r, r * 0.95f}, stature * 0.025f, kChest);
            orient(prim, Vec3{0.0f, side * 0.25f, 1.0f}, Vec3{1.0f, 0.0f, 0.0f});
        }
    }

    // Belly fat and glutes.
    if (fat > 0.35f) {
        const float extra = (fat - 0.35f) / 0.65f;
        shapes.ellipsoid({waist_depth * (0.45f + 0.25f * extra), 0.0f, fig.navel_z - 0.012f * stature},
                         {waist_depth * (0.55f + 0.35f * extra), waist_half * 0.78f, stature * 0.07f}, stature * 0.04f, kBelly);
    }
    const float glute = (1.0f + 0.15f * look("glutes")) * std::pow(fat_g, 0.7f) * mf(1.0f, 1.08f);
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid({-hip_depth * 0.52f, side * hip_half * 0.44f, crotch_z + 0.058f * stature},
                         Vec3{stature * 0.044f, stature * 0.048f, stature * 0.058f} * glute, stature * 0.03f, kPelvis);
    }

    // Neck into the head.
    const Vec3 neck_top = fig.head({-2.0f, 0.0f, -7.2f});
    shapes.cone(neck_base + Vec3{0.0f, 0.0f, -0.01f * stature}, neck_top, neck_r, neck_r * 0.95f, stature * 0.02f, kNeck);

    // Arms in a relaxed A pose.
    const Joints& joints = fig.layout.joints;
    const float upper_len = length(joints.elbow - joints.shoulder);
    const float fore_len = length(joints.wrist - joints.elbow);
    const float hand_scale = 1.0f + 0.06f * look("hand_size");
    const float hand_len = stature * 0.108f * hand_scale;
    const float arm_g = (1.0f + 0.10f * look("arm_girth")) * std::pow(fat_g, 0.9f) * (1.0f + 0.25f * (muscle - 0.35f) * (0.5f + masc));
    for (const float side : {1.0f, -1.0f}) {
        const Vec3 joint = on_side(joints.shoulder, side);
        const Vec3 elbow = on_side(joints.elbow, side);
        const Vec3 wrist = on_side(joints.wrist, side);
        const Vec3 dir_upper = normalized(elbow - joint);
        const Vec3 dir_fore = normalized(wrist - elbow);

        // Deltoid.
        shapes.ellipsoid(joint + Vec3{0.0f, side * 0.012f * stature, -0.008f * stature},
                         Vec3{stature * 0.031f, stature * 0.029f, stature * 0.040f} * std::sqrt(arm_g), stature * 0.02f, kArm);
        shapes.cone(joint, elbow, stature * mf(0.0275f, 0.0240f) * arm_g, stature * mf(0.0195f, 0.0168f) * arm_g,
                    stature * 0.015f, kArm);
        // Biceps.
        sdf::Prim& biceps = shapes.ellipsoid(lerp3(joint, elbow, 0.55f) + Vec3{0.010f * stature, 0.0f, 0.0f},
                                             Vec3{stature * 0.017f, stature * 0.016f, upper_len * 0.28f} * (arm_g * (0.85f + 0.3f * muscle)),
                                             stature * 0.012f, kArm);
        orient(biceps, dir_upper, Vec3{1.0f, 0.0f, 0.0f});
        shapes.cone(elbow, wrist, stature * mf(0.0195f, 0.0168f) * arm_g, stature * mf(0.0140f, 0.0120f) * std::sqrt(arm_g),
                    stature * 0.012f, kArm);
        // Forearm muscle near the elbow.
        sdf::Prim& forearm = shapes.ellipsoid(lerp3(elbow, wrist, 0.28f), Vec3{stature * 0.017f, stature * 0.019f, fore_len * 0.30f} * arm_g,
                                              stature * 0.012f, kArm);
        orient(forearm, dir_fore, Vec3{1.0f, 0.0f, 0.0f});

        // Hand: palm and fingers as rounded boxes, palm facing the thigh, plus a thumb.
        const Vec3 dir_hand = normalized(on_side(joints.fingertips, side) - wrist);
        const Vec3 palm_normal = normalized(Vec3{0.0f, -side, 0.0f} - dir_hand * dot(Vec3{0.0f, -side, 0.0f}, dir_hand));
        const float hand_w = stature * mf(0.0245f, 0.0225f) * hand_scale;
        const float hand_t = stature * mf(0.0085f, 0.0075f) * hand_scale * std::sqrt(fat_g);
        sdf::Prim& palm = shapes.box(wrist + dir_hand * (hand_len * 0.27f), {hand_t, hand_w, hand_len * 0.27f},
                                     hand_t * 0.95f, stature * 0.008f, kHand);
        orient(palm, dir_hand, palm_normal);
        sdf::Prim& fingers = shapes.box(wrist + dir_hand * (hand_len * 0.74f), {hand_t * 0.75f, hand_w * 0.92f, hand_len * 0.23f},
                                        hand_t * 0.72f, stature * 0.008f, kHand);
        orient(fingers, dir_hand, palm_normal);
        const Vec3 forward = normalized(cross(palm_normal, dir_hand)) * side;
        const Vec3 thumb_base = wrist + dir_hand * (hand_len * 0.12f) + palm_normal * (hand_t * 0.6f) + forward * (hand_w * 0.75f);
        const Vec3 thumb_tip = thumb_base + dir_hand * (hand_len * 0.38f) + palm_normal * (hand_t * 0.9f) + forward * (hand_w * 0.25f);
        shapes.cone(thumb_base, thumb_tip, hand_t * 0.95f, hand_t * 0.62f, stature * 0.006f, kHand);
    }

    // Legs.
    const float leg_g = (1.0f + 0.10f * look("thigh_girth")) * fat_g * (1.0f + 0.15f * (muscle - 0.35f));
    const float calf_g = (1.0f + 0.10f * look("calf_girth")) * std::pow(fat_g, 0.7f) * (1.0f + 0.2f * (muscle - 0.35f));
    const float ankle_z = stature * 0.045f;
    const float foot_scale = 1.0f + 0.05f * look("foot_size");
    const float foot_len = stature * 0.152f * foot_scale;
    for (const float side : {1.0f, -1.0f}) {
        const Vec3 hip = on_side(joints.hip, side);
        const Vec3 knee = on_side(joints.knee, side);
        const Vec3 ankle = on_side(joints.ankle, side);
        const float r_hip = stature * mf(0.050f, 0.054f) * leg_g;
        const float r_knee = stature * mf(0.0300f, 0.0290f) * std::sqrt(leg_g);
        const float r_ankle = stature * mf(0.0165f, 0.0150f);
        shapes.cone(hip, knee, r_hip, r_knee, stature * 0.03f, kLeg);
        sdf::Prim& quads = shapes.ellipsoid(lerp3(hip, knee, 0.52f) + Vec3{r_hip * 0.25f, 0.0f, 0.0f},
                                            Vec3{r_hip * 0.72f, r_hip * 0.78f, (hip.z - knee.z) * 0.36f} * (0.9f + 0.25f * muscle),
                                            stature * 0.02f, kLeg);
        orient(quads, hip - knee, Vec3{1.0f, 0.0f, 0.0f});
        shapes.ellipsoid(knee + Vec3{r_knee * 0.45f, 0.0f, 0.004f * stature}, Vec3{r_knee * 0.45f, r_knee * 0.6f, r_knee * 0.6f},
                         stature * 0.012f, kLeg);
        shapes.cone(knee, ankle, r_knee * 0.98f, r_ankle, stature * 0.015f, kLeg);
        const float r_calf = stature * mf(0.031f, 0.030f) * calf_g;
        sdf::Prim& calf = shapes.ellipsoid(lerp3(knee, ankle, 0.30f) + Vec3{-r_calf * 0.35f, 0.0f, 0.0f},
                                           {r_calf * 0.78f, r_calf * 0.86f, (knee.z - ankle.z) * 0.27f}, stature * 0.015f, kLeg);
        orient(calf, knee - ankle, Vec3{1.0f, 0.0f, 0.0f});

        // Foot, flat on the floor.
        const float foot_half_w = stature * mf(0.0285f, 0.026f) * foot_scale;
        sdf::Prim& foot = shapes.ellipsoid({ankle.x + foot_len * 0.27f, side * (hip_half * 0.40f + 0.004f * stature), stature * 0.006f},
                                           {foot_len * 0.52f, foot_half_w, stature * 0.020f}, stature * 0.012f, kFoot);
        clip(foot, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 0.0f});
        sdf::Prim& heel = shapes.ellipsoid({ankle.x - foot_len * 0.12f, side * hip_half * 0.40f, stature * 0.024f},
                                           {stature * 0.026f, foot_half_w * 0.82f, stature * 0.024f}, stature * 0.012f, kFoot);
        clip(heel, {0.0f, 0.0f, -1.0f}, {0.0f, 0.0f, 0.0f});
        shapes.ellipsoid({ankle.x + 0.012f * stature, side * hip_half * 0.40f, ankle_z * 0.85f},
                         {stature * 0.030f, stature * 0.020f, stature * 0.030f}, stature * 0.014f, kFoot);
    }
}

void add_head(ShapeList& shapes, const Figure& fig, const Look& look, bool solid_hair) {
    // Head-local units: a 23 cm head, x forward from the ear line, z up from mid-head.
    const float s = fig.face.scale;
    const float fem = fig.fem;
    const float masc = 1.0f - fem;
    const auto H = [&fig](float x, float y, float z) { return fig.head(Vec3{x, y, z}); };
    const auto R = [&fig, s](float x, float y, float z) { return Vec3{x * s, y * s * fig.face.width, z * s}; };

    const float jaw_w = 1.0f + 0.10f * look("jaw_width") + 0.05f * masc - 0.16f * fem;
    const float chin_len = look("chin_length");
    const float chin_proj = look("chin_projection");

    // Cranium and forehead, then the face: the midface and the muzzle, the floor of the mouth, the jaw
    // with the muscle that closes it, and the chin.
    shapes.ellipsoid(H(-1.0f, 0.0f, 2.3f), R(9.6f, 7.4f, 9.2f), 3.0f * s, kHead);
    shapes.ellipsoid(H(2.6f, 0.0f, 4.7f), R(5.2f + 0.2f * fem, 5.5f, 4.4f), 2.5f * s, kHead);
    shapes.ellipsoid(H(3.4f, 0.0f, -3.2f), R(5.3f, 4.9f, 5.6f), 2.4f * s, kHead);
    shapes.ellipsoid(H(5.7f, 0.0f, -6.5f), R(2.55f, 2.9f - 0.2f * fem, 2.5f), 1.8f * s, kHead);
    shapes.ellipsoid(H(1.9f, 0.0f, -7.5f), R(4.8f, 3.4f * jaw_w, 2.2f), 2.2f * s, kHead);
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid(H(1.5f, side * (4.30f - 0.15f * fem) * jaw_w, -4.0f), R(3.3f, 1.70f - 0.20f * fem, 3.7f), 3.0f * s, kHead);
        shapes.cone(H(-1.2f, side * 4.25f * jaw_w, -6.0f - 0.6f * masc), H(5.7f + 0.6f * chin_proj, side * 1.5f * jaw_w, -9.8f - 0.8f * chin_len),
                    (1.15f + 0.60f * masc) * s, (1.10f + 0.40f * masc) * s, 2.6f * s, kHead);
    }
    shapes.ellipsoid(H(6.15f + 0.8f * chin_proj, 0.0f, -9.75f + 0.30f * fem - 0.8f * chin_len), R(1.95f - 0.2f * fem, (1.8f + 0.5f * masc) * jaw_w, 1.85f - 0.25f * fem), 1.7f * s, kHead);

    const float cheek = 1.0f + 0.30f * look("cheek_fullness");
    const float bones = 1.0f + 0.40f * look("cheekbones");
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid(H(4.2f, side * 3.4f, -4.0f), R(2.1f, 1.8f, 2.4f) * cheek, 2.8f * s, kHead);
        shapes.ellipsoid(H(4.0f, side * 4.8f, -1.5f), R(1.3f, 1.6f, 1.0f) * bones, 2.6f * s, kHead);
    }

    // Brow ridge: one soft swelling across the forehead, stronger on masculine faces.
    const float ridge = 1.0f + 0.30f * look("brow_ridge") + 0.20f * masc;
    shapes.ellipsoid(H(8.6f - 2.0f * ridge, 0.0f, 2.7f), R(2.0f * ridge, 5.0f, 1.25f), 2.4f * s, kHead);

    // The eyes lie in hollows between brow, nose and cheek.
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid(H(9.35f, side * (fig.face.eye_y + 0.10f), 0.20f), R(2.05f, 2.15f, 1.40f), 1.2f * s, kHead).op = sdf::Op::Subtract;
    }

    // Nose.
    const float nose = fig.face.nose;
    const float nose_w = fig.face.nose_width;
    const float proj = fig.face.nose_out;
    const float tip_up = fig.face.nose_up;
    shapes.ellipsoid(H(7.5f + 0.5f * proj, 0.0f, -2.5f), R(1.9f, 1.55f * nose_w, 2.5f) * nose, 1.3f * s, kHead);
    shapes.cone(H(7.6f, 0.0f, 1.0f), H(9.9f + proj, 0.0f, -3.5f + tip_up), 0.62f * s * nose, 0.85f * s * nose, 0.9f * s, kHead);
    shapes.ellipsoid(H(9.7f + proj, 0.0f, -3.8f + tip_up), R(0.95f, 1.1f * nose_w, 0.9f) * nose, 0.6f * s, kHead);
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid(H(8.55f + 0.5f * proj, side * 1.18f * nose_w * nose, -4.15f + 0.5f * tip_up), R(1.05f, 0.68f * nose_w, 0.72f) * nose, 0.95f * s * nose, kHead);
    }
    for (const float side : {1.0f, -1.0f}) {
        const Vec3 at = fig.face.nostril();
        const Vec3 size = fig.face.nostril_size();
        shapes.ellipsoid(H(at.x, side * at.y, at.z), R(size.x, size.y, size.z), 0.22f * s, kHead).op = sdf::Op::Subtract;
    }

    // Lips.
    const float lips = fig.face.lips;
    const float mouth_w = 1.0f + 0.12f * look("mouth_width");
    // Each lip is fuller in the middle and thins towards the corners.
    shapes.ellipsoid(H(8.15f, 0.0f, -6.2f), R(0.56f * lips, 1.45f * mouth_w, 0.40f * lips), 0.8f * s, kHead, Surface::Lips);
    shapes.ellipsoid(H(8.00f, 0.0f, -7.0f), R(0.64f * lips, 1.35f * mouth_w, 0.48f * lips), 0.35f * s, kHead, Surface::Lips);
    for (const float side : {1.0f, -1.0f}) {
        shapes.ellipsoid(H(7.85f, side * 1.05f * mouth_w, -6.22f), R(0.42f * lips, 1.25f * mouth_w, 0.30f * lips), 0.35f * s, kHead,
                         Surface::Lips);
        shapes.ellipsoid(H(7.70f, side * 0.95f * mouth_w, -6.88f), R(0.48f * lips, 1.15f * mouth_w, 0.34f * lips), 0.35f * s, kHead,
                         Surface::Lips);
    }

    // Ears: human ears, or long elf ears made of three flat ellipsoids along the tip direction, in a round rim.
    const float ear_size = 1.0f + 0.10f * look("ear_size");
    const float ear_out = look("ear_protrusion");
    for (const float side : {1.0f, -1.0f}) {
        if (!fig.elf) {
            const float out = (10.0f + 12.0f * ear_out) * kDegrees;
            const Vec3 up{-std::sin(15.0f * kDegrees), 0.0f, std::cos(15.0f * kDegrees)};
            const Vec3 ahead{std::cos(out), -side * std::sin(out), 0.0f};
            const Vec3 middle = H(-1.3f, side * (7.1f + 0.5f * ear_out), -1.0f);
            orient(shapes.ellipsoid(middle, R(1.7f, 0.75f, 3.1f) * ear_size, 0.5f * s, kEar), up, ahead);
            // The lobe, and the hollow inside the rim.
            shapes.ellipsoid(middle + (up * -2.5f + ahead * 0.35f) * (s * ear_size), R(0.85f, 0.50f, 0.95f) * ear_size, 0.5f * s, kEar);
            const Vec3 aside = normalized(cross(up, ahead)) * side;
            sdf::Prim& hollow = shapes.ellipsoid(middle + (aside * 0.86f + ahead * 0.22f + up * 0.35f) * (s * ear_size), R(0.95f, 0.50f, 1.85f) * ear_size, 0.25f * s, kEar);
            orient(hollow, up, ahead);
            hollow.op = sdf::Op::Subtract;
            continue;
        }
        const Vec3 base = on_side(fig.face.to_world(fig.face.ear_root), side);
        const Vec3 tip = on_side(fig.face.to_world(fig.face.ear_tip), side);
        const float len = length(tip - base) / s;
        const Vec3 dir = normalized(tip - base);
        const Vec3 width_hint{dir.z, 0.0f, -dir.x};
        const float steps[3][4] = {{0.16f, 0.36f, 0.70f, 2.3f}, {0.50f, 0.26f, 0.55f, 1.6f}, {0.82f, 0.17f, 0.40f, 0.75f}};
        for (const auto& step : steps) {
            sdf::Prim& part = shapes.ellipsoid(base + dir * (step[0] * len * s), Vec3{step[3], step[2], step[1] * len} * s,
                                               0.8f * s, kEar);
            orient(part, dir, width_hint);
        }
        // The rim: along the front and the back, up to the tip.
        const Vec3 point = base + dir * (0.97f * len * s);
        for (const float edge : {1.0f, -1.0f}) {
            const Vec3 low = base + (dir * (0.10f * len) + width_hint * (edge * 1.95f)) * s;
            const Vec3 middle = base + (dir * (0.52f * len) + width_hint * (edge * 1.38f)) * s;
            shapes.cone(low, middle, 0.36f * s, 0.34f * s, 0.35f * s, kEar);
            shapes.cone(middle, point, 0.34f * s, 0.27f * s, 0.35f * s, kEar);
        }
        shapes.ellipsoid(H(-0.9f, side * 7.05f, -3.3f), R(0.80f, 0.45f, 0.95f) * ear_size, 0.9f * s, kEar);
        // The hollow inside the rim, as long as the ear.
        const Vec3 aside = normalized(cross(dir, width_hint)) * side;
        sdf::Prim& hollow = shapes.ellipsoid(base + (dir * (0.36f * len) + aside * 0.80f + width_hint * 0.15f) * s, Vec3{1.15f, 0.52f, 0.30f * len} * s, 0.30f * s, kEar);
        orient(hollow, dir, width_hint);
        hollow.op = sdf::Op::Subtract;
    }

    // The lids lie on each eyeball (a separate mesh), with an almond cut through them for the eye to
    // look out of. The outer corner sits a little higher.
    const Layout& layout = fig.layout;
    const float r_eye = layout.eye_radius;
    for (const float side : {1.0f, -1.0f}) {
        const Vec3 eye = side > 0.0f ? layout.eye_left : layout.eye_right;
        shapes.ellipsoid(eye, Vec3{1.13f, 1.20f, 1.13f} * r_eye, 0.45f * s, kHead);
        sdf::Prim& almond = shapes.ellipsoid(eye + Vec3{r_eye * 0.95f, 0.0f, 0.0f},
                                             {r_eye * 0.80f, r_eye * 1.22f, fig.face.lid_half * s}, 0.16f * s, kHead);
        orient(almond, Vec3{0.0f, -side * std::sin(7.0f * kDegrees), std::cos(7.0f * kDegrees)}, Vec3{1.0f, 0.0f, 0.0f});
        almond.op = sdf::Op::Subtract;
    }

    if (!solid_hair) return;

    // Hair: a cap cut along the hairline, plus volume at the back and sides as it gets longer.
    const float hair_len = look("hair_length");
    const float volume = look("hair_volume");
    const float cap_t = 0.12f + 0.9f * clamp1(hair_len / 0.3f, 0.0f, 1.0f) * (1.0f + 0.4f * volume);
    sdf::Prim& cap = shapes.ellipsoid(H(-1.0f, 0.0f, 2.4f), R(9.6f + cap_t, 7.4f + cap_t, 9.2f + cap_t), 0.3f * s, kHead, Surface::Hair);
    // Short hair stops above the ears; long hair comes down the sides and frames the face.
    const float frame_face = smoothstep01(0.35f, 0.65f, hair_len);
    clip(cap, Vec3{lerp1(0.64f, 0.95f, frame_face), 0.0f, lerp1(-0.77f, -0.31f, frame_face)}, H(7.2f, 0.0f, 7.4f), 0.5f * s);
    if (hair_len > 0.3f) {
        const float t = (hair_len - 0.3f) / 0.7f;
        shapes.ellipsoid(H(-6.9f, 0.0f, 1.0f - 13.0f * t), R(3.4f + 0.6f * volume, 6.6f * (1.0f + 0.12f * volume), 6.0f + 15.0f * t),
                         2.0f * s, kHead, Surface::Hair);
    }
    if (hair_len > 0.45f) {
        const float t = (hair_len - 0.45f) / 0.55f;
        for (const float side : {1.0f, -1.0f}) {
            sdf::Prim& lock = shapes.ellipsoid(H(-3.4f, side * (6.9f + 0.3f * volume), -1.0f - 7.0f * t),
                                               R(2.6f, 1.1f + 0.3f * volume, 4.5f + 8.0f * t), 1.6f * s, kHead, Surface::Hair);
            orient(lock, Vec3{0.25f, 0.0f, 1.0f}, Vec3{1.0f, 0.0f, 0.0f});
        }
    }

    // Beard and moustache: the face under them grown outwards by the beard's thickness, inside a
    // zone around the jaw that is cut along the cheek line, just under the lower lip.
    const float beard = fig.face.beard;
    if (beard > 0.05f) {
        sdf::Prim& zone = shapes.ellipsoid(H(2.6f, 0.0f, -8.6f), R(8.2f, 7.4f, 6.0f), 0.35f * s, kHead, Surface::Hair);
        zone.op = sdf::Op::Grow;
        zone.thickness = (0.10f + 0.9f * beard) * s;
        clip(zone, {0.494f, 0.0f, 0.869f}, H(0.0f, 0.0f, -3.0f), 0.35f * s);
        if (beard > 0.25f) {
            sdf::Prim& moustache = shapes.ellipsoid(H(8.2f, 0.0f, -5.3f), R(1.6f, 2.5f * mouth_w, 0.55f), 0.3f * s, kHead, Surface::Hair);
            moustache.op = sdf::Op::Grow;
            moustache.thickness = (0.08f + 0.35f * beard) * s;
        }
    }
}

Rgb shift_undertone(Rgb skin, float undertone) {
    // Warm adds gold, cool adds pink; small multipliers in linear light.
    const float warm = undertone > 0.0f ? undertone : 0.0f;
    const float cool = undertone < 0.0f ? -undertone : 0.0f;
    skin[0] *= 1.0f + 0.04f * warm + 0.06f * cool;
    skin[1] *= 1.0f + 0.02f * warm - 0.05f * cool;
    skin[2] *= 1.0f - 0.10f * warm + 0.04f * cool;
    return skin;
}

// The palettes say how skin looks in good light; of that light, pale skin gives back clearly less than all. With its
// palette color as paint it would look like plaster in the sun. So pale skin is darker as paint, and where it is warm
// also a little more colored; a cool skin keeps its color, or it would turn lilac.
Rgb as_paint(Rgb skin) {
    const float bright = 0.30f * skin[0] + 0.59f * skin[1] + 0.11f * skin[2];
    const float pale = smoothstep01(0.30f, 0.85f, bright);
    const float warm = clamp1((skin[0] - skin[2]) / std::max(0.25f * bright, 0.01f), 0.0f, 1.0f);
    for (float& c : skin) c = std::max(bright + (c - bright) * (1.0f + 0.30f * pale * warm), 0.0f) * (1.0f - 0.28f * pale);
    return skin;
}

LinearColor to_color(Rgb c) { return {c[0], c[1], c[2]}; }

// Where the surface goes on into the open, a place sees the sky; in a hollow it sees more skin.
float openness(const ShapeList& shapes, Vec3 p, Vec3 normal, float scale) {
    static const float kSteps[3][2] = {{0.5f, 0.42f}, {1.3f, 0.34f}, {2.8f, 0.24f}};
    float open = 1.0f;
    for (const auto& step : kSteps) {
        const float h = step[0] * scale;
        const float d = sdf::distance_to_all(shapes.prims.data(), shapes.prims.size(), p + normal * h);
        open -= step[1] * clamp1((h - d) / h, 0.0f, 1.0f);
    }
    return clamp1(open, 0.0f, 1.0f);
}

void add_eye(BodyMesh& mesh, Vec3 center, float radius, const LinearColor colors[3], const Looks* paint) {
    // A ball looking forward (+X); the iris and the pupil are caps around +X, with a ring of points at
    // each border so that they come out round.
    static const float kRings[] = {0.0f, 7.0f, 12.0f, 14.0f, 16.0f, 19.0f, 22.5f, 26.0f, 29.0f, 32.5f, 38.0f, 46.0f, 56.0f, 70.0f, 88.0f, 110.0f, 135.0f, 160.0f, 180.0f};
    constexpr int kBands = int(sizeof(kRings) / sizeof(kRings[0])) - 1;
    constexpr int kSegments = 40;
    const Surface kinds[3] = {Surface::Sclera, Surface::Iris, Surface::Pupil};
    for (int k = 0; k < 3; ++k) {
        bool found = false;
        for (const MeshSection& section : mesh.sections) found = found || section.surface == kinds[k];
        if (!found) {
            mesh.sections.push_back(MeshSection{});
            mesh.sections.back().surface = kinds[k];
            mesh.sections.back().color = colors[k];
        }
    }
    // Pointers only after every push_back, so none of them is invalidated.
    MeshSection* parts[3] = {nullptr, nullptr, nullptr};
    for (int k = 0; k < 3; ++k) {
        for (MeshSection& section : mesh.sections) {
            if (section.surface == kinds[k]) parts[k] = &section;
        }
    }
    // Rings run from the front pole (+X) to the back pole.
    const auto point = [&](int ring, int seg) {
        const float theta = kRings[ring] * kDegrees;
        const float phi = 360.0f * kDegrees * float(seg % kSegments) / float(kSegments);
        return Vec3{std::cos(theta), std::sin(theta) * std::cos(phi), std::sin(theta) * std::sin(phi)};
    };
    for (int ring = 0; ring < kBands; ++ring) {
        const float middle = 0.5f * (kRings[ring] + kRings[ring + 1]);
        MeshSection& section = *parts[middle < 14.0f ? 2 : (middle < 31.0f ? 1 : 0)];
        for (int seg = 0; seg < kSegments; ++seg) {
            const uint32_t first = uint32_t(section.positions.size());
            for (const Vec3& n : {point(ring, seg), point(ring + 1, seg), point(ring + 1, seg + 1), point(ring, seg + 1)}) {
                section.positions.push_back(center + n * radius);
                section.normals.push_back(n);
                if (paint) section.colors.push_back(paint_eye(*paint, n, center.y > 0.0f ? 1.0f : -1.0f));
            }
            // Outward winding: theta grows away from +X, phi turns around it.
            section.indices.insert(section.indices.end(), {first, first + 1, first + 2, first, first + 2, first + 3});
        }
    }
}

}  // namespace

Layout body_layout(const ParamTable& table, const Preset& preset) {
    const Look look{table, preset};
    return make_figure(look, table.character(preset.character)).layout;
}

ProportionCheck check_proportions(const Layout& layout) {
    ProportionCheck result;
    if (layout.height <= 0.0f) {
        result.adult = false;
        result.reason = "no height";
        return result;
    }
    result.head_ratio = layout.head_height / layout.height;
    result.leg_ratio = layout.leg_length / layout.height;
    if (layout.height < 150.0f) {
        result.adult = false;
        result.reason = "shorter than 150 cm";
    } else if (result.head_ratio > 0.145f) {
        result.adult = false;
        result.reason = "head too large for an adult body";
    } else if (result.leg_ratio < 0.44f) {
        result.adult = false;
        result.reason = "legs too short for an adult body";
    }
    return result;
}

Looks looks_of(const ParamTable& table, const Preset& preset) {
    const Look look{table, preset};
    const CharacterDef* who = table.character(preset.character);
    const Palette* skin_palette = who ? table.palette(who->skin_palette) : nullptr;
    const Palette* eye_palette = who ? table.palette(who->eye_palette) : nullptr;
    const Palette* hair_palette = who ? table.palette(who->hair_palette) : nullptr;
    Rgb skin = skin_palette ? palette_color_linear(*skin_palette, look("skin_tone")) : Rgb{0.6f, 0.45f, 0.35f};
    skin = as_paint(shift_undertone(skin, look("skin_undertone")));
    Rgb hair = hair_palette ? palette_color_linear(*hair_palette, look("hair_color")) : Rgb{0.05f, 0.03f, 0.02f};
    const float gray = clamp1(look("hair_gray"), 0.0f, 1.0f);
    for (float& c : hair) c = lerp1(c, 0.42f, gray);
    const Rgb iris = eye_palette ? palette_color_linear(*eye_palette, look("eye_color")) : Rgb{0.1f, 0.05f, 0.02f};
    Looks looks;
    looks.skin = to_color(skin);
    looks.lips = {skin[0] * 0.92f, skin[1] * 0.58f, skin[2] * 0.60f};
    looks.hair = to_color(hair);
    looks.iris = to_color(iris);
    return looks;
}

struct HairGround::Shapes {
    Figure fig;
    ShapeList list;
};

HairGround::HairGround(const ParamTable& table, const Preset& preset) : shapes_(new Shapes) {
    const Look look{table, preset};
    shapes_->fig = make_figure(look, table.character(preset.character));
    add_torso(shapes_->list, shapes_->fig, look);
    add_head(shapes_->list, shapes_->fig, look, false);
    std::vector<sdf::Prim>& prims = shapes_->list.prims;
    prims.erase(std::remove_if(prims.begin(), prims.end(), [](const sdf::Prim& prim) { return prim.region == kEar || prim.region == kArm || prim.region == kHand; }),
                prims.end());
    for (sdf::Prim& prim : prims) sdf::finalize(prim);
}

HairGround::~HairGround() { delete shapes_; }

const Head& HairGround::head() const { return shapes_->fig.face; }

const Layout& HairGround::layout() const { return shapes_->fig.layout; }

float HairGround::distance(Vec3 p) const { return sdf::distance_to_all(shapes_->list.prims.data(), shapes_->list.prims.size(), p); }

Vec3 HairGround::away(Vec3 p) const {
    static const Vec3 kTetra[4] = {{1.0f, -1.0f, -1.0f}, {-1.0f, -1.0f, 1.0f}, {-1.0f, 1.0f, -1.0f}, {1.0f, 1.0f, 1.0f}};
    Vec3 sum{};
    for (const Vec3& dir : kTetra) sum = sum + dir * distance(p + dir * 0.06f);
    return normalized(sum);
}

BodyMesh build_body(const ParamTable& table, const Preset& preset, const BuildOptions& options) {
    const Look look{table, preset};
    const CharacterDef* who = table.character(preset.character);
    const Figure fig = make_figure(look, who);
    const bool painted = options.head_cell > 0.0f;

    ShapeList shapes;
    add_torso(shapes, fig, look);
    add_head(shapes, fig, look, !painted);
    for (sdf::Prim& prim : shapes.prims) sdf::finalize(prim);

    BodyMesh mesh;
    mesh.layout = fig.layout;
    mesh.stats.shapes = int(shapes.prims.size());

    Vec3 lo{1e9f, 1e9f, 1e9f};
    Vec3 hi{-1e9f, -1e9f, -1e9f};
    for (const sdf::Prim& prim : shapes.prims) {
        if (prim.op != sdf::Op::Union) continue;
        const float r = prim.bound_radius + prim.blend;
        lo = {std::min(lo.x, prim.bound_center.x - r), std::min(lo.y, prim.bound_center.y - r), std::min(lo.z, prim.bound_center.z - r)};
        hi = {std::max(hi.x, prim.bound_center.x + r), std::max(hi.y, prim.bound_center.y + r), std::max(hi.z, prim.bound_center.z + r)};
    }
    const float pad = 2.0f * options.cell + 0.5f;
    lo = lo - Vec3{pad, pad, pad};
    hi = hi + Vec3{pad, pad, pad};
    lo.z = std::max(lo.z, -pad);  // the feet are cut flat at the floor

    // Underwear: briefs for everyone, and a top for feminine bodies.
    const float stature = fig.stature;
    const float crotch_z = fig.crotch_z;
    const float hip_half = fig.hip_half;
    const float briefs_top = crotch_z + 0.088f * stature;
    const float band_lo = fig.bust_z - 0.050f * stature;
    const float band_hi = fig.bust_z + 0.042f * stature;
    const bool top = fig.top_garment;
    const Head face = fig.face;
    mesher::Input input;
    input.prims = shapes.prims.data();
    input.prim_count = shapes.prims.size();
    input.lo = lo;
    input.hi = hi;
    input.cell = options.cell;
    input.parallel_for = options.parallel_for;
    input.skip_far_blocks = options.skip_far_blocks;
    input.classify = [=](const sdf::Sample& sample, Vec3 p) -> uint8_t {
        if (sample.surface != surface_id(Surface::Skin)) return sample.surface;
        const uint8_t region = sample.region;
        // Without paint the eyebrows are a surface of their own.
        if (!painted && region == kHead && face.brow(face.to_local(p)) > 0.5f) return surface_id(Surface::Hair);
        if (region == kPelvis || region == kBelly || region == kLeg) {
            const float side = std::fabs(p.y) / hip_half;
            const float leg_line = crotch_z - 0.025f * stature + 0.075f * stature * smoothstep01(0.15f, 1.0f, side);
            if (p.z <= briefs_top && p.z >= leg_line) return surface_id(Surface::Cloth);
        }
        if (top && (region == kChest || region == kBelly) && p.z >= band_lo && p.z <= band_hi) {
            return surface_id(Surface::Cloth);
        }
        return sample.surface;
    };

    std::vector<mesher::Output> parts;
    if (!painted) {
        parts.push_back(mesher::run(input));
    } else {
        // The body's grid ends exactly at the seam, and the head's starts a little below it.
        const float seam = fig.layout.joints.neck.z + 0.006f * stature;
        const float block = 8.0f * options.cell;
        input.hi.z = seam - 0.5f * options.cell;
        input.lo.z = seam - std::ceil((seam + pad) / block) * block;
        parts.push_back(mesher::run(input));
        // Fine on the face, and up to two and a half times wider around it.
        const float fine = options.head_cell;
        input.lo.z = seam - 1.5f * options.cell;
        input.hi.z = hi.z;
        input.spacing = [fine, &face](int axis, float at) {
            const Vec3 q = face.to_local({at, at, at});
            const float off = axis == 0 ? std::max(4.6f - q.x, q.x - 11.5f) : (axis == 1 ? std::fabs(q.y) - 5.6f : std::max(-10.8f - q.z, q.z - 3.6f));
            // The ears are thin from side to side.
            const float widest = axis == 1 && std::fabs(q.y) > 6.4f && std::fabs(q.y) < 10.5f ? 0.45f : 1.5f;
            return fine * (1.0f + widest * clamp1(off / 3.0f, 0.0f, 1.0f));
        };
        parts.push_back(mesher::run(input));
    }
    for (const mesher::Output& part : parts) {
        mesh.stats.blocks_total += part.blocks_total;
        mesh.stats.blocks_active += part.blocks_active;
        mesh.stats.missing_neighbors += part.missing_neighbors;
    }

    const Looks looks = looks_of(table, preset);
    LinearColor colors[size_t(Surface::Count)];
    colors[size_t(Surface::Skin)] = looks.skin;
    colors[size_t(Surface::Lips)] = looks.lips;
    colors[size_t(Surface::Hair)] = looks.hair;
    colors[size_t(Surface::Cloth)] = {0.105f, 0.098f, 0.092f};
    colors[size_t(Surface::Sclera)] = {0.80f, 0.77f, 0.72f};
    colors[size_t(Surface::Iris)] = looks.iris;
    colors[size_t(Surface::Pupil)] = {0.004f, 0.004f, 0.004f};

    // Split the meshes into one section per surface, each with its own vertices.
    std::vector<int64_t> remap;
    for (int kind = 0; kind < int(Surface::Count); ++kind) {
        MeshSection section;
        section.surface = Surface(kind);
        section.color = colors[kind];
        for (const mesher::Output& part : parts) {
            remap.assign(part.positions.size(), -1);
            for (size_t t = 0; t < part.tri_surface.size(); ++t) {
                if (part.tri_surface[t] != kind) continue;
                for (int corner = 0; corner < 3; ++corner) {
                    const uint32_t v = part.indices[t * 3 + size_t(corner)];
                    if (remap[v] < 0) {
                        remap[v] = int64_t(section.positions.size());
                        section.positions.push_back(part.positions[v]);
                        section.normals.push_back(part.normals[v]);
                    }
                    section.indices.push_back(uint32_t(remap[v]));
                }
            }
        }
        if (!section.indices.empty()) mesh.sections.push_back(std::move(section));
    }
    if (painted) {
        constexpr int kBatch = 512;
        ShapeList earless;
        std::copy_if(shapes.prims.begin(), shapes.prims.end(), std::back_inserter(earless.prims), [](const sdf::Prim& prim) { return prim.region != kEar; });
        // How much of a place belongs to an ear: what stands out from a head without them.
        const auto ear_at = [&earless, &face](Vec3 p, Vec3 q) {
            if (std::fabs(q.y) < 5.0f || q.z < -7.0f || q.x < -7.0f || q.x > 4.0f) return 0.0f;
            return smoothstep01(0.05f, 0.35f, sdf::distance_to_all(earless.prims.data(), earless.prims.size(), p) / face.scale);
        };
        for (MeshSection& section : mesh.sections) {
            section.colors.assign(section.positions.size(), section.color);
            const auto paint = [&](int batch) {
                const size_t end = std::min(section.positions.size(), size_t(batch + 1) * kBatch);
                for (size_t v = size_t(batch) * kBatch; v < end; ++v) {
                    const Vec3 q = face.to_local(section.positions[v]);
                    if (q.z < -16.0f) continue;
                    section.colors[v] = paint_head(face, looks, q, openness(shapes, section.positions[v], section.normals[v], face.scale), ear_at(section.positions[v], q));
                }
            };
            const int batches = int((section.positions.size() + kBatch - 1) / kBatch);
            if (options.parallel_for) {
                options.parallel_for(batches, paint);
            } else {
                for (int batch = 0; batch < batches; ++batch) paint(batch);
            }
        }
    }

    const LinearColor eye_colors[3] = {colors[size_t(Surface::Sclera)], colors[size_t(Surface::Iris)], colors[size_t(Surface::Pupil)]};
    add_eye(mesh, fig.layout.eye_left, fig.layout.eye_radius, eye_colors, painted ? &looks : nullptr);
    add_eye(mesh, fig.layout.eye_right, fig.layout.eye_radius, eye_colors, painted ? &looks : nullptr);

    for (const MeshSection& section : mesh.sections) {
        mesh.stats.vertices += int(section.positions.size());
        mesh.stats.triangles += int(section.indices.size() / 3);
    }
    return mesh;
}

}  // namespace radici::character

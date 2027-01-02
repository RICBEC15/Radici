#include "radici/character/hair.hpp"

#include "head.hpp"

#include <algorithm>
#include <cmath>

namespace radici::character {

namespace {

constexpr float kTurn = 2.39996323f;  // the golden angle: points spread evenly, however many there are

// The same number for the same strand, always.
float chance(uint32_t strand, uint32_t salt) {
    uint32_t v = strand * 747796405u + salt * 2891336453u + 1013904223u;
    v = ((v >> ((v >> 28) + 4)) ^ v) * 277803737u;
    v = (v >> 22) ^ v;
    return float(v & 0xffffffu) / 16777216.0f;
}

Vec3 on_sphere(int i, int count, float lowest) {
    const float z = 1.0f - (float(i) + 0.5f) / float(count) * (1.0f - lowest);
    const float r = std::sqrt(std::max(1.0f - z * z, 0.0f));
    return {r * std::cos(float(i) * kTurn), r * std::sin(float(i) * kTurn), z};
}

// What one thread makes: strands with their points, in order.
struct Batch {
    std::vector<Strand> strands;
    std::vector<StrandPoint> points;

    void start(StrandKind kind, float width, float shade) {
        Strand strand;
        strand.kind = kind;
        strand.width = width;
        strand.shade = shade;
        strand.first = int(points.size());
        strands.push_back(strand);
    }
    void add(Vec3 at, Vec3 out) {
        points.push_back({at, out});
        ++strands.back().count;
    }
    void finish() {
        // A ribbon needs two points.
        if (strands.back().count >= 2) return;
        points.resize(size_t(strands.back().first));
        strands.pop_back();
    }
    // Rounds the corners of the last strand, as much as `loose` says at each point; `outside` takes what
    // moved out of the body and the clothes again.
    template <typename Loose, typename Outside>
    void soften(int passes, const Loose& loose, const Outside& outside) {
        StrandPoint* line = points.data() + strands.back().first;
        for (int pass = 0; pass < passes; ++pass) {
            Vec3 before = line[0].at;
            for (int k = 1; k + 1 < strands.back().count; ++k) {
                const Vec3 here = line[k].at;
                const float amount = loose(here);
                if (amount > 0.0f) {
                    line[k].at = lerp3(here, (before + here * 2.0f + line[k + 1].at) * 0.25f, amount);
                    if (pass + 1 == passes) line[k].at = outside(line[k].at);
                }
                before = here;
            }
        }
    }
};

class Grower {
public:
    Grower(const HairGround& on, const HairOptions& how) : ground(on), head(on.head()), options(how) {}

    static constexpr int kScalp = 8000;
    static constexpr int kBeard = 4800;
    static constexpr int kBrow = 2 * 84;
    static constexpr int kLash = 2 * 52;

    void grow(int i, Batch& batch) const {
        if (i < kScalp) return scalp(i, batch);
        i -= kScalp;
        if (i < kBeard) return beard(i, batch);
        i -= kBeard;
        if (i < kBrow) return brow(i, batch);
        lash(i - kBrow, batch);
    }

private:
    const HairGround& ground;
    const Head& head;
    const HairOptions& options;

    float wider() const { return std::sqrt(float(std::max(options.sparse, 1))); }
    bool skipped(int i) const { return options.sparse > 1 && i % options.sparse != 0; }

    // The skin met by someone who walks from outside towards the middle.
    bool land(Vec3 from, Vec3 towards, Vec3& p) const {
        p = from;
        for (int step = 0; step < 40; ++step) {
            const float d = ground.distance(p);
            if (d < 0.01f) return true;
            p = p + towards * std::min(d, 3.0f);
        }
        return std::fabs(ground.distance(p)) < 0.1f;
    }

    // Keeps a point at least `lift` above the skin.
    Vec3 above(Vec3 p, float lift) const {
        for (int pass = 0; pass < 2; ++pass) {
            const float d = ground.distance(p);
            if (d >= lift) break;
            p = p + ground.away(p) * (lift - d);
        }
        return p;
    }

    // Long hair falls over what the character wears, not through it.
    Vec3 over_clothes(Vec3 p) const { return options.clear_of_clothes && head.to_local(p).z < -8.0f ? options.clear_of_clothes(p) : p; }

    void scalp(int i, Batch& batch) const {
        const uint32_t id = uint32_t(i);
        const float s = head.scale;
        const float longer = head.hair_length;
        const float flowing = smoothstep01(0.30f, 0.60f, longer);  // 0 = cut short, 1 = long and loose
        if (skipped(i)) return;

        const Vec3 dir = on_sphere(i, kScalp, -0.76f);
        const Vec3 middle = head.to_world({-1.0f, 0.0f, 2.3f});
        Vec3 p;
        if (!land(middle + dir * (15.0f * s), -dir, p)) return;
        Vec3 q = head.to_local(p);
        // Combed back, the first line of hair is even; cut short, it is thin.
        if (head.scalp(q) < lerp1(0.25f, 0.60f, flowing) + lerp1(0.60f, 0.30f, flowing) * chance(id, 1)) return;
        // A few locks at the temples stay in front of the ears, and so does all that grows right before them.
        const bool framing = flowing > 0.3f && q.x > 0.2f && q.z < 6.0f && (q.z < 3.0f || (q.x > 0.8f && chance(id, 5) < 0.65f));
        // Long hair covers what grows under it; along the parting nothing does.
        if (chance(id, 2) > lerp1(1.0f, framing ? 0.62f : lerp1(0.40f, 1.0f, smoothstep01(5.0f, 10.0f, q.z)), flowing)) return;

        // Locks that grow near each other lie the same way.
        const uint32_t clump = nearest_clump(dir);
        const float part = head.parting();
        const float root_side = q.y - part >= 0.0f ? 1.0f : -1.0f;
        const float low_root = smoothstep01(3.0f, -3.0f, q.z);

        float len = 0.55f + 19.0f * longer + 36.0f * longer * longer;
        // Cut short, the sides and the nape are shorter; worn long, the ends come down to about the same height.
        len *= lerp1(1.0f - 0.42f * low_root, 1.0f, flowing);
        len += flowing * std::max(q.z + 6.0f, 0.0f) * 0.95f;
        len *= 0.80f + 0.20f * chance(id, 3) + 0.14f * chance(clump, 4);
        if (framing) len *= 0.78f;

        const float layer = std::pow(chance(id, 6), 1.3f);
        const float thick = std::min(0.25f + 1.05f * smoothstep01(0.0f, 0.30f, longer) + 0.25f * longer, 0.10f + 0.35f * len) * (1.0f + 0.45f * head.hair_volume);
        const float messy = lerp1(0.55f, 0.11f, flowing);
        const float lean = (chance(clump, 7) - 0.5f) * 2.0f * messy + (chance(id, 8) - 0.5f) * messy;
        const float wave = chance(clump, 9) * 6.28f;

        const float width = (lerp1(0.175f, 0.25f, flowing) + lerp1(0.14f, 0.20f, flowing) * chance(id, 10)) * s * wider() * std::min(1.0f, 0.35f + 0.16f * len) * (framing ? 0.85f : 1.0f);
        batch.start(StrandKind::Scalp, width, (0.82f + 0.18f * chance(id, 11) + 0.22f * chance(clump, 12)) * lerp1(0.78f, 1.08f, layer));
        Vec3 out = ground.away(p);
        batch.add(p - out * 0.05f, out);
        Vec3 way = normalized(out * lerp1(0.8f, 0.3f, flowing) + flow(q, part, root_side, flowing, framing, lean));
        float gone = 0.0f;
        while (gone < len - 0.01f) {
            const float d = ground.distance(p) / s;
            const float resting = 1.0f - smoothstep01(1.6f, 3.2f, d - thick * layer);
            const float on_head = resting * smoothstep01(-8.5f, -4.5f, q.z);
            Vec3 want = lerp3(fall(q, root_side, framing, chance(id, 13)), flow(q, part, root_side, flowing, framing, lean), on_head);
            // Loose hair waves a little, more towards the ends.
            want = want + cross(out, normalized(want)) * (0.26f * flowing * std::cos(gone * 0.38f + wave) * smoothstep01(4.0f, 16.0f, gone));
            // Short steps around the head, longer ones where the hair hangs.
            float step = lerp1(4.2f, 1.75f, resting);
            if (len - gone < 1.4f * step) step = len - gone;
            gone += step;
            way = normalized(way * 0.45f + normalized(want) * 0.55f);
            Vec3 next = p + way * (step * s);
            // The ends of short hair lie closer, and the ears stand out of the hair.
            const float under_ear = smoothstep01(1.2f, 4.2f, from_ear(q));
            const float lift = s * (0.05f + thick * layer * smoothstep01(0.0f, lerp1(2.4f, 5.5f, flowing), gone) * (1.0f - 0.35f * smoothstep01(0.75f, 1.0f, gone / len) * (1.0f - flowing)) * lerp1(head.elf ? 0.15f : 0.6f, 1.0f, under_ear));
            next = above(next, lift);
            const float high = ground.distance(next);
            // On the head it lies down by itself; cut short, it also follows the nape.
            const float cling = 0.55f * std::max(on_head, (1.0f - flowing) * resting);
            if (high > lift && cling > 0.01f) next = next - ground.away(next) * ((high - lift) * cling);
            // Nothing hangs in front of the face.
            Vec3 local = head.to_local(next);
            if (local.x > 4.0f && local.z < 6.8f) {
                const float clear_y = 5.6f * smoothstep01(6.8f, 5.0f, local.z);
                if (std::fabs(local.y) < clear_y) local.y = (local.y >= 0.0f ? 1.0f : -1.0f) * lerp1(std::fabs(local.y), clear_y, 0.6f);
                next = above(head.to_world(local), lift);
            }
            next = over_clothes(next);
            way = normalized(next - p);
            p = next;
            q = head.to_local(p);
            const float close = 1.0f - smoothstep01(2.0f, 5.0f, ground.distance(p) / s);
            const Vec3 loose = normalized(Vec3{q.x + 1.5f, q.y, 0.6f});
            out = close > 0.01f ? normalized(ground.away(p) * close + loose * (1.0f - close)) : loose;
            batch.add(p, out);
        }
        // Where it leaves the head and where it meets the shoulders it bends without a corner.
        batch.soften(4, [this, flowing](Vec3 at) { return flowing * smoothstep01(-3.0f, -6.0f, head.to_local(at).z); }, [this](Vec3 at) { return over_clothes(above(at, 0.02f)); });
        batch.finish();
    }

    float from_ear(Vec3 q) const {
        const Vec3 along = head.ear_tip - head.ear_root;
        const Vec3 rel = Vec3{q.x, std::fabs(q.y), q.z} - head.ear_root;
        return length(rel - along * clamp1(dot(rel, along) / dot(along, along), 0.0f, 1.0f));
    }

    static uint32_t nearest_clump(Vec3 dir) {
        constexpr int kClumps = 120;
        float best = -2.0f;
        uint32_t found = 0;
        for (int c = 0; c < kClumps; ++c) {
            const float like = dot(dir, on_sphere(c, kClumps, -0.80f));
            if (like > best) {
                best = like;
                found = uint32_t(c);
            }
        }
        return found;
    }

    // Which way the hair lies on the head: off the parting to the side, then back and down.
    Vec3 flow(Vec3 q, float part, float root_side, float flowing, bool framing, float lean) const {
        const float high = smoothstep01(3.5f, 9.5f, q.z);
        float aside = clamp1((q.y - part) / 1.8f, -1.0f, 1.0f);
        if (std::fabs(aside) < 0.35f) aside = 0.35f * root_side;
        Vec3 up_there{lerp1(-0.80f, -0.45f, flowing), 0.95f * aside, -0.12f};
        Vec3 down_there{-0.42f, 0.10f * aside, -1.0f};
        // The back of the head: straight down from the crown.
        const float back = smoothstep01(-4.0f, -8.0f, q.x);
        up_there = lerp3(up_there, Vec3{-0.45f, 0.45f * aside, -0.9f}, back);
        down_there = lerp3(down_there, Vec3{0.05f, 0.0f, -1.0f}, back);
        Vec3 way = lerp3(down_there, up_there, high);
        const float sideways = smoothstep01(3.5f, 5.5f, std::fabs(q.y));
        if (framing) {
            way = lerp3(way, Vec3{-0.10f, 0.12f * root_side, -1.0f}, smoothstep01(7.5f, 5.0f, q.z));
        } else {
            // Behind the ears, not over them.
            const float before = smoothstep01(-5.4f, -3.4f, q.x) * sideways * smoothstep01(7.0f, 3.5f, q.z) * lerp1(0.55f, 1.0f, flowing);
            way = lerp3(way, Vec3{-1.0f, 0.0f, -0.42f - 0.25f * smoothstep01(3.0f, 0.0f, q.z)}, before);
        }
        // No lock lies quite like its neighbors.
        const float c = std::cos(lean), n = std::sin(lean);
        const Vec3 skull = normalized(Vec3{q.x + 1.0f, q.y, q.z - 2.3f});
        const Vec3 across = cross(skull, normalized(way));
        return normalized(normalized(way) * c + across * n);
    }

    // Away from the head its weight takes it down: behind the shoulders, or in front of them from the temples.
    static Vec3 fall(Vec3 q, float root_side, bool framing, float luck) {
        const float x = framing ? 2.6f + 1.2f * luck : -7.0f - 2.0f * luck;
        const float y = root_side * (framing ? 6.5f + 0.9f * luck : std::min(std::fabs(q.y), 3.4f + 2.4f * luck));
        // On the slope of a shoulder a lock would slide apart.
        const float together = framing ? 0.34f : 0.13f, most = framing ? 1.5f : 0.6f;
        return {clamp1((x - q.x) * 0.13f, -0.6f, 0.6f), clamp1((y - q.y) * together, -most, most), -1.0f};
    }

    void beard(int i, Batch& batch) const {
        const uint32_t id = uint32_t(i) + 100000u;
        const float amount = head.beard;
        if (amount < 0.03f || skipped(i)) return;
        const float s = head.scale;
        const Vec3 dir = on_sphere(i, kBeard, -1.0f);
        if (dir.x < -0.35f) return;
        Vec3 p;
        if (!land(head.to_world({1.5f, 0.0f, -6.0f}) + dir * (14.0f * s), -dir, p)) return;
        Vec3 q = head.to_local(p);
        if (head.mouth(q) > 0.25f || head.beard_area(q) < 0.25f + 0.55f * chance(id, 1)) return;
        const float side = q.y >= 0.0f ? 1.0f : -1.0f;
        const float aside = std::fabs(q.y);
        const bool above_mouth = q.x > 5.5f && q.z > -6.3f && aside < head.mouth_half + 0.9f;
        const float chin = smoothstep01(-8.3f, -10.0f, q.z) * smoothstep01(2.0f, 5.5f, q.x);
        float len = above_mouth ? 0.40f + 1.5f * amount : 0.28f + amount * (1.5f + 4.0f * chin);
        len *= 0.70f + 0.60f * chance(id, 2);
        const int count = len > 1.2f ? 6 : 4;
        const float step = len / float(count - 1);
        const float layer = chance(id, 3);
        const float lean = (chance(id, 4) - 0.5f) * 0.9f;
        batch.start(StrandKind::Beard, (0.105f + 0.105f * chance(id, 5) + 0.04f * amount) * s * wider(), (0.90f + 0.42f * chance(id, 6)) * lerp1(0.85f, 1.15f, layer));
        Vec3 out = ground.away(p);
        batch.add(p - out * 0.04f, out);
        Vec3 way = out;
        for (int k = 1; k < count; ++k) {
            Vec3 want = above_mouth ? Vec3{0.10f, side * (0.55f + 0.30f * aside), -0.55f - 0.20f * aside} : Vec3{0.28f * (1.0f - chin) + 0.16f, -0.05f * q.y * chin, -1.0f};
            want = normalized(want) + cross(out, normalized(want)) * lean;
            way = normalized(way * 0.35f + normalized(want) * 0.65f);
            Vec3 next = above(p + way * (step * s), s * (0.03f + (0.05f + 0.50f * amount) * layer * std::min(1.0f, float(k) * step * 0.8f)));
            if (options.clear_of_clothes) next = options.clear_of_clothes(next);
            q = head.to_local(next);
            if (head.mouth(q) > 0.25f) break;  // not over the lips
            way = normalized(next - p);
            p = next;
            out = ground.away(p);
            batch.add(p, out);
        }
        batch.finish();
    }

    void brow(int i, Batch& batch) const {
        const uint32_t id = uint32_t(i) + 200000u;
        const float s = head.scale;
        const float side = i % 2 ? 1.0f : -1.0f;
        const float along = (float(i / 2) + chance(id, 1)) / float(kBrow / 2);
        const float off = chance(id, 2) * 2.0f - 1.0f;
        Vec3 q = Head::brow_line(along, side);
        q.z += off * 0.80f * head.brow_half * (1.0f - 0.52f * along);
        q.x = 12.0f;
        Vec3 p;
        if (!land(head.to_world(q), Vec3{-1.0f, 0.0f, 0.0f}, p)) return;
        // Up at the nose, then outwards, closing in on the middle line.
        const float up = 1.0f - smoothstep01(0.0f, 0.34f, along);
        const Vec3 want = normalized(lerp3(Vec3{0.0f, side * 1.0f, 0.38f - 0.80f * along - 0.40f * off}, Vec3{0.05f, side * 0.85f, 1.0f}, up));
        const float len = (0.58f + 0.30f * chance(id, 3)) * (1.0f - 0.25f * along) * (1.0f - 0.30f * up);
        batch.start(StrandKind::Brow, (0.060f + 0.035f * chance(id, 4)) * s, 0.75f + 0.50f * chance(id, 5));
        for (int k = 0; k < 4; ++k) {
            const Vec3 at = above(p + want * (len * s * float(k) / 3.0f), s * (k == 0 ? -0.03f : 0.03f + 0.025f * float(k)));
            batch.add(at, ground.away(at));
        }
        batch.finish();
    }

    void lash(int i, Batch& batch) const {
        const uint32_t id = uint32_t(i) + 300000u;
        const float s = head.scale;
        const float side = i % 2 ? 1.0f : -1.0f;
        const int place = i / 2;
        const bool upper = place < 34;
        const float along = upper ? -0.86f + 1.80f * (float(place) + chance(id, 1)) / 34.0f : -0.70f + 1.55f * (float(place - 34) + chance(id, 1)) / 18.0f;
        const Vec3 root = head.lid(along, upper, side);
        const Vec3 eye{6.15f, side * head.eye_y, 0.3f};
        const Vec3 radial = normalized(root - eye);
        const float len = (upper ? (0.40f + 0.34f * head.fem) * (0.62f + 0.38f * (along + 1.0f) * 0.5f) : 0.20f + 0.08f * head.fem) * (0.85f + 0.3f * chance(id, 2));
        batch.start(StrandKind::Lash, (upper ? 0.055f : 0.040f) * s, 0.8f + 0.4f * chance(id, 3));
        Vec3 q = root;
        Vec3 way = normalized(Vec3{radial.x + 0.25f, radial.y + side * 0.30f * along, upper ? 0.05f : -0.45f});
        constexpr int kSteps = 4;
        for (int k = 0; k <= kSteps; ++k) {
            batch.add(head.to_world(q), normalized(cross(way, Vec3{0.0f, 1.0f, 0.0f})));
            way = normalized(way + Vec3{0.0f, 0.0f, upper ? 0.30f : 0.10f});  // curled up
            q = q + way * (len / float(kSteps));
        }
        batch.finish();
    }
};

}  // namespace

Hair grow_hair(const ParamTable& table, const Preset& preset, const HairOptions& options) {
    const HairGround ground(table, preset);
    const Grower grower(ground, options);
    constexpr int kAll = Grower::kScalp + Grower::kBeard + Grower::kBrow + Grower::kLash;
    constexpr int kBatch = 48;
    constexpr int kBatches = (kAll + kBatch - 1) / kBatch;
    std::vector<Batch> batches(kBatches);
    const auto work = [&](int b) {
        for (int i = b * kBatch; i < std::min((b + 1) * kBatch, kAll); ++i) grower.grow(i, batches[size_t(b)]);
    };
    if (options.parallel_for) {
        options.parallel_for(kBatches, work);
    } else {
        for (int b = 0; b < kBatches; ++b) work(b);
    }

    Hair hair;
    for (const Batch& batch : batches) {
        const int before = int(hair.points.size());
        for (Strand strand : batch.strands) {
            strand.first += before;
            hair.strands.push_back(strand);
        }
        hair.points.insert(hair.points.end(), batch.points.begin(), batch.points.end());
    }
    const LinearColor base = looks_of(table, preset).hair;
    const auto tinted = [&base](float r, float g, float b) { return LinearColor{base.r * r, base.g * g, base.b * b}; };
    hair.colors[size_t(StrandKind::Scalp)] = base;
    hair.colors[size_t(StrandKind::Beard)] = tinted(1.02f, 0.90f, 0.84f);
    hair.colors[size_t(StrandKind::Brow)] = tinted(0.62f, 0.58f, 0.55f);
    hair.colors[size_t(StrandKind::Lash)] = {0.012f + 0.12f * base.r, 0.008f + 0.10f * base.g, 0.006f + 0.08f * base.b};
    return hair;
}

}  // namespace radici::character

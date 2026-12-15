// Radici simulation core: fixed-point math, deterministic RNG streams, ids.
// Engine-independent C++20. See docs/02-technical-architecture.md.
#pragma once

#include <array>
#include <compare>
#include <cstdint>
#include <string_view>

namespace radici::sim {

// ---------------------------------------------------------------------------
// Q16.16 fixed-point. All state that drives decisions uses this, never float,
// so results are identical across compilers and platforms.
// ---------------------------------------------------------------------------
struct Fixed {
    int32_t raw = 0;

    static constexpr int kShift = 16;
    static constexpr int32_t kOne = 1 << kShift;

    static constexpr Fixed fromRaw(int32_t r) { return Fixed{r}; }
    static constexpr Fixed fromInt(int32_t v) { return Fixed{v * kOne}; }
    // num/den, e.g. ratio(3, 4) == 0.75
    static constexpr Fixed ratio(int64_t num, int64_t den) {
        return Fixed{static_cast<int32_t>((num * kOne) / den)};
    }
    static constexpr Fixed one() { return Fixed{kOne}; }
    static constexpr Fixed zero() { return Fixed{0}; }

    constexpr int32_t toInt() const { return raw >> kShift; }
    // Debug/UI only. Never feed back into the simulation.
    constexpr double toDouble() const { return static_cast<double>(raw) / kOne; }

    friend constexpr Fixed operator+(Fixed a, Fixed b) { return Fixed{a.raw + b.raw}; }
    friend constexpr Fixed operator-(Fixed a, Fixed b) { return Fixed{a.raw - b.raw}; }
    friend constexpr Fixed operator*(Fixed a, Fixed b) {
        return Fixed{static_cast<int32_t>((static_cast<int64_t>(a.raw) * b.raw) >> kShift)};
    }
    friend constexpr Fixed operator/(Fixed a, Fixed b) {
        return Fixed{static_cast<int32_t>((static_cast<int64_t>(a.raw) << kShift) / b.raw)};
    }
    constexpr Fixed& operator+=(Fixed o) { raw += o.raw; return *this; }
    constexpr Fixed& operator-=(Fixed o) { raw -= o.raw; return *this; }
    friend constexpr auto operator<=>(Fixed, Fixed) = default;
};

constexpr Fixed clamp01(Fixed v) {
    if (v.raw < 0) return Fixed::zero();
    if (v.raw > Fixed::kOne) return Fixed::one();
    return v;
}
constexpr Fixed lerp(Fixed a, Fixed b, Fixed t) { return a + (b - a) * t; }

// A normalised trait stored compactly: 0..65535 maps to 0..~1.
using Unit16 = uint16_t;
constexpr Fixed unitToFixed(Unit16 u) { return Fixed::fromRaw(static_cast<int32_t>(u)); }
constexpr Unit16 fixedToUnit(Fixed f) {
    Fixed c = clamp01(f);
    return c.raw >= 0xFFFF ? Unit16{0xFFFF} : static_cast<Unit16>(c.raw);
}

// ---------------------------------------------------------------------------
// Ids
// ---------------------------------------------------------------------------
using LifeId = uint64_t;        // never reused within a world
using MemeId = uint32_t;        // content id (hash of data key); high bit = runtime variant
using DiscoveryId = uint32_t;   // content id
constexpr LifeId kNoLife = 0;
constexpr MemeId kNoMeme = 0;
constexpr MemeId kVariantBit = 0x80000000u;

// FNV-1a, used to turn data-table keys into stable content ids.
constexpr uint32_t contentId(std::string_view key) {
    uint32_t h = 2166136261u;
    for (char c : key) { h ^= static_cast<uint8_t>(c); h *= 16777619u; }
    h &= ~kVariantBit;          // content ids never collide with variant space
    return h == 0 ? 1u : h;
}

// Compile-time id of a content meme or discovery, e.g. memeId("tech.fire_keeping"). Same value as
// MemeRegistry::byKey for every content key (checked in the tests), with no lookup at run time.
consteval uint32_t memeId(std::string_view key) { return contentId(key); }

// ---------------------------------------------------------------------------
// Deterministic RNG: stateless PCG32 streams keyed by
// (world seed, system id, entity id, tick). Evaluation order never matters.
// ---------------------------------------------------------------------------
constexpr uint64_t splitmix64(uint64_t x) {
    x += 0x9E3779B97F4A7C15ull;
    x = (x ^ (x >> 30)) * 0xBF58476D1CE4E5B9ull;
    x = (x ^ (x >> 27)) * 0x94D049BB133111EBull;
    return x ^ (x >> 31);
}

enum class SystemId : uint32_t {
    World = 1,
    Ageing = 2,
    Needs = 3,
    Pairing = 4,
    Reproduction = 5,
    Mortality = 6,
    Transmission = 7,
    Discovery = 8,
    Genetics = 9,
    Influence = 10,
    Founding = 11,
    Taboo = 12,
    Era = 13,      // era transitions
    Story = 14,    // the personal story: Moments, her mood
    War = 15,      // raids, wars, peace
};

class Pcg32 {
public:
    constexpr Pcg32(uint64_t seed, uint64_t seq) : state_(0), inc_((seq << 1u) | 1u) {
        next(); state_ += seed; next();
    }
    constexpr uint32_t next() {
        uint64_t old = state_;
        state_ = old * 6364136223846793005ull + inc_;
        uint32_t xorshifted = static_cast<uint32_t>(((old >> 18u) ^ old) >> 27u);
        uint32_t rot = static_cast<uint32_t>(old >> 59u);
        return (xorshifted >> rot) | (xorshifted << ((~rot + 1u) & 31u));
    }
    // Unbiased integer in [0, bound).
    constexpr uint32_t below(uint32_t bound) {
        if (bound == 0) return 0;
        uint32_t threshold = (~bound + 1u) % bound;
        for (;;) { uint32_t r = next(); if (r >= threshold) return r % bound; }
    }
    // Uniform in [0, 1) as Q16.16.
    constexpr Fixed unit() { return Fixed::fromRaw(static_cast<int32_t>(next() >> 16)); }
    // Uniform in [-1, 1).
    constexpr Fixed signedUnit() { return Fixed::fromRaw(static_cast<int32_t>(next() >> 15) - Fixed::kOne); }
    constexpr bool chance(Fixed p) { return unit() < p; }

private:
    uint64_t state_;
    uint64_t inc_;
};

constexpr Pcg32 stream(uint64_t worldSeed, SystemId system, uint64_t entity, uint64_t tick) {
    uint64_t h = splitmix64(worldSeed);
    h = splitmix64(h ^ static_cast<uint64_t>(system));
    h = splitmix64(h ^ entity);
    h = splitmix64(h ^ tick);
    return Pcg32(h, splitmix64(h ^ 0xDA3E39CB94B95BDBull));
}

// ---------------------------------------------------------------------------
// Time. One canonical tick = 1 in-game hour.
// ---------------------------------------------------------------------------
using Tick = uint64_t;
constexpr Tick kTicksPerDay = 24;
constexpr Tick kDaysPerYear = 365;
constexpr Tick kTicksPerYear = kTicksPerDay * kDaysPerYear;  // 8760, matches LOD tier T3

enum class Season : uint8_t { Spring, Summer, Autumn, Winter };
constexpr Season seasonAt(Tick t) { return static_cast<Season>(((t % kTicksPerYear) * 4) / kTicksPerYear); }

}  // namespace radici::sim

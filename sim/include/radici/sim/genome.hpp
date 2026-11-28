// Genome and personality of a Life.
#pragma once

#include "radici/sim/core.hpp"

namespace radici::sim {

// 64 continuous genes (docs/02-technical-architecture.md §4). Named slots are the ones era 1 reads; the rest are
// carried and inherited so later eras can give them meaning without breaking saves.
enum Gene : uint8_t {
    BodySize = 0,
    Endurance,
    ColdTolerance,
    HeatTolerance,
    DiseaseResistance,
    Fertility,
    Longevity,
    WorkingMemory,
    SocialLearning,   // bias toward copying others
    Curiosity,        // drive to try new things
    LanguageAptitude,
    Dexterity,
    Aggression,
    Sociability,
    Anxiety,
    Diligence,
    kNamedGenes,
    kGeneCount = 64,
};

struct Genome {
    std::array<Unit16, kGeneCount> genes{};

    Fixed get(Gene g) const { return unitToFixed(genes[g]); }

    // Founders: genes centred on 0.5 with spread.
    static Genome random(Pcg32& rng);
    // Child: per gene pick mid-parent value plus small mutation.
    static Genome inherit(const Genome& mother, const Genome& father, Pcg32& rng);
};

// Big-Five-like, shaped by genes plus upbringing noise at birth.
struct Personality {
    Unit16 openness = 0x8000;
    Unit16 conscientiousness = 0x8000;
    Unit16 extraversion = 0x8000;
    Unit16 agreeableness = 0x8000;
    Unit16 neuroticism = 0x8000;

    static Personality fromGenome(const Genome& g, Pcg32& rng);
};

}  // namespace radici::sim

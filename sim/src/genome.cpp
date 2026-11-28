#include "radici/sim/genome.hpp"

namespace radici::sim {

namespace {
Unit16 around(Fixed centre, Fixed spread, Pcg32& rng) {
    return fixedToUnit(centre + rng.signedUnit() * spread);
}
}  // namespace

Genome Genome::random(Pcg32& rng) {
    Genome g;
    for (auto& v : g.genes) v = around(Fixed::ratio(1, 2), Fixed::ratio(1, 4), rng);
    return g;
}

Genome Genome::inherit(const Genome& mother, const Genome& father, Pcg32& rng) {
    Genome g;
    const Fixed mutationChance = Fixed::ratio(3, 100);
    const Fixed mutationSize = Fixed::ratio(1, 10);
    const Fixed segregation = Fixed::ratio(1, 20);  // recombination noise around mid-parent
    for (int k = 0; k < kGeneCount; ++k) {
        Fixed mid = Fixed::fromRaw((static_cast<int32_t>(mother.genes[k]) + father.genes[k]) / 2);
        Fixed v = mid + rng.signedUnit() * segregation;
        if (rng.chance(mutationChance)) v += rng.signedUnit() * mutationSize;
        g.genes[k] = fixedToUnit(v);
    }
    return g;
}

Personality Personality::fromGenome(const Genome& g, Pcg32& rng) {
    auto mix = [&](Fixed gene) {
        // 60% heritable, 40% upbringing and chance
        return fixedToUnit(gene * Fixed::ratio(6, 10) + rng.unit() * Fixed::ratio(4, 10));
    };
    Personality p;
    p.openness = mix(g.get(Curiosity));
    p.conscientiousness = mix(g.get(Diligence));
    p.extraversion = mix(g.get(Sociability));
    p.agreeableness = mix(Fixed::one() - g.get(Aggression));
    p.neuroticism = mix(g.get(Anxiety));
    return p;
}

}  // namespace radici::sim

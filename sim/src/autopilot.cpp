#include "radici/sim/autopilot.hpp"

#include <climits>

namespace radici::sim {

void Autopilot::yearly(Simulation& s, int year) {
    const int pb = s.playerBand();
    if (pb < 0) return;
    const uint16_t b = static_cast<uint16_t>(pb);
    const MemeRegistry& m = s.memes();
    if (o_.influence) {
        if (year == 0) s.giftFire(b);
        if (year == 1) s.teach(b, m.byKey("tech.sharp_flake"));
        if (year == 3) s.teach(b, m.byKey("tech.knapping"));
        if (year % 5 == 4) {
            // Inspire the most curious adult of the band, then calm the band down.
            size_t best = SIZE_MAX;
            for (size_t i = 0; i < s.pop().size(); ++i) {
                if (s.pop().band[i] != b || s.ageYears(i) < Fixed::fromInt(15)) continue;
                if (best == SIZE_MAX || s.pop().genome[i].get(Curiosity) > s.pop().genome[best].get(Curiosity)) best = i;
            }
            if (best != SIZE_MAX) s.inspire(s.pop().id[best]);
            s.calm(b);
        }
    }
    if (o_.guided && year >= 15 && year % 2 == 0) {
        // Show the band the next key idea it is missing (only works if the watchers hold its prerequisites).
        static const char* era1[] = {"lang.mimicry", "lang.proto_words", "tech.fire_making", "belief.burial",
                                     "lang.pointing_grammar", "story.origin"};
        static const char* era2[] = {"tech.cultivation", "tech.pottery", "tech.granary", "belief.planting_festival"};
        const auto& list = s.world().era >= 2 ? era2 : era1;
        const int count = s.world().era >= 2 ? 4 : 6;
        for (int k = 0; k < count; ++k) {
            const MemeId id = m.byKey(list[k]);
            if (s.carriers(b, id, Fixed::ratio(4, 10)) >= 12) continue;
            s.teach(b, id);
            break;
        }
    }
}

void Autopilot::day(Simulation& s) {
    if (days_ % kDaysPerYear == 0) {
        yearly(s, static_cast<int>(days_ / kDaysPerYear));
        if (o_.story) s.addPlayTime(o_.playMinutesPerYear);
    }
    ++days_;

    // Era 2: settle when the Transition crisis asks; stand between the Immortal's village and its enemy.
    if (s.transitionPending() >= 0) s.settle(static_cast<uint16_t>(s.transitionPending()));
    const int pb = s.playerBand();
    if (o_.influence && pb >= 0 && days_ % 30 == 0) {
        const Band& band = s.bands()[static_cast<size_t>(pb)];
        if (band.enemy != Band::kNoBand && band.influence >= Fixed::ratio(6, 10))
            s.mediate(static_cast<uint16_t>(pb), band.enemy);
    }

    if (!o_.story) return;
    const StoryState& st = s.story();
    if (st.hasLeft()) return;
    if (st.pending != MomentId::None) s.answerMoment(0);
    if (st.stage == StoryStage::NotMet) return;
    s.spendTimeTogether();
    if (o_.propose && s.canPropose()) {
        const ProposalPlace place = st.livedMoment(MomentId::JourneyToTheSea) ? ProposalPlace::Sea : ProposalPlace::Grove;
        s.propose(place, ProposalWords::HerLanguage,
                  st.livedMoment(MomentId::TheHoneyGift) ? ProposalGift::Honey : ProposalGift::CarvedStone);
    }
}

}  // namespace radici::sim

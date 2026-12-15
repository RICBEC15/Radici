#include "radici/sim/chapters.hpp"

#include "radici/sim/autopilot.hpp"

namespace radici::sim {

const std::vector<ChapterInfo>& chapters() {
    static const std::vector<ChapterInfo> t = {
        {Chapter::Beginning, "beginning", "The Beginning", "Wake alone in a cold valley, before anyone has seen you.", 0},
        {Chapter::TheMeeting, "meeting", "A Winter Hunt", "Years with the band are behind you. Winter is coming, and something is wounded in the snow.", 10},
        {Chapter::TheSettlement, "settlement", "The Shifting Sky", "The band speaks, keeps fire and buries its dead. Now the climate turns.", 22},
        {Chapter::PlantingFestival, "festival", "The Planting Festival", "The village gathers to sow. She has never seen a festival.", 40},
        {Chapter::TheEngagement, "engagement", "A Question to Ask", "She is ready. Where, with which words and which gift, is up to you.", 55},
        {Chapter::FreeLife, "free", "Promised", "You are engaged. From here the world is yours to live in.", 56},
    };
    return t;
}

const ChapterInfo* findChapter(const std::string& key) {
    for (const auto& c : chapters())
        if (key == c.key) return &c;
    return nullptr;
}

bool atChapter(const Simulation& s, Chapter chapter) {
    const StoryState& st = s.story();
    switch (chapter) {
        case Chapter::Beginning: return true;
        case Chapter::TheMeeting: return st.pending == MomentId::TheMeeting;
        case Chapter::TheSettlement: return s.transitionPending() >= 0;
        case Chapter::PlantingFestival: return st.pending == MomentId::PlantingFestival;
        case Chapter::TheEngagement: return s.canPropose();
        case Chapter::FreeLife: return st.stage == StoryStage::Engaged;
    }
    return false;
}

std::optional<Simulation> startAtChapter(const ChapterStart& start, ChapterReport* report,
                                         const std::function<void(int, const Simulation&)>& progress) {
    ChapterReport r;
    std::optional<Simulation> last;
    for (int attempt = 0; attempt < std::max(1, start.attempts); ++attempt) {
        WorldConfig cfg;
        cfg.seed = attempt == 0 ? start.seed : splitmix64(start.seed ^ (0xC4A9u + static_cast<uint64_t>(attempt)));
        Simulation s(cfg);
        s.setPhotoCharacters(start.immortalFromPhoto, start.elfFromPhoto);
        r.worldSeed = cfg.seed;
        r.attempts = attempt + 1;
        if (start.chapter == Chapter::Beginning) {
            r.reached = true;
            if (report) *report = r;
            return s;
        }
        AutopilotOptions o;
        o.guided = true;
        o.propose = start.chapter != Chapter::TheEngagement;  // the proposal is the player's to stage
        Autopilot pilot(o);
        const int maxDays = start.maxYears * static_cast<int>(kDaysPerYear);
        for (int d = 0; d < maxDays; ++d) {
            if (atChapter(s, start.chapter)) {
                r.reached = true;
                r.yearsSimulated += d / static_cast<int>(kDaysPerYear);
                if (report) *report = r;
                return s;
            }
            pilot.day(s);
            s.runDays(1);
            if (progress && d % static_cast<int>(kDaysPerYear) == 0) progress(d / static_cast<int>(kDaysPerYear), s);
        }
        r.yearsSimulated += start.maxYears;
        last = std::move(s);
    }
    if (report) *report = r;
    return last;  // not reached: the caller can still play this world from where it stands
}

}  // namespace radici::sim

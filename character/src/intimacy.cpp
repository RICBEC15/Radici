#include "radici/character/intimacy.hpp"

#include "radici/character/body.hpp"

namespace radici::character {

namespace {

uint64_t mix_seed(uint64_t z) {
    z += 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

float unit_from(uint64_t& state) {
    state = mix_seed(state);
    return static_cast<float>(state >> 40) / static_cast<float>(1ull << 24);
}

ShortcutResult blocked(ShortcutBlock why, const char* reason) {
    ShortcutResult result;
    result.block = why;
    result.reason = reason;
    return result;
}

}  // namespace

bool can_show_hidden_sliders(const ContentSettings& settings) { return settings.adult_confirmed; }

ContentLevel allowed_level(const ContentSettings& settings) {
    if (settings.level == ContentLevel::Explicit && !settings.adult_confirmed) return ContentLevel::FadeToBlack;
    return settings.level;
}

ShortcutResult check_intimacy_shortcut(const ParamTable& table, const ContentSettings& settings, bool creation_finished,
                                       const Preset& immortal, const Preset& elf) {
    if (!creation_finished) {
        return blocked(ShortcutBlock::CreationNotFinished, "Finish both characters and start the story first.");
    }
    if (!settings.adult_confirmed) {
        return blocked(ShortcutBlock::NotAdultConfirmed, "Intimate scenes need the 18+ confirmation.");
    }
    const ContentLevel level = allowed_level(settings);
    if (level == ContentLevel::Off) {
        return blocked(ShortcutBlock::LevelOff, "Intimate scenes are Off in the settings.");
    }
    if (level == ContentLevel::FadeToBlack) {
        return blocked(ShortcutBlock::LevelFadeToBlack, "The shortcut works only with intimate scenes set to Explicit.");
    }
    if (immortal.from_photo() || elf.from_photo()) {
        return blocked(ShortcutBlock::FromPhoto, "A character made from a photo never takes part in intimate scenes.");
    }
    const CharacterDef* elf_def = table.character(elf.character);
    const CharacterDef* immortal_def = table.character(immortal.character);
    if (!elf_def || !elf_def->elf || !immortal_def || immortal_def->elf) {
        return blocked(ShortcutBlock::WrongCharacters, "Intimate scenes are only between the Immortal and Saelith.");
    }
    for (const Preset* who : {&immortal, &elf}) {
        if (!check_proportions(body_layout(table, *who)).adult) {
            return blocked(ShortcutBlock::NotAdultBody, "Both characters must have adult proportions.");
        }
    }
    ShortcutResult result;
    result.allowed = true;
    return result;
}

HerAnswer her_answer(const HerMood& mood) {
    return mood.comfort >= 0.5f && mood.desire >= 0.5f ? HerAnswer::Yes : HerAnswer::NotNow;
}

HerMood shortcut_mood(uint64_t seed) {
    uint64_t state = mix_seed(seed ^ 0x5341454C495448ull);
    HerMood mood;
    mood.comfort = 0.55f + 0.45f * unit_from(state);
    // desire below 0.5 about one time in five
    mood.desire = 0.375f + 0.625f * unit_from(state);
    return mood;
}

void IntimateScene::answer(HerAnswer reply) {
    if (phase_ != Phase::Asking) return;
    if (reply == HerAnswer::Yes) {
        phase_ = Phase::Playing;
    } else {
        end_with(Ending::SheDeclined);
    }
}

void IntimateScene::she_stops() {
    if (phase_ == Phase::Playing) end_with(Ending::SheStopped);
}

void IntimateScene::player_stops() {
    if (phase_ != Phase::Ended) end_with(Ending::PlayerStopped);
}

void IntimateScene::skip() {
    if (phase_ != Phase::Ended) end_with(Ending::Skipped);
}

void IntimateScene::finish() {
    if (phase_ == Phase::Playing) end_with(Ending::Finished);
}

void IntimateScene::end_with(Ending why) {
    phase_ = Phase::Ended;
    ending_ = why;
}

}  // namespace radici::character

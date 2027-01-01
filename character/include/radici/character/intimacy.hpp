#pragma once

// The rules around intimate scenes between the Immortal and Saelith (design doc 3.7), kept free of
// the engine so the tests can hold them: the content level chosen at first launch, the hidden
// Ctrl+S sliders, the Ctrl+D shortcut and the consent of both characters.
//
// The scenes themselves don't exist yet. This file only decides whether one may open and how it
// goes from asking to playing to ending.

#include "radici/character/params.hpp"

#include <cstdint>
#include <string>

namespace radici::character {

// Chosen at first launch, after the 18+ confirmation, and changeable in the settings at any time.
enum class ContentLevel { Off, FadeToBlack, Explicit };

struct ContentSettings {
    bool adult_confirmed = false;  // "I am 18 or older"
    ContentLevel level = ContentLevel::FadeToBlack;
};

// Ctrl+S in the character editor shows the hidden sliders (breast and penis size) only after the
// player has confirmed being 18 or older.
bool can_show_hidden_sliders(const ContentSettings& settings);

// A content level can be Explicit only after the 18+ confirmation; anything else falls back to
// Fade to black.
ContentLevel allowed_level(const ContentSettings& settings);

enum class ShortcutBlock {
    None,
    CreationNotFinished,  // Ctrl+D works only once both characters are done and the story has started
    NotAdultConfirmed,
    LevelOff,
    LevelFadeToBlack,     // the shortcut opens Explicit scenes only
    FromPhoto,            // either character was made from a photo: never, at any level
    WrongCharacters,
    NotAdultBody,         // a safety net: the slider ranges already make this impossible
};

struct ShortcutResult {
    bool allowed = false;
    ShortcutBlock block = ShortcutBlock::None;
    std::string reason;  // shown to the player when not allowed
};

// Ctrl+D after character creation: an intimate scene with Saelith even before the story has them
// meet. It only opens the scene; she is still asked first (see IntimateScene).
ShortcutResult check_intimacy_shortcut(const ParamTable& table, const ContentSettings& settings, bool creation_finished,
                                       const Preset& immortal, const Preset& elf);

// How Saelith feels right now. Her AI will fill this in from the relationship and the moment; until
// it exists, shortcut_mood() stands in for it.
struct HerMood {
    float comfort = 0.0f;  // 0..1, feels safe and at ease
    float desire = 0.0f;   // 0..1, wants it now
};

enum class HerAnswer { Yes, NotNow };

// She says yes only when she is at ease and wants it. A "not now" is final for that moment.
HerAnswer her_answer(const HerMood& mood);

// The stand-in mood for the shortcut: usually willing, but about one time in five she says not now.
HerMood shortcut_mood(uint64_t seed);

// One intimate scene: she is asked, then it plays only if she said yes, and either of them can stop
// it (or the player skip it) at any moment.
class IntimateScene {
public:
    enum class Phase { Asking, Playing, Ended };
    enum class Ending { None, SheDeclined, SheStopped, PlayerStopped, Skipped, Finished };

    explicit IntimateScene(ContentLevel level) : level_(level) {}

    void answer(HerAnswer reply);
    void she_stops();
    void player_stops();
    void skip();
    void finish();

    Phase phase() const { return phase_; }
    Ending ending() const { return ending_; }
    ContentLevel level() const { return level_; }

private:
    void end_with(Ending why);

    ContentLevel level_;
    Phase phase_ = Phase::Asking;
    Ending ending_ = Ending::None;
};

}  // namespace radici::character

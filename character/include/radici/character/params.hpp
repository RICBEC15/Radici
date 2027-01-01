#pragma once

// The slider table (data/character/params.json) and character presets.
//
// Every slider is a row in the table. A character (the Immortal, the elf) picks which sliders it
// uses, its defaults and its own ranges. The ranges are where the adult-only limits live: a value
// outside them is clamped on load, so no preset can produce a child-like body.

#include <array>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace radici::character {

struct GroupDef {
    std::string id;
    std::string label;
};

struct SliderDef {
    std::string id;
    std::string group;
    std::string label;
    std::string unit;       // "cm" or empty for a plain amount
    std::string low_label;  // optional words for the two ends, e.g. "Masculine" / "Feminine"
    std::string high_label;
    float min = 0.0f;
    float max = 1.0f;
    float def = 0.0f;
    // Shown in the editor only after Ctrl+S, once the player has confirmed being 18 or older.
    bool hidden = false;
    // Shapes only the nude body of Explicit intimate scenes. The body seen in the editor and in the
    // rest of the game always wears underwear, so it ignores these sliders.
    bool nude_only = false;
};

struct Range {
    float min = 0.0f;
    float max = 1.0f;
};

using Rgb = std::array<float, 3>;  // sRGB, 0..1

struct Palette {
    std::string id;
    std::vector<Rgb> stops;  // evenly spaced along a slider's 0..1
};

struct CharacterDef {
    std::string id;
    std::string label;
    std::string default_name;
    bool elf = false;
    std::string skin_palette;
    std::string eye_palette;
    std::string hair_palette;
    // One entry per slider, in table order.
    std::vector<bool> enabled;
    std::vector<float> defaults;
    std::vector<Range> ranges;
};

struct ParamTable {
    int schema = 0;
    std::vector<GroupDef> groups;
    std::vector<SliderDef> sliders;
    std::vector<Palette> palettes;
    std::vector<CharacterDef> characters;

    int slider_index(std::string_view id) const;  // -1 when missing
    const CharacterDef* character(std::string_view id) const;
    const Palette* palette(std::string_view id) const;
};

struct LoadResult {
    bool ok = false;
    ParamTable table;
    std::string error;
};

LoadResult load_params(std::string_view json_text);

// The current preset file format. Bump it, and keep reading the old one, when the format changes.
constexpr int kPresetSchema = 1;

class Preset {
public:
    std::string character;      // a CharacterDef id
    std::string name;
    std::vector<float> values;  // one per slider, in table order

    bool from_photo() const { return from_photo_; }
    // Set by the photo-to-character tool. It is permanent: nothing in the editor clears it, and a
    // character made from a photo never takes part in intimate scenes and can't be shared.
    void mark_from_photo() { from_photo_ = true; }

private:
    bool from_photo_ = false;
    friend struct PresetReader;
};

Preset default_preset(const ParamTable& table, const CharacterDef& who);

// Keeps every value inside the character's ranges. Returns how many values had to move.
int clamp_to_ranges(const ParamTable& table, const CharacterDef& who, Preset& preset);

// A new random look inside the character's ranges, biased towards the middle so most results
// look ordinary. The name and the photo mark are kept.
void randomize(const ParamTable& table, const CharacterDef& who, uint64_t seed, Preset& preset);

std::string write_preset(const ParamTable& table, const Preset& preset);

struct PresetResult {
    bool ok = false;
    Preset preset;
    std::string error;
    std::vector<std::string> warnings;  // unknown sliders, values that had to be clamped
};

PresetResult read_preset(const ParamTable& table, std::string_view json_text);

// Reads a slider of a preset by id, falling back to the table default (0 when unknown).
float value_of(const ParamTable& table, const Preset& preset, std::string_view id);

// Color along a palette, t in 0..1, returned as linear RGB for rendering.
Rgb palette_color_linear(const Palette& palette, float t);

}  // namespace radici::character

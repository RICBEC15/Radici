#include "radici/character/params.hpp"

#include "radici/character/json.hpp"

#include <cmath>

namespace radici::character {

int ParamTable::slider_index(std::string_view id) const {
    for (size_t i = 0; i < sliders.size(); ++i) {
        if (sliders[i].id == id) return static_cast<int>(i);
    }
    return -1;
}

const CharacterDef* ParamTable::character(std::string_view id) const {
    for (const CharacterDef& who : characters) {
        if (who.id == id) return &who;
    }
    return nullptr;
}

const Palette* ParamTable::palette(std::string_view id) const {
    for (const Palette& entry : palettes) {
        if (entry.id == id) return &entry;
    }
    return nullptr;
}

namespace {

float clamp_unit(float v) { return v < 0.0f ? 0.0f : (v > 1.0f ? 1.0f : v); }

std::string text_of(const json::Value& object, std::string_view key) {
    const json::Value* found = object.find(key);
    return found && found->is_string() ? found->as_string() : std::string();
}

bool number_of(const json::Value& object, std::string_view key, float& out) {
    const json::Value* found = object.find(key);
    if (!found || !found->is_number()) return false;
    out = static_cast<float>(found->as_number());
    return true;
}

bool read_rgb(const json::Value& item, Rgb& out) {
    if (!item.is_array() || item.items().size() != 3) return false;
    for (size_t c = 0; c < 3; ++c) {
        if (!item.items()[c].is_number()) return false;
        out[c] = clamp_unit(static_cast<float>(item.items()[c].as_number() / 255.0));
    }
    return true;
}

float clamp_range(float v, Range range) { return v < range.min ? range.min : (v > range.max ? range.max : v); }

uint64_t mix64(uint64_t z) {
    z += 0x9E3779B97F4A7C15ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}

float unit_random(uint64_t& state) {
    state = mix64(state);
    return static_cast<float>(state >> 40) / static_cast<float>(1ull << 24);
}

float srgb_to_linear(float c) {
    return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}

}  // namespace

LoadResult load_params(std::string_view json_text) {
    LoadResult result;
    json::ParseResult parsed = json::parse(json_text);
    if (!parsed.ok) {
        result.error = "params.json: " + parsed.error;
        return result;
    }
    const json::Value& root = parsed.value;
    if (!root.is_object()) {
        result.error = "params.json: the top level must be an object";
        return result;
    }
    ParamTable& table = result.table;
    float schema = 0.0f;
    number_of(root, "schema", schema);
    table.schema = static_cast<int>(schema);
    if (table.schema != 1) {
        result.error = "params.json: unsupported schema " + std::to_string(table.schema);
        return result;
    }

    if (const json::Value* groups = root.find("groups"); groups && groups->is_array()) {
        for (const json::Value& item : groups->items()) {
            GroupDef group{text_of(item, "id"), text_of(item, "label")};
            if (group.id.empty()) {
                result.error = "params.json: a group has no id";
                return result;
            }
            table.groups.push_back(std::move(group));
        }
    }

    const json::Value* sliders = root.find("sliders");
    if (!sliders || !sliders->is_array() || sliders->items().empty()) {
        result.error = "params.json: no sliders";
        return result;
    }
    for (const json::Value& item : sliders->items()) {
        SliderDef slider;
        slider.id = text_of(item, "id");
        slider.group = text_of(item, "group");
        slider.label = text_of(item, "label");
        slider.unit = text_of(item, "unit");
        slider.low_label = text_of(item, "low");
        slider.high_label = text_of(item, "high");
        if (const json::Value* flag = item.find("hidden")) slider.hidden = flag->as_bool();
        if (const json::Value* flag = item.find("nude_only")) slider.nude_only = flag->as_bool();
        const bool has_range = number_of(item, "min", slider.min) && number_of(item, "max", slider.max);
        if (slider.id.empty() || !has_range || !(slider.min < slider.max)) {
            result.error = "params.json: slider '" + slider.id + "' needs an id and min < max";
            return result;
        }
        if (table.slider_index(slider.id) >= 0) {
            result.error = "params.json: slider '" + slider.id + "' is listed twice";
            return result;
        }
        bool group_known = false;
        for (const GroupDef& group : table.groups) group_known = group_known || group.id == slider.group;
        if (!group_known) {
            result.error = "params.json: slider '" + slider.id + "' is in an unknown group";
            return result;
        }
        if (!number_of(item, "default", slider.def)) slider.def = (slider.min + slider.max) * 0.5f;
        slider.def = clamp_range(slider.def, {slider.min, slider.max});
        table.sliders.push_back(std::move(slider));
    }

    if (const json::Value* palettes = root.find("palettes"); palettes && palettes->is_object()) {
        for (size_t i = 0; i < palettes->keys().size(); ++i) {
            Palette entry;
            entry.id = palettes->keys()[i];
            const json::Value& stops = palettes->items()[i];
            if (!stops.is_array() || stops.items().size() < 2) {
                result.error = "params.json: palette '" + entry.id + "' needs at least two colors";
                return result;
            }
            for (const json::Value& stop : stops.items()) {
                Rgb color{};
                if (!read_rgb(stop, color)) {
                    result.error = "params.json: palette '" + entry.id + "' has a color that is not [r, g, b]";
                    return result;
                }
                entry.stops.push_back(color);
            }
            table.palettes.push_back(std::move(entry));
        }
    }

    const json::Value* characters = root.find("characters");
    if (!characters || !characters->is_array() || characters->items().empty()) {
        result.error = "params.json: no characters";
        return result;
    }
    const size_t count = table.sliders.size();
    for (const json::Value& item : characters->items()) {
        CharacterDef who;
        who.id = text_of(item, "id");
        who.label = text_of(item, "label");
        who.default_name = text_of(item, "name");
        if (const json::Value* flag = item.find("elf")) who.elf = flag->as_bool();
        if (who.id.empty()) {
            result.error = "params.json: a character has no id";
            return result;
        }
        if (const json::Value* palettes = item.find("palettes"); palettes && palettes->is_object()) {
            who.skin_palette = text_of(*palettes, "skin");
            who.eye_palette = text_of(*palettes, "eyes");
            who.hair_palette = text_of(*palettes, "hair");
        }
        for (const std::string* id : {&who.skin_palette, &who.eye_palette, &who.hair_palette}) {
            if (!table.palette(*id)) {
                result.error = "params.json: character '" + who.id + "' uses a missing palette '" + *id + "'";
                return result;
            }
        }
        who.enabled.assign(count, true);
        who.defaults.resize(count);
        who.ranges.resize(count);
        for (size_t s = 0; s < count; ++s) {
            who.defaults[s] = table.sliders[s].def;
            who.ranges[s] = {table.sliders[s].min, table.sliders[s].max};
        }
        if (const json::Value* exclude = item.find("exclude"); exclude && exclude->is_array()) {
            for (const json::Value& id : exclude->items()) {
                const int s = table.slider_index(id.as_string());
                if (s < 0) {
                    result.error = "params.json: character '" + who.id + "' excludes an unknown slider '" + id.as_string() + "'";
                    return result;
                }
                who.enabled[static_cast<size_t>(s)] = false;
            }
        }
        if (const json::Value* ranges = item.find("ranges"); ranges && ranges->is_object()) {
            for (size_t r = 0; r < ranges->keys().size(); ++r) {
                const int s = table.slider_index(ranges->keys()[r]);
                const json::Value& pair = ranges->items()[r];
                if (s < 0 || !pair.is_array() || pair.items().size() != 2) {
                    result.error = "params.json: character '" + who.id + "' has a bad range for '" + ranges->keys()[r] + "'";
                    return result;
                }
                const SliderDef& slider = table.sliders[static_cast<size_t>(s)];
                Range range{static_cast<float>(pair.items()[0].as_number()), static_cast<float>(pair.items()[1].as_number())};
                if (!(range.min < range.max) || range.min < slider.min || range.max > slider.max) {
                    result.error = "params.json: character '" + who.id + "' range for '" + slider.id + "' must sit inside the slider's own range";
                    return result;
                }
                who.ranges[static_cast<size_t>(s)] = range;
            }
        }
        if (const json::Value* defaults = item.find("defaults"); defaults && defaults->is_object()) {
            for (size_t d = 0; d < defaults->keys().size(); ++d) {
                const int s = table.slider_index(defaults->keys()[d]);
                if (s < 0 || !defaults->items()[d].is_number()) {
                    result.error = "params.json: character '" + who.id + "' has a bad default for '" + defaults->keys()[d] + "'";
                    return result;
                }
                who.defaults[static_cast<size_t>(s)] = static_cast<float>(defaults->items()[d].as_number());
            }
        }
        for (size_t s = 0; s < count; ++s) who.defaults[s] = clamp_range(who.defaults[s], who.ranges[s]);
        table.characters.push_back(std::move(who));
    }

    result.ok = true;
    return result;
}

Preset default_preset(const ParamTable& table, const CharacterDef& who) {
    Preset preset;
    preset.character = who.id;
    preset.name = who.default_name;
    preset.values = who.defaults;
    preset.values.resize(table.sliders.size(), 0.0f);
    return preset;
}

int clamp_to_ranges(const ParamTable& table, const CharacterDef& who, Preset& preset) {
    int moved = 0;
    preset.values.resize(table.sliders.size(), 0.0f);
    for (size_t s = 0; s < table.sliders.size(); ++s) {
        float& v = preset.values[s];
        if (!std::isfinite(v)) {
            v = who.defaults[s];
            ++moved;
            continue;
        }
        const float kept = clamp_range(v, who.ranges[s]);
        if (kept != v) {
            v = kept;
            ++moved;
        }
    }
    return moved;
}

void randomize(const ParamTable& table, const CharacterDef& who, uint64_t seed, Preset& preset) {
    uint64_t state = mix64(seed ^ 0x52414449434921ull);
    preset.character = who.id;
    preset.values.resize(table.sliders.size(), 0.0f);
    for (size_t s = 0; s < table.sliders.size(); ++s) {
        const Range range = who.ranges[s];
        if (!who.enabled[s]) {
            preset.values[s] = who.defaults[s];
            continue;
        }
        // Average of two draws: a soft bell, so extremes are possible but rare.
        const float t = (unit_random(state) + unit_random(state)) * 0.5f;
        preset.values[s] = range.min + (range.max - range.min) * t;
    }
}

struct PresetReader {
    static void set_from_photo(Preset& preset, bool flag) { preset.from_photo_ = flag; }
};

std::string write_preset(const ParamTable& table, const Preset& preset) {
    json::Value root = json::Value::object();
    root.set("kind", json::Value::string("radici.character"));
    root.set("schema", json::Value::number(kPresetSchema));
    root.set("character", json::Value::string(preset.character));
    root.set("name", json::Value::string(preset.name));
    root.set("fromPhoto", json::Value::from_bool(preset.from_photo()));
    json::Value values = json::Value::object();
    for (size_t s = 0; s < table.sliders.size() && s < preset.values.size(); ++s) {
        values.set(table.sliders[s].id, json::Value::number(preset.values[s]));
    }
    root.set("values", std::move(values));
    return json::write(root);
}

PresetResult read_preset(const ParamTable& table, std::string_view json_text) {
    PresetResult result;
    json::ParseResult parsed = json::parse(json_text);
    if (!parsed.ok) {
        result.error = "preset: " + parsed.error;
        return result;
    }
    const json::Value& root = parsed.value;
    if (!root.is_object() || text_of(root, "kind") != "radici.character") {
        result.error = "preset: this is not a Radici character file";
        return result;
    }
    float schema = 0.0f;
    number_of(root, "schema", schema);
    if (static_cast<int>(schema) < 1 || static_cast<int>(schema) > kPresetSchema) {
        result.error = "preset: unsupported schema " + std::to_string(static_cast<int>(schema));
        return result;
    }
    const CharacterDef* who = table.character(text_of(root, "character"));
    if (!who) {
        result.error = "preset: unknown character '" + text_of(root, "character") + "'";
        return result;
    }
    Preset preset = default_preset(table, *who);
    preset.name = text_of(root, "name");
    if (const json::Value* flag = root.find("fromPhoto")) PresetReader::set_from_photo(preset, flag->as_bool());
    if (const json::Value* values = root.find("values"); values && values->is_object()) {
        for (size_t i = 0; i < values->keys().size(); ++i) {
            const int s = table.slider_index(values->keys()[i]);
            if (s < 0) {
                result.warnings.push_back("unknown slider '" + values->keys()[i] + "' ignored");
                continue;
            }
            if (values->items()[i].is_number()) {
                preset.values[static_cast<size_t>(s)] = static_cast<float>(values->items()[i].as_number());
            }
        }
    }
    const int moved = clamp_to_ranges(table, *who, preset);
    if (moved > 0) result.warnings.push_back(std::to_string(moved) + " value(s) moved inside the allowed ranges");
    result.preset = std::move(preset);
    result.ok = true;
    return result;
}

float value_of(const ParamTable& table, const Preset& preset, std::string_view id) {
    const int s = table.slider_index(id);
    if (s < 0) return 0.0f;
    const size_t slot = static_cast<size_t>(s);
    return slot < preset.values.size() ? preset.values[slot] : table.sliders[slot].def;
}

Rgb palette_color_linear(const Palette& palette, float t) {
    if (palette.stops.empty()) return {0.5f, 0.5f, 0.5f};
    if (palette.stops.size() == 1) {
        return {srgb_to_linear(palette.stops[0][0]), srgb_to_linear(palette.stops[0][1]), srgb_to_linear(palette.stops[0][2])};
    }
    const float clamped = clamp_unit(t);
    const float scaled = clamped * static_cast<float>(palette.stops.size() - 1);
    size_t lower = static_cast<size_t>(scaled);
    if (lower >= palette.stops.size() - 1) lower = palette.stops.size() - 2;
    const float f = scaled - static_cast<float>(lower);
    Rgb out{};
    for (size_t c = 0; c < 3; ++c) {
        // Blend in linear light so the middle of a gradient doesn't go muddy.
        const float a = srgb_to_linear(palette.stops[lower][c]);
        const float b = srgb_to_linear(palette.stops[lower + 1][c]);
        out[c] = a + (b - a) * f;
    }
    return out;
}

}  // namespace radici::character

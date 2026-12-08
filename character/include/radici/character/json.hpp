#pragma once

// A small JSON reader and writer for the slider table and preset files.
// No exceptions and no locale: numbers always use '.' whatever the system language is.

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace radici::character::json {

enum class Type : uint8_t { Null, Bool, Number, String, Array, Object };

class Value {
public:
    Value() = default;
    static Value from_bool(bool flag);
    static Value number(double amount);
    static Value string(std::string text);
    static Value array();
    static Value object();

    Type type() const { return type_; }
    bool is_object() const { return type_ == Type::Object; }
    bool is_array() const { return type_ == Type::Array; }
    bool is_number() const { return type_ == Type::Number; }
    bool is_string() const { return type_ == Type::String; }
    bool is_bool() const { return type_ == Type::Bool; }

    bool as_bool(bool fallback = false) const { return type_ == Type::Bool ? flag_ : fallback; }
    double as_number(double fallback = 0.0) const { return type_ == Type::Number ? amount_ : fallback; }
    // Empty when the value is not a string.
    const std::string& as_string() const { return text_; }

    // Array items, or object values (in file order) for an object.
    const std::vector<Value>& items() const { return items_; }
    // Object keys in file order; empty for anything else.
    const std::vector<std::string>& keys() const { return keys_; }
    // Object lookup; nullptr when missing or when this is not an object.
    const Value* find(std::string_view key) const;

    void push(Value item);                    // arrays
    void set(std::string key, Value item);    // objects (replaces an existing key)

private:
    Type type_ = Type::Null;
    bool flag_ = false;
    double amount_ = 0.0;
    std::string text_;
    std::vector<std::string> keys_;
    std::vector<Value> items_;
};

struct ParseResult {
    bool ok = false;
    Value value;
    std::string error;  // "line N: ..." when ok is false
};

ParseResult parse(std::string_view text);

// Pretty-printed with two-space indents and a trailing newline.
std::string write(const Value& value);

// Numbers are written with at most 4 decimals (enough for sliders) and no exponent.
std::string format_number(double amount);

}  // namespace radici::character::json

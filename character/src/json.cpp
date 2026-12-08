#include "radici/character/json.hpp"

#include <cmath>
#include <cstdio>

namespace radici::character::json {

Value Value::from_bool(bool flag) {
    Value v;
    v.type_ = Type::Bool;
    v.flag_ = flag;
    return v;
}

Value Value::number(double amount) {
    Value v;
    v.type_ = Type::Number;
    v.amount_ = amount;
    return v;
}

Value Value::string(std::string text) {
    Value v;
    v.type_ = Type::String;
    v.text_ = std::move(text);
    return v;
}

Value Value::array() {
    Value v;
    v.type_ = Type::Array;
    return v;
}

Value Value::object() {
    Value v;
    v.type_ = Type::Object;
    return v;
}

const Value* Value::find(std::string_view key) const {
    if (type_ != Type::Object) return nullptr;
    for (size_t i = 0; i < keys_.size(); ++i) {
        if (keys_[i] == key) return &items_[i];
    }
    return nullptr;
}

void Value::push(Value item) {
    if (type_ == Type::Array) items_.push_back(std::move(item));
}

void Value::set(std::string key, Value item) {
    if (type_ != Type::Object) return;
    for (size_t i = 0; i < keys_.size(); ++i) {
        if (keys_[i] == key) {
            items_[i] = std::move(item);
            return;
        }
    }
    keys_.push_back(std::move(key));
    items_.push_back(std::move(item));
}

namespace {

constexpr int kMaxDepth = 64;

class Reader {
public:
    explicit Reader(std::string_view source) : src_(source) {}

    ParseResult run() {
        ParseResult result;
        skip_space();
        if (!read_value(result.value, 0)) {
            result.error = error_;
            return result;
        }
        skip_space();
        if (pos_ != src_.size()) {
            fail("unexpected text after the end of the document");
            result.error = error_;
            return result;
        }
        result.ok = true;
        return result;
    }

private:
    std::string_view src_;
    size_t pos_ = 0;
    int line_ = 1;
    std::string error_;

    bool fail(const char* what) {
        if (error_.empty()) error_ = "line " + std::to_string(line_) + ": " + what;
        return false;
    }

    void skip_space() {
        while (pos_ < src_.size()) {
            const char c = src_[pos_];
            if (c == '\n') {
                ++line_;
                ++pos_;
            } else if (c == ' ' || c == '\t' || c == '\r') {
                ++pos_;
            } else {
                break;
            }
        }
    }

    bool literal(std::string_view word) {
        if (src_.substr(pos_, word.size()) != word) return fail("unknown word");
        pos_ += word.size();
        return true;
    }

    bool read_value(Value& out, int depth) {
        if (depth > kMaxDepth) return fail("nested too deeply");
        if (pos_ >= src_.size()) return fail("unexpected end of the document");
        const char c = src_[pos_];
        if (c == '{') return read_object(out, depth);
        if (c == '[') return read_array(out, depth);
        if (c == '"') {
            std::string text;
            if (!read_string(text)) return false;
            out = Value::string(std::move(text));
            return true;
        }
        if (c == 't') {
            out = Value::from_bool(true);
            return literal("true");
        }
        if (c == 'f') {
            out = Value::from_bool(false);
            return literal("false");
        }
        if (c == 'n') {
            out = Value();
            return literal("null");
        }
        if (c == '-' || (c >= '0' && c <= '9')) return read_number(out);
        return fail("unexpected character");
    }

    bool read_object(Value& out, int depth) {
        out = Value::object();
        ++pos_;  // {
        skip_space();
        if (pos_ < src_.size() && src_[pos_] == '}') {
            ++pos_;
            return true;
        }
        for (;;) {
            skip_space();
            if (pos_ >= src_.size() || src_[pos_] != '"') return fail("expected a key in quotes");
            std::string key;
            if (!read_string(key)) return false;
            skip_space();
            if (pos_ >= src_.size() || src_[pos_] != ':') return fail("expected ':' after a key");
            ++pos_;
            skip_space();
            Value item;
            if (!read_value(item, depth + 1)) return false;
            out.set(std::move(key), std::move(item));
            skip_space();
            if (pos_ < src_.size() && src_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < src_.size() && src_[pos_] == '}') {
                ++pos_;
                return true;
            }
            return fail("expected ',' or '}' in an object");
        }
    }

    bool read_array(Value& out, int depth) {
        out = Value::array();
        ++pos_;  // [
        skip_space();
        if (pos_ < src_.size() && src_[pos_] == ']') {
            ++pos_;
            return true;
        }
        for (;;) {
            skip_space();
            Value item;
            if (!read_value(item, depth + 1)) return false;
            out.push(std::move(item));
            skip_space();
            if (pos_ < src_.size() && src_[pos_] == ',') {
                ++pos_;
                continue;
            }
            if (pos_ < src_.size() && src_[pos_] == ']') {
                ++pos_;
                return true;
            }
            return fail("expected ',' or ']' in a list");
        }
    }

    static void append_utf8(std::string& text, uint32_t code) {
        if (code < 0x80) {
            text.push_back(static_cast<char>(code));
        } else if (code < 0x800) {
            text.push_back(static_cast<char>(0xC0 | (code >> 6)));
            text.push_back(static_cast<char>(0x80 | (code & 0x3F)));
        } else if (code < 0x10000) {
            text.push_back(static_cast<char>(0xE0 | (code >> 12)));
            text.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
            text.push_back(static_cast<char>(0x80 | (code & 0x3F)));
        } else {
            text.push_back(static_cast<char>(0xF0 | (code >> 18)));
            text.push_back(static_cast<char>(0x80 | ((code >> 12) & 0x3F)));
            text.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
            text.push_back(static_cast<char>(0x80 | (code & 0x3F)));
        }
    }

    bool read_hex4(uint32_t& code) {
        if (pos_ + 4 > src_.size()) return fail("short \\u escape");
        code = 0;
        for (int i = 0; i < 4; ++i) {
            const char c = src_[pos_++];
            code <<= 4;
            if (c >= '0' && c <= '9') code |= static_cast<uint32_t>(c - '0');
            else if (c >= 'a' && c <= 'f') code |= static_cast<uint32_t>(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') code |= static_cast<uint32_t>(c - 'A' + 10);
            else return fail("bad \\u escape");
        }
        return true;
    }

    bool read_string(std::string& text) {
        ++pos_;  // opening quote
        while (pos_ < src_.size()) {
            const char c = src_[pos_++];
            if (c == '"') return true;
            if (c == '\n') return fail("line break inside a string");
            if (c != '\\') {
                text.push_back(c);
                continue;
            }
            if (pos_ >= src_.size()) break;
            const char esc = src_[pos_++];
            switch (esc) {
                case '"': text.push_back('"'); break;
                case '\\': text.push_back('\\'); break;
                case '/': text.push_back('/'); break;
                case 'b': text.push_back('\b'); break;
                case 'f': text.push_back('\f'); break;
                case 'n': text.push_back('\n'); break;
                case 'r': text.push_back('\r'); break;
                case 't': text.push_back('\t'); break;
                case 'u': {
                    uint32_t code = 0;
                    if (!read_hex4(code)) return false;
                    if (code >= 0xD800 && code <= 0xDBFF) {
                        uint32_t low = 0;
                        if (pos_ + 2 > src_.size() || src_[pos_] != '\\' || src_[pos_ + 1] != 'u') {
                            return fail("unpaired surrogate");
                        }
                        pos_ += 2;
                        if (!read_hex4(low) || low < 0xDC00 || low > 0xDFFF) return fail("unpaired surrogate");
                        code = 0x10000 + ((code - 0xD800) << 10) + (low - 0xDC00);
                    }
                    append_utf8(text, code);
                    break;
                }
                default: return fail("unknown escape in a string");
            }
        }
        return fail("string without a closing quote");
    }

    bool read_number(Value& out) {
        bool negative = false;
        if (src_[pos_] == '-') {
            negative = true;
            ++pos_;
        }
        uint64_t mantissa = 0;
        int exponent = 0;
        int digits = 0;
        bool any = false;
        while (pos_ < src_.size() && src_[pos_] >= '0' && src_[pos_] <= '9') {
            any = true;
            if (digits < 18) {
                mantissa = mantissa * 10 + static_cast<uint64_t>(src_[pos_] - '0');
                if (mantissa != 0) ++digits;
            } else {
                ++exponent;
            }
            ++pos_;
        }
        if (pos_ < src_.size() && src_[pos_] == '.') {
            ++pos_;
            bool fraction = false;
            while (pos_ < src_.size() && src_[pos_] >= '0' && src_[pos_] <= '9') {
                fraction = true;
                if (digits < 18) {
                    mantissa = mantissa * 10 + static_cast<uint64_t>(src_[pos_] - '0');
                    if (mantissa != 0) ++digits;
                    --exponent;
                }
                ++pos_;
            }
            if (!fraction) return fail("number without digits after '.'");
        }
        if (!any) return fail("bad number");
        if (pos_ < src_.size() && (src_[pos_] == 'e' || src_[pos_] == 'E')) {
            ++pos_;
            bool exp_negative = false;
            if (pos_ < src_.size() && (src_[pos_] == '+' || src_[pos_] == '-')) {
                exp_negative = src_[pos_] == '-';
                ++pos_;
            }
            int written = 0;
            bool exp_any = false;
            while (pos_ < src_.size() && src_[pos_] >= '0' && src_[pos_] <= '9') {
                exp_any = true;
                if (written < 10000) written = written * 10 + (src_[pos_] - '0');
                ++pos_;
            }
            if (!exp_any) return fail("bad exponent");
            exponent += exp_negative ? -written : written;
        }
        double amount = static_cast<double>(mantissa);
        if (exponent != 0) amount *= std::pow(10.0, static_cast<double>(exponent));
        out = Value::number(negative ? -amount : amount);
        return true;
    }
};

void write_string(std::string& out, const std::string& text) {
    out.push_back('"');
    for (const char c : text) {
        switch (c) {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buffer[8];
                    std::snprintf(buffer, sizeof buffer, "\\u%04x", static_cast<unsigned>(static_cast<unsigned char>(c)));
                    out += buffer;
                } else {
                    out.push_back(c);
                }
        }
    }
    out.push_back('"');
}

void write_value(std::string& out, const Value& value, int depth) {
    const std::string pad(static_cast<size_t>(depth + 1) * 2, ' ');
    const std::string pad_close(static_cast<size_t>(depth) * 2, ' ');
    switch (value.type()) {
        case Type::Null: out += "null"; break;
        case Type::Bool: out += value.as_bool() ? "true" : "false"; break;
        case Type::Number: out += format_number(value.as_number()); break;
        case Type::String: write_string(out, value.as_string()); break;
        case Type::Array: {
            if (value.items().empty()) {
                out += "[]";
                break;
            }
            bool simple = true;
            for (const Value& item : value.items()) {
                if (item.is_array() || item.is_object()) simple = false;
            }
            if (simple) {
                out.push_back('[');
                for (size_t i = 0; i < value.items().size(); ++i) {
                    if (i) out += ", ";
                    write_value(out, value.items()[i], depth + 1);
                }
                out.push_back(']');
                break;
            }
            out += "[\n";
            for (size_t i = 0; i < value.items().size(); ++i) {
                out += pad;
                write_value(out, value.items()[i], depth + 1);
                out += i + 1 < value.items().size() ? ",\n" : "\n";
            }
            out += pad_close + "]";
            break;
        }
        case Type::Object: {
            if (value.keys().empty()) {
                out += "{}";
                break;
            }
            out += "{\n";
            for (size_t i = 0; i < value.keys().size(); ++i) {
                out += pad;
                write_string(out, value.keys()[i]);
                out += ": ";
                write_value(out, value.items()[i], depth + 1);
                out += i + 1 < value.keys().size() ? ",\n" : "\n";
            }
            out += pad_close + "}";
            break;
        }
    }
}

}  // namespace

ParseResult parse(std::string_view text) {
    // Tolerate a UTF-8 byte order mark, which some Windows editors add.
    if (text.size() >= 3 && static_cast<unsigned char>(text[0]) == 0xEF &&
        static_cast<unsigned char>(text[1]) == 0xBB && static_cast<unsigned char>(text[2]) == 0xBF) {
        text.remove_prefix(3);
    }
    return Reader(text).run();
}

std::string write(const Value& value) {
    std::string out;
    write_value(out, value, 0);
    out.push_back('\n');
    return out;
}

std::string format_number(double amount) {
    if (!std::isfinite(amount)) return "0";
    const bool negative = amount < 0.0;
    const double magnitude = negative ? -amount : amount;
    const long long scaled = static_cast<long long>(std::llround(magnitude * 10000.0));
    const long long whole = scaled / 10000;
    long long fraction = scaled % 10000;
    std::string out;
    if (negative && scaled != 0) out.push_back('-');
    out += std::to_string(whole);
    if (fraction != 0) {
        char digits[5] = {'0', '0', '0', '0', '\0'};
        for (int i = 3; i >= 0; --i) {
            digits[i] = static_cast<char>('0' + fraction % 10);
            fraction /= 10;
        }
        int last = 3;
        while (last > 0 && digits[last] == '0') --last;
        out.push_back('.');
        out.append(digits, static_cast<size_t>(last + 1));
    }
    return out;
}

}  // namespace radici::character::json

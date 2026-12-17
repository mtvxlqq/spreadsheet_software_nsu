#pragma once

#include <cstddef>
#include <string>
#include <string_view>

namespace ss::core {

constexpr bool is_ascii_digit(char c) {
    return c >= '0' && c <= '9';
}

constexpr bool is_ascii_letter(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

constexpr bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

std::string to_upper_ascii(std::string_view text);
std::string to_lower_ascii(std::string_view text);

std::string_view trim_spaces(std::string_view text);

std::size_t utf8_char_length(unsigned char lead);

constexpr bool is_utf8_continuation(char c) {
    return (static_cast<unsigned char>(c) >> 6) == 0b10;
}

}

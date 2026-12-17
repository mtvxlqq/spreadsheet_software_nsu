#include "core/lexer.hpp"

#include <algorithm>
#include <array>
#include <string>

#include "core/address.hpp"
#include "core/errors.hpp"
#include "core/text.hpp"

namespace ss::core {

namespace {

bool starts_with_russian_letter(std::string_view text) {
    const auto letter = text.substr(0, 2);
    return letter.size() == 2 && is_utf8_continuation(letter[1]) &&
           ((letter >= "А" && letter <= "я") || letter == "Ё" || letter == "ё");
}

bool is_word_start(char c) {
    return is_ascii_letter(c) || c == '_' || c == '$';
}

bool is_word_char(char c) {
    return is_word_start(c) || is_ascii_digit(c);
}

constexpr std::string_view ref_error = "#REF!";

struct OperatorSpelling {
    std::string_view text;
    TokenType type;
};

constexpr std::array<OperatorSpelling, 14> operator_spellings{{
    {.text = "<=", .type = TokenType::LessEqual},
    {.text = "<>", .type = TokenType::NotEqual},
    {.text = ">=", .type = TokenType::GreaterEqual},
    {.text = "+", .type = TokenType::Plus},
    {.text = "-", .type = TokenType::Minus},
    {.text = "*", .type = TokenType::Star},
    {.text = "/", .type = TokenType::Slash},
    {.text = "=", .type = TokenType::Equal},
    {.text = "<", .type = TokenType::Less},
    {.text = ">", .type = TokenType::Greater},
    {.text = "(", .type = TokenType::LParen},
    {.text = ")", .type = TokenType::RParen},
    {.text = ",", .type = TokenType::Comma},
    {.text = ":", .type = TokenType::Colon},
}};

std::string utf8_char_at(std::string_view text, std::size_t pos) {
    const std::size_t length = utf8_char_length(static_cast<unsigned char>(text[pos]));
    return std::string(text.substr(pos, std::max<std::size_t>(length, 1)));
}

}

Lexer::Lexer(std::string_view text) : text_(text) {}

Token Lexer::next() {
    skip_spaces();
    const char c = peek();
    if (pos_ >= text_.size()) {
        return Token{.type = TokenType::End, .text = "", .pos = pos_};
    }
    if (is_ascii_digit(c) || (c == '.' && is_ascii_digit(peek(1)))) {
        return read_number();
    }
    if (c == '"') {
        return read_string();
    }
    if (is_word_start(c) || starts_with_russian_letter(text_.substr(pos_))) {
        return read_word();
    }
    if (to_upper_ascii(text_.substr(pos_, ref_error.size())) == ref_error) {
        const std::size_t start = pos_;
        pos_ += ref_error.size();
        return Token{.type = TokenType::RefError, .text = std::string(ref_error), .pos = start};
    }
    return read_operator();
}

char Lexer::peek(std::size_t offset) const {
    const std::size_t index = pos_ + offset;
    return index < text_.size() ? text_[index] : '\0';
}

void Lexer::skip_spaces() {
    while (pos_ < text_.size() && is_space(text_[pos_])) {
        ++pos_;
    }
}

void Lexer::skip_digits() {
    while (is_ascii_digit(peek())) {
        ++pos_;
    }
}

Token Lexer::read_number() {
    const std::size_t start = pos_;
    skip_digits();
    if (peek() == '.') {
        ++pos_;
        skip_digits();
    }
    if (peek() == 'e' || peek() == 'E') {
        ++pos_;
        if (peek() == '+' || peek() == '-') {
            ++pos_;
        }
        if (!is_ascii_digit(peek())) {
            throw ParseError("после 'e' в числе должны идти цифры", start);
        }
        skip_digits();
    }
    return Token{.type = TokenType::Number,
                 .text = std::string(text_.substr(start, pos_ - start)),
                 .pos = start};
}

Token Lexer::read_string() {
    const std::size_t start = pos_;
    ++pos_;
    std::string value;
    while (pos_ < text_.size()) {
        const char c = text_[pos_++];
        if (c != '"') {
            value += c;
        } else if (peek() == '"') {
            value += '"';
            ++pos_;
        } else {
            return Token{.type = TokenType::String, .text = value, .pos = start};
        }
    }
    throw ParseError("строка не закрыта кавычкой", start);
}

Token Lexer::read_word() {
    const std::size_t start = pos_;
    bool has_russian = false;
    while (pos_ < text_.size()) {
        if (is_word_char(peek())) {
            ++pos_;
        } else if (starts_with_russian_letter(text_.substr(pos_))) {
            has_russian = true;
            pos_ += 2;
        } else {
            break;
        }
    }
    std::string word(text_.substr(start, pos_ - start));
    if (has_russian && word.find_first_of("$0123456789") != std::string::npos) {
        throw ParseError("в ссылке '" + word + "' используйте латинские буквы", start);
    }
    const bool is_ref = peek() != '(' && CellRef::try_parse(word).has_value();
    return Token{
        .type = is_ref ? TokenType::Ref : TokenType::Ident, .text = std::move(word), .pos = start};
}

Token Lexer::read_operator() {
    const std::string_view rest = text_.substr(pos_);
    for (const OperatorSpelling& op : operator_spellings) {
        if (rest.starts_with(op.text)) {
            const std::size_t start = pos_;
            pos_ += op.text.size();
            return Token{.type = op.type, .text = std::string(op.text), .pos = start};
        }
    }

    const std::string symbol = utf8_char_at(text_, pos_);
    throw ParseError("неожиданный символ '" + symbol + "'", pos_);
}

}

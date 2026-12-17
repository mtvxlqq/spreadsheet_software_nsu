#pragma once

#include <cstddef>
#include <string>

namespace ss::core {

enum class TokenType {
    Number,
    String,
    Ref,
    RefError,
    Ident,
    Plus,
    Minus,
    Star,
    Slash,
    Equal,
    NotEqual,
    Less,
    LessEqual,
    Greater,
    GreaterEqual,
    LParen,
    RParen,
    Comma,
    Colon,
    End,
};

struct Token {
    TokenType type = TokenType::End;
    std::string text;
    std::size_t pos = 0;

    bool operator==(const Token&) const = default;
};

}

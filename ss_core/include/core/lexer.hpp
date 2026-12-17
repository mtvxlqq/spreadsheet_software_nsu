#pragma once

#include <cstddef>
#include <string_view>

#include "core/token.hpp"

namespace ss::core {

class Lexer {
public:
    explicit Lexer(std::string_view text);

    Token next();

private:
    char peek(std::size_t offset = 0) const;
    void skip_spaces();
    void skip_digits();
    Token read_number();
    Token read_string();
    Token read_word();
    Token read_operator();

    std::string_view text_;
    std::size_t pos_ = 0;
};

}

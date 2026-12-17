#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include "core/expr.hpp"
#include "core/lexer.hpp"
#include "core/token.hpp"

namespace ss::core {

class FunctionProvider;

class Parser {
public:
    static ExprPtr parse(std::string_view formula, const FunctionProvider& functions);

    static constexpr std::size_t max_length = 8192;
    static constexpr int max_depth = 100;

private:
    Parser(std::string_view formula, const FunctionProvider& functions);

    ExprPtr parse_formula();
    ExprPtr parse_comparison();
    ExprPtr parse_additive();
    ExprPtr parse_multiplicative();
    ExprPtr parse_unary();
    ExprPtr parse_primary();
    ExprPtr parse_number();
    ExprPtr parse_reference();
    ExprPtr parse_word();

    Token advance();
    Token expect(TokenType type, const std::string& what);
    [[noreturn]] void fail(const std::string& expected) const;

    Lexer lexer_;
    const FunctionProvider& functions_;
    Token current_;
    int depth_ = 0;
};

}

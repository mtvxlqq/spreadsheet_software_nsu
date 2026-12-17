#pragma once

#include <optional>
#include <string>
#include <string_view>

#include <gtest/gtest.h>

#include "core/builtins.hpp"
#include "core/evaluator.hpp"
#include "core/function_registry.hpp"
#include "core/parser.hpp"
#include "core/value.hpp"
#include "support/fake_eval_context.hpp"

namespace ss::test {

class FormulaTest : public ::testing::Test {
protected:
    FormulaTest() {
        core::register_builtins(functions);
    }

    core::ValuePtr evaluate(std::string_view formula) {
        return core::Evaluator::evaluate_formula(*core::Parser::parse(formula, functions), sheet);
    }

    std::string eval(std::string_view formula) {
        return evaluate(formula)->to_text();
    }

    std::optional<double> number(std::string_view formula) {
        return evaluate(formula)->as_number();
    }

    core::FunctionRegistry functions;
    FakeEvalContext sheet;
};

}

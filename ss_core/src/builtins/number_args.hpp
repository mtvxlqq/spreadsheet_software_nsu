#pragma once

#include <span>
#include <vector>

#include "core/value.hpp"

namespace ss::core {

class EvalContext;
class Expr;

struct NumberArgs {
    std::vector<double> numbers;
    ValuePtr error;
};

NumberArgs collect_numbers(std::span<const Expr* const> args, EvalContext& context);

}

#pragma once

#include <string>

#include "core/expr.hpp"
#include "core/value.hpp"

namespace ss::core {

struct Cell {
    std::string raw;
    ExprPtr formula;
    ValuePtr value;
};

}

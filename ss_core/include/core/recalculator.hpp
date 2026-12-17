#pragma once

#include <vector>

#include "core/address.hpp"

namespace ss::core {

class EvalContext;
class Sheet;
struct RecalcPlan;

class Recalculator {
public:
    static std::vector<CellAddress> run(const RecalcPlan& plan, Sheet& sheet,
                                        EvalContext& context);
};

}

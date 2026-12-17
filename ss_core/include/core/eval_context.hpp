#pragma once

#include <vector>

#include "core/address.hpp"
#include "core/value.hpp"

namespace ss::core {

class Expr;

struct ArgValues {
    std::vector<ValuePtr> values;
    // Текст из диапазона SUM пропускает, а отдельный текстовый аргумент считает ошибкой.
    bool from_range = false;
};

class EvalContext {
public:
    virtual ~EvalContext() = default;
    EvalContext(const EvalContext&) = delete;
    EvalContext& operator=(const EvalContext&) = delete;
    EvalContext(EvalContext&&) = delete;
    EvalContext& operator=(EvalContext&&) = delete;

    virtual ValuePtr value_at(CellAddress address) const = 0;

    virtual ValuePtr evaluate(const Expr& expr) = 0;

    virtual ArgValues evaluate_flat(const Expr& expr) = 0;

protected:
    EvalContext() = default;
};

}

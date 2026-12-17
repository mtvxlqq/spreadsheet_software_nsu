#pragma once

#include <memory>
#include <span>
#include <string_view>

#include "core/value.hpp"

namespace ss::core {

class EvalContext;
class Expr;

class Function {
public:
    virtual ~Function() = default;
    Function(const Function&) = delete;
    Function& operator=(const Function&) = delete;
    Function(Function&&) = delete;
    Function& operator=(Function&&) = delete;

    virtual std::string_view name() const = 0;

    // Передаём выражения без вычисления: IF должен выбрать ветку, прежде чем считать её.
    virtual ValuePtr call(std::span<const Expr* const> args, EvalContext& context) const = 0;

protected:
    Function() = default;
};

class FunctionProvider {
public:
    virtual ~FunctionProvider() = default;
    FunctionProvider(const FunctionProvider&) = delete;
    FunctionProvider& operator=(const FunctionProvider&) = delete;
    FunctionProvider(FunctionProvider&&) = delete;
    FunctionProvider& operator=(FunctionProvider&&) = delete;

    virtual std::shared_ptr<const Function> create(std::string_view name) const = 0;

protected:
    FunctionProvider() = default;
};

}

#pragma once

#include <cstddef>
#include <set>

#include "core/address.hpp"
#include "core/expr_visitor.hpp"

namespace ss::core {

class Expr;

inline constexpr std::size_t max_formula_refs = 200'000;

class RefCollector final : public ExprVisitor {
public:
    static std::set<CellAddress> collect(const Expr& expr);

    void visit(const NumberLit& node) override;
    void visit(const StringLit& node) override;
    void visit(const ErrorLit& node) override;
    void visit(const RefExpr& node) override;
    void visit(const RangeExpr& node) override;
    void visit(const UnaryExpr& node) override;
    void visit(const BinaryExpr& node) override;
    void visit(const FunctionCallExpr& node) override;

private:
    RefCollector() = default;

    std::set<CellAddress> refs_;
};

}

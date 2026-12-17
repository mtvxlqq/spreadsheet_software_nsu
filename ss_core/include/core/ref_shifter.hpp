#pragma once

#include "core/expr.hpp"
#include "core/expr_visitor.hpp"

namespace ss::core {

class RefMapping;

class RefShifter final : public ExprVisitor {
public:
    static ExprPtr shift(const Expr& expr, const RefMapping& mapping);

    static ExprPtr shift_if_changed(const Expr& expr, const RefMapping& mapping);

    void visit(const NumberLit& node) override;
    void visit(const StringLit& node) override;
    void visit(const ErrorLit& node) override;
    void visit(const RefExpr& node) override;
    void visit(const RangeExpr& node) override;
    void visit(const UnaryExpr& node) override;
    void visit(const BinaryExpr& node) override;
    void visit(const FunctionCallExpr& node) override;

private:
    explicit RefShifter(const RefMapping& mapping) : mapping_(mapping) {}

    ExprPtr shift_child(const Expr& child);

    const RefMapping& mapping_;
    ExprPtr result_;
    bool changed_ = false;
};

}

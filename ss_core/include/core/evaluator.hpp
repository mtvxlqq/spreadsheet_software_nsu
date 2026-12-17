#pragma once

#include "core/eval_context.hpp"
#include "core/expr_visitor.hpp"
#include "core/value.hpp"

namespace ss::core {

class Expr;

class Evaluator final : public ExprVisitor {
public:
    static ValuePtr evaluate(const Expr& expr, EvalContext& context);
    static ArgValues evaluate_flat(const Expr& expr, EvalContext& context);

    static ValuePtr evaluate_formula(const Expr& expr, EvalContext& context);

    void visit(const NumberLit& node) override;
    void visit(const StringLit& node) override;
    void visit(const ErrorLit& node) override;
    void visit(const RefExpr& node) override;
    void visit(const RangeExpr& node) override;
    void visit(const UnaryExpr& node) override;
    void visit(const BinaryExpr& node) override;
    void visit(const FunctionCallExpr& node) override;

private:
    Evaluator(EvalContext& context, bool flatten) : context_(context), flatten_(flatten) {}

    void set_result(ValuePtr value);

    EvalContext& context_;
    bool flatten_;
    ArgValues result_;
};

}

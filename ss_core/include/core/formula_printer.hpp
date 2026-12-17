#pragma once

#include <string>

#include "core/expr_visitor.hpp"

namespace ss::core {

class Expr;

class FormulaPrinter final : public ExprVisitor {
public:
    static std::string print(const Expr& expr);

    void visit(const NumberLit& node) override;
    void visit(const StringLit& node) override;
    void visit(const ErrorLit& node) override;
    void visit(const RefExpr& node) override;
    void visit(const RangeExpr& node) override;
    void visit(const UnaryExpr& node) override;
    void visit(const BinaryExpr& node) override;
    void visit(const FunctionCallExpr& node) override;

private:
    FormulaPrinter() = default;

    static std::string print_operand(const Expr& operand, int min_precedence);

    std::string text_;
    int precedence_ = 0;
};

}

#pragma once

#include <string>

#include "app/action.hpp"

namespace ss::app {


class MoveAction final : public Action {
public:
    MoveAction(std::string name, std::string description, int d_row, int d_col);

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;

    bool keeps_selection() const override {
        return true;
    }

private:
    std::string name_;
    std::string description_;
    int d_row_;
    int d_col_;
};

class PageAction final : public Action {
public:
    PageAction(std::string name, std::string description, int direction);

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;

    bool keeps_selection() const override {
        return true;
    }

private:
    std::string name_;
    std::string description_;
    int direction_;
};

class GoHomeAction final : public Action {
public:
    GoHomeAction() = default;

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;

    bool keeps_selection() const override {
        return true;
    }
};

class GoTopAction final : public Action {
public:
    GoTopAction() = default;

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;

    bool keeps_selection() const override {
        return true;
    }
};

}

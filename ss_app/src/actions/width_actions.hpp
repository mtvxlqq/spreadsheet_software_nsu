#pragma once

#include <string>

#include "app/action.hpp"

namespace ss::app {

class ColumnWidthStepAction final : public Action {
public:
    ColumnWidthStepAction(std::string name, std::string description, int delta);

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;

    bool keeps_selection() const override {
        return true;
    }

private:
    std::string name_;
    std::string description_;
    int delta_;
};

class WidthAction final : public Action {
public:
    WidthAction() = default;

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;
};

}

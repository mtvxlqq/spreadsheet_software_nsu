#pragma once

#include "app/action.hpp"

namespace ss::app {

class QuitAction final : public Action {
public:
    QuitAction() = default;

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;
};

class ForceQuitAction final : public Action {
public:
    ForceQuitAction() = default;

    std::string_view name() const override;
    std::string_view description() const override;
    void execute(Session& session, std::span<const std::string> args) const override;
};

}

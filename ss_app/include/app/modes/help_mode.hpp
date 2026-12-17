#pragma once

#include <string>
#include <vector>

#include "app/mode.hpp"

namespace ss::app {

class ActionRegistry;
class Keymap;

class HelpMode final : public Mode {
public:
    HelpMode() = default;

    std::string_view name() const override;
    void handle_key(Session& session, std::string_view key) const override;

    bool shows_help() const override {
        return true;
    }

    static std::vector<std::string> lines(const ActionRegistry& actions, const Keymap& keymap);
};

}

#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "app/mode.hpp"

namespace ss::app {

class CommandMode final : public Mode {
public:
    CommandMode() = default;

    std::string_view name() const override;
    void handle_key(Session& session, std::string_view key) const override;

    bool uses_command_line() const override {
        return true;
    }

    bool keeps_selection() const override {
        return true;
    }

    static std::vector<std::string> split_words(std::string_view line);
};

}

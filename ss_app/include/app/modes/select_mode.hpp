#pragma once

#include "app/mode.hpp"

namespace ss::app {

class SelectMode final : public Mode {
public:
    SelectMode() = default;

    std::string_view name() const override;
    void handle_key(Session& session, std::string_view key) const override;

    bool keeps_selection() const override {
        return true;
    }
};

}

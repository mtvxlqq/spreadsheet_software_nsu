#pragma once

#include "app/mode.hpp"

namespace ss::app {

class EditMode final : public Mode {
public:
    EditMode() = default;

    std::string_view name() const override;
    void handle_key(Session& session, std::string_view key) const override;

    bool edits_cell() const override {
        return true;
    }
};

}

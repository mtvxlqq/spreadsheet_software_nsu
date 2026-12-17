#pragma once

#include "app/mode.hpp"

namespace ss::app {

class NormalMode final : public Mode {
public:
    NormalMode() = default;

    std::string_view name() const override;
    void handle_key(Session& session, std::string_view key) const override;
};

}

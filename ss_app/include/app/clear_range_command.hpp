#pragma once

#include "app/planned_command.hpp"
#include "core/address.hpp"

namespace ss::app {

class ClearRangeCommand final : public PlannedCommand {
public:
    explicit ClearRangeCommand(ss::core::Range range);

private:
    ss::core::DocumentEdit plan(const ss::core::Spreadsheet& document) const override;

    ss::core::Range range_;
};

}

#pragma once

#include "app/planned_command.hpp"

namespace ss::app {

class SetColumnWidthCommand final : public PlannedCommand {
public:
    SetColumnWidthCommand(int first_col, int last_col, int width);

private:
    ss::core::DocumentEdit plan(const ss::core::Spreadsheet& document) const override;

    int first_col_;
    int last_col_;
    int width_;
};

}

#pragma once

#include <cstddef>
#include <functional>

#include "app/planned_command.hpp"
#include "core/address.hpp"
#include "core/cell_style.hpp"

namespace ss::app {

class SetStyleCommand final : public PlannedCommand {
public:
    using Change = std::function<void(ss::core::CellStyle&)>;

    static constexpr std::size_t max_cells = 100'000;

    SetStyleCommand(ss::core::Range range, Change change);

private:
    ss::core::DocumentEdit plan(const ss::core::Spreadsheet& document) const override;

    ss::core::Range range_;
    Change change_;
};

}

#pragma once

#include <optional>
#include <string>
#include <vector>

#include "core/address.hpp"
#include "core/cell_style.hpp"
#include "core/column_widths.hpp"

namespace ss::core {

struct CellContent {
    std::string raw;
    CellStyle style;

    bool operator==(const CellContent&) const = default;
};

struct CellChange {
    CellAddress address;
    CellContent before;
    CellContent after;
};

// Храним содержимое до и после правки. Это позволяет вернуть даже удалённые строки.
struct DocumentEdit {
    std::vector<CellChange> cells;
    std::optional<ColumnWidths> widths_before;
    std::optional<ColumnWidths> widths_after;

    DocumentEdit inverse() const;
};

}

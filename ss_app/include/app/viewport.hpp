#pragma once

#include "core/address.hpp"
#include "core/column_widths.hpp"

namespace ss::app {

class Viewport {
public:
    int first_row() const {
        return first_row_;
    }

    int first_col() const {
        return first_col_;
    }

    int visible_rows() const {
        return visible_rows_;
    }

    int width() const {
        return width_;
    }

    int visible_cols(const ss::core::ColumnWidths& widths) const;

    void resize(int visible_rows, int width);
    void ensure_visible(ss::core::CellAddress cell, const ss::core::ColumnWidths& widths);
    bool contains(ss::core::CellAddress cell, const ss::core::ColumnWidths& widths) const;

private:
    int leftmost_for(int last, const ss::core::ColumnWidths& widths) const;

    int first_row_ = 0;
    int first_col_ = 0;
    int visible_rows_ = 1;
    int width_ = 1;
};

}

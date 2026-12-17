#pragma once

#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "core/address.hpp"
#include "core/cell_style.hpp"
#include "core/column_widths.hpp"
#include "core/value.hpp"

namespace ss::core {

class CellSink {
public:
    virtual ~CellSink() = default;
    CellSink(const CellSink&) = delete;
    CellSink& operator=(const CellSink&) = delete;
    CellSink(CellSink&&) = delete;
    CellSink& operator=(CellSink&&) = delete;

    virtual void set_input(CellAddress address, std::string_view raw) = 0;
    virtual void clear(CellAddress address) = 0;
    virtual void set_style(CellAddress address, CellStyle style) = 0;
    virtual void set_column_width(int col, int width) = 0;

protected:
    CellSink() = default;
};

class CellSource {
public:
    virtual ~CellSource() = default;
    CellSource(const CellSource&) = delete;
    CellSource& operator=(const CellSource&) = delete;
    CellSource(CellSource&&) = delete;
    CellSource& operator=(CellSource&&) = delete;

    virtual std::optional<Range> used_range() const = 0;
    virtual std::string raw(CellAddress address) const = 0;
    virtual ValuePtr value(CellAddress address) const = 0;
    virtual void for_each_cell(const std::function<void(CellAddress)>& fn) const = 0;
    virtual void for_each_style(
        const std::function<void(CellAddress, const CellStyle&)>& fn) const = 0;
    virtual const ColumnWidths& column_widths() const = 0;

protected:
    CellSource() = default;
};

}

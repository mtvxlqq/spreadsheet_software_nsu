#pragma once

#include <cstddef>
#include <functional>
#include <optional>
#include <unordered_map>

#include "core/address.hpp"
#include "core/cell.hpp"
#include "core/value.hpp"

namespace ss::core {

class Sheet {
public:
    const Cell* get(CellAddress address) const;

    void set(CellAddress address, Cell cell);
    void remove(CellAddress address) noexcept;

    void set_value(CellAddress address, ValuePtr value) noexcept;

    std::size_t size() const {
        return cells_.size();
    }

    std::optional<Range> used_range() const;

    void for_each(const std::function<void(CellAddress, const Cell&)>& fn) const;

private:
    std::unordered_map<CellAddress, Cell> cells_;
};

}

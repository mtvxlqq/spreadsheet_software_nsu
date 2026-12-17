#pragma once

#include <functional>
#include <unordered_map>

#include "core/address.hpp"
#include "core/cell_style.hpp"

namespace ss::core {

class StyleTable final {
public:
    const CellStyle& get(CellAddress address) const;
    void set(CellAddress address, CellStyle style);

    void for_each(const std::function<void(CellAddress, const CellStyle&)>& fn) const;

private:
    std::unordered_map<CellAddress, CellStyle> styles_;
};

}

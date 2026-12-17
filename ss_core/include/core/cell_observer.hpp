#pragma once

#include <span>

#include "core/address.hpp"

namespace ss::core {

class CellObserver {
public:
    virtual ~CellObserver() = default;
    CellObserver(const CellObserver&) = delete;
    CellObserver& operator=(const CellObserver&) = delete;
    CellObserver(CellObserver&&) = delete;
    CellObserver& operator=(CellObserver&&) = delete;

    virtual void on_cells_changed(std::span<const CellAddress> cells) = 0;

protected:
    CellObserver() = default;
};

}

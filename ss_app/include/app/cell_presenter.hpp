#pragma once

#include <string>

#include "core/address.hpp"
#include "core/cell_style.hpp"

namespace ss::core {
class NumberFormatRegistry;
class Spreadsheet;
}

namespace ss::app {

using Align = ss::core::Align;

struct CellView {
    std::string text;
    Align align = Align::Left;
    bool is_number = false;
};

class CellPresenter final {
public:
    static CellView present(const ss::core::Spreadsheet& document, ss::core::CellAddress address,
                            const ss::core::NumberFormatRegistry& formats);
};

}

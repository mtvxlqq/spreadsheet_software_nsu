#pragma once

#include <cstddef>
#include <string>
#include <string_view>

#include "app/cell_presenter.hpp"

namespace ss::tui {

enum class Overflow {
    Cut,
    Hashes,
};

std::string fit_cell(std::string_view text, int width, ss::app::Align align,
                     Overflow overflow = Overflow::Cut);

struct CaretWindow {
    std::string before;
    std::string at;
    std::string after;
};

CaretWindow caret_window(std::string_view text, std::size_t caret, int width);

}

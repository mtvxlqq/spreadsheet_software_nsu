#pragma once

#include <vector>

#include "core/address.hpp"
#include "core/document_edit.hpp"

namespace ss::app {

struct Clipboard {
    struct Item {
        ss::core::CellAddress address;
        ss::core::CellContent content;
    };

    ss::core::Range source;
    std::vector<Item> items;
};

}

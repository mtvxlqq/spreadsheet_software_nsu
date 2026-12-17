#pragma once

#include <optional>
#include <string>

namespace ss::core {

enum class Align { Left, Right, Center };

struct CellStyle {
    std::string format;
    std::optional<Align> align;

    bool operator==(const CellStyle&) const = default;
};

}

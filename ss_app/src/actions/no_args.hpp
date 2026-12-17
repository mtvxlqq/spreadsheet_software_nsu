#pragma once

#include <span>
#include <string>
#include <string_view>

#include "app/errors.hpp"

namespace ss::app {

inline void expect_no_args(std::string_view name, std::span<const std::string> args) {
    if (!args.empty()) {
        throw CommandError("команда " + std::string(name) + " не принимает аргументов");
    }
}

}

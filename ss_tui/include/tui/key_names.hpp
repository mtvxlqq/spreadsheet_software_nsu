#pragma once

#include <optional>
#include <string>

#include <ftxui/component/event.hpp>

namespace ss::tui {

std::optional<std::string> key_name(const ftxui::Event& event);

}

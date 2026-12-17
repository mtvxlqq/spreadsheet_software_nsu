#pragma once

#include <ftxui/dom/elements.hpp>

#include "app/session_view.hpp"

namespace ss::tui {

ftxui::Element render_screen(const ss::app::SessionView& view, int width);

}

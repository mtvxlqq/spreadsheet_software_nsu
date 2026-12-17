#pragma once

namespace ss::tui {

inline constexpr int row_header_width = 6;
inline constexpr int service_rows = 3;

struct ScreenLayout {
    int visible_rows = 1;
    int grid_width = 1;

    bool operator==(const ScreenLayout&) const = default;
};

ScreenLayout compute_layout(int width, int height);

}

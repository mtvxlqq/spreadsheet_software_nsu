#pragma once

#include <map>

namespace ss::core {

inline constexpr int default_column_width = 10;
inline constexpr int min_column_width = 3;
inline constexpr int max_column_width = 60;

class ColumnWidths final {
public:
    int get(int col) const;
    void set(int col, int width);

    const std::map<int, int>& custom() const {
        return widths_;
    }

    bool operator==(const ColumnWidths&) const = default;

private:
    std::map<int, int> widths_;
};

}

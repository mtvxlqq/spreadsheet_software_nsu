#pragma once

#include <compare>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

namespace ss::core {

inline constexpr int max_rows = 65536;
inline constexpr int max_cols = 702;

std::string column_name(int col);

// Внутри программы строки и столбцы считаются с нуля: A1 — это {0, 0}.
struct CellAddress {
    int row = 0;
    int col = 0;

    static CellAddress parse(std::string_view text);

    bool is_valid() const;
    void check_valid() const;
    std::string to_string() const;

    auto operator<=>(const CellAddress&) const = default;
};

struct CellRef {
    CellAddress addr;
    bool abs_row = false;
    bool abs_col = false;

    static std::optional<CellRef> try_parse(std::string_view text);

    std::string to_string() const;

    bool operator==(const CellRef&) const = default;
};

class Range {
public:
    Range(CellAddress corner1, CellAddress corner2);

    CellAddress from() const {
        return from_;
    }

    CellAddress to() const {
        return to_;
    }

    bool contains(CellAddress address) const;
    std::size_t size() const;
    void for_each(const std::function<void(CellAddress)>& fn) const;
    std::string to_string() const;

    bool operator==(const Range&) const = default;

private:
    CellAddress from_;
    CellAddress to_;
};

}

template <>
struct std::hash<ss::core::CellAddress> {
    std::size_t operator()(const ss::core::CellAddress& address) const noexcept {
        const std::uint64_t row = static_cast<std::uint32_t>(address.row);
        const std::uint64_t col = static_cast<std::uint32_t>(address.col);
        return std::hash<std::uint64_t>{}((row << 32) | col);
    }
};

#pragma once

#include <chrono>
#include <optional>
#include <string>
#include <string_view>

namespace ss::core {

using Date = std::chrono::sys_days;

inline constexpr int min_year = 1;
inline constexpr int max_year = 9999;

std::optional<Date> date_from_parts(int year, int month, int day);

std::optional<Date> parse_date(std::string_view text);

std::string format_date(Date date);

std::optional<Date> shift_date(Date date, long long days);

}

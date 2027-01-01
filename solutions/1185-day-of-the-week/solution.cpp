#include <array>
#include <cstddef>
#include <string>
#include <string_view>

namespace {

constexpr std::array<int, 12> month_days{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
constexpr std::array<std::string_view, 7> weekday_names{
    "Sunday",
    "Monday",
    "Tuesday",
    "Wednesday",
    "Thursday",
    "Friday",
    "Saturday",
};
constexpr int first_supported_year = 1971;
constexpr int friday_weekday_index = 5;
constexpr int days_per_common_year = 365;
constexpr int days_per_leap_year = 366;
constexpr int february = 2;
constexpr int leap_years_cycle = 4;
constexpr int skipped_leap_years_cycle = 100;
constexpr int full_leap_years_cycle = 400;

auto is_leap_year(const int year) -> bool {
    const bool divisible_by_cycle = year % leap_years_cycle == 0;
    const bool century_year = year % skipped_leap_years_cycle == 0;
    const bool divisible_by_full_cycle = year % full_leap_years_cycle == 0;
    return divisible_by_cycle && (!century_year || divisible_by_full_cycle);
}

}  // namespace

class Solution {
public:
    auto dayOfTheWeek(int day, int month, int year) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter names/order
        int elapsed_days = day - 1;
        for (int current_month = 1; current_month < month; ++current_month) {
            elapsed_days += month_days.at(static_cast<std::size_t>(current_month - 1));
            if (current_month == february && is_leap_year(year)) {
                ++elapsed_days;
            }
        }

        for (int current_year = first_supported_year; current_year < year; ++current_year) {
            elapsed_days += is_leap_year(current_year) ? days_per_leap_year : days_per_common_year;
        }

        const auto weekday_index = static_cast<std::size_t>(
            (elapsed_days + friday_weekday_index) % static_cast<int>(weekday_names.size()));
        return std::string(weekday_names.at(weekday_index));
    }
};

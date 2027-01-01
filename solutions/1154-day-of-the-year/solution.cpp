#include <array>
#include <cstddef>
#include <string>

class Solution {
public:
    auto dayOfYear(std::string date) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::array<int, 12> kDaysPerMonth{31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        const int year = std::stoi(date.substr(0, 4));
        const int month = std::stoi(date.substr(5, 2));
        const int day = std::stoi(date.substr(8, 2));

        int total_days = day;
        for (int index = 0; index < month - 1; ++index) {
            total_days += kDaysPerMonth.at(static_cast<std::size_t>(index));
        }
        if (month > 2 && is_leap_year(year)) {
            ++total_days;
        }

        return total_days;
    }

private:
    static auto is_leap_year(int year) -> bool {
        const bool divisible_by_four = year % 4 == 0;
        const bool century_year = year % 100 == 0;
        const bool divisible_by_four_hundred = year % 400 == 0;

        return (divisible_by_four && !century_year) || divisible_by_four_hundred;
    }
};

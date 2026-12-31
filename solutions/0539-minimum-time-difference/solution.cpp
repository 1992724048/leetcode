#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr int minutes_per_hour = 60;
constexpr int hours_per_day = 24;
constexpr int minutes_per_day = minutes_per_hour * hours_per_day;
constexpr std::size_t hour_slice_length = 2;
constexpr std::size_t minute_slice_start = 3;
constexpr std::size_t minute_slice_length = 2;

auto parse_minutes(const std::string& time_point) -> int {
    const int hour = std::stoi(time_point.substr(0, hour_slice_length));
    const int minute = std::stoi(time_point.substr(minute_slice_start, minute_slice_length));

    return (hour * minutes_per_hour) + minute;
}

}  // namespace

class Solution {
public:
    auto findMinDifference(std::vector<std::string>& time_points) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> minutes;
        minutes.reserve(time_points.size());
        for (const std::string& time_point : time_points) {
            minutes.push_back(parse_minutes(time_point));
        }

        std::ranges::sort(minutes);

        int min_diff = (minutes.front() + minutes_per_day) - minutes.back();
        for (std::size_t index = 1; index < minutes.size(); ++index) {
            min_diff = std::min(min_diff, minutes.at(index) - minutes.at(index - 1));
        }

        return min_diff;
    }
};

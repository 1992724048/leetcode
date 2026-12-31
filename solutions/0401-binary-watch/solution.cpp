#include <bit>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr int hour_limit = 12;
constexpr int minute_limit = 60;
constexpr int single_digit_minute_limit = 10;

auto count_leds(int value) -> int {
    return std::popcount(static_cast<unsigned int>(value));
}

}  // namespace

class Solution {
public:
    auto readBinaryWatch(int turnedOn) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> times;

        for (int hour = 0; hour < hour_limit; ++hour) {
            for (int minute = 0; minute < minute_limit; ++minute) {
                if (count_leds(hour) + count_leds(minute) != turnedOn) {
                    continue;
                }

                std::string time = std::to_string(hour) + ":";
                if (minute < single_digit_minute_limit) {
                    time += '0';
                }
                time += std::to_string(minute);
                times.push_back(std::move(time));
            }
        }

        return times;
    }
};

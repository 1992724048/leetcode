#include <algorithm>
#include <array>
#include <string>
#include <vector>

namespace {

constexpr int digit_count = 4;
constexpr int decimal_base = 10;
constexpr int hour_limit = 24;
constexpr int minute_limit = 60;
constexpr std::size_t time_string_length = 5;

auto make_time_string(const std::array<int, digit_count>& digits) -> std::string {
    std::string time;
    time.reserve(time_string_length);
    time.push_back(static_cast<char>('0' + digits[0]));
    time.push_back(static_cast<char>('0' + digits[1]));
    time.push_back(':');
    time.push_back(static_cast<char>('0' + digits[2]));
    time.push_back(static_cast<char>('0' + digits[3]));

    return time;
}

}  // namespace

class Solution {
public:
    auto largestTimeFromDigits(std::vector<int>& arr) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::array<int, digit_count> digits{arr[0], arr[1], arr[2], arr[3]};
        std::ranges::sort(digits);
        std::string best_time;
        bool has_next = true;

        while (has_next) {
            const int hours = (digits[0] * decimal_base) + digits[1];
            const int minutes = (digits[2] * decimal_base) + digits[3];
            if (hours < hour_limit && minutes < minute_limit) {
                best_time = make_time_string(digits);
            }

            has_next = std::ranges::next_permutation(digits).found;
        }

        return best_time;
    }
};

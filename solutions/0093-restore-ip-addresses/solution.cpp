#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr int total_segments = 4;
constexpr int max_segment_value = 255;
constexpr int decimal_base = 10;
constexpr std::size_t max_segment_length = 3;

void search_addresses(const std::string& digits,
                      const std::size_t position,
                      const int segments_left,
                      std::string& current,
                      std::vector<std::string>& addresses) {
    if (segments_left == 0) {
        if (position == digits.size()) {
            addresses.push_back(current);
        }
        return;
    }

    const std::size_t remaining_digits = digits.size() - position;
    const auto min_digits = static_cast<std::size_t>(segments_left);
    const auto max_digits = static_cast<std::size_t>(segments_left) * max_segment_length;
    if (remaining_digits < min_digits || remaining_digits > max_digits) {
        return;
    }

    int segment_value = 0;
    for (std::size_t length = 1; length <= max_segment_length && position + length <= digits.size(); ++length) {
        if (length > 1 && digits[position] == '0') {
            break;
        }

        segment_value = (segment_value * decimal_base) + (digits[position + length - 1] - '0');
        if (segment_value > max_segment_value) {
            break;
        }

        const std::size_t saved_size = current.size();
        if (!current.empty()) {
            current.push_back('.');
        }
        current.append(digits, position, length);

        search_addresses(digits, position + length, segments_left - 1, current, addresses);
        current.resize(saved_size);
    }
}

}  // namespace

class Solution {
public:
    auto restoreIpAddresses(std::string digits) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::vector<std::string> addresses;
        std::string current;

        search_addresses(digits, 0, total_segments, current, addresses);

        return addresses;
    }
};

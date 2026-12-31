#include <array>
#include <cstddef>
#include <limits>
#include <string>

class Solution {
public:
    auto minWindow(std::string s, std::string t) -> std::string {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        constexpr std::size_t alphabet_size = 128;

        std::array<int, alphabet_size> required_counts{};
        for (const char character : t) {
            ++required_counts.at(static_cast<unsigned char>(character));
        }

        int required_distinct = 0;
        for (const int count : required_counts) {
            if (count > 0) {
                ++required_distinct;
            }
        }

        std::array<int, alphabet_size> window_counts{};
        int matched_distinct = 0;
        std::size_t best_start = 0;
        std::size_t best_length = std::numeric_limits<std::size_t>::max();
        std::size_t left = 0;

        for (std::size_t right = 0; right < s.size(); ++right) {
            const auto right_index = static_cast<unsigned char>(s[right]);
            ++window_counts.at(right_index);
            if (window_counts.at(right_index) == required_counts.at(right_index)) {
                ++matched_distinct;
            }

            while (matched_distinct == required_distinct) {
                const std::size_t current_length = right - left + 1;
                if (current_length < best_length) {
                    best_length = current_length;
                    best_start = left;
                }

                const auto left_index = static_cast<unsigned char>(s[left]);
                --window_counts.at(left_index);
                if (window_counts.at(left_index) < required_counts.at(left_index)) {
                    --matched_distinct;
                }

                ++left;
            }
        }

        if (best_length == std::numeric_limits<std::size_t>::max()) {
            return {};
        }

        return s.substr(best_start, best_length);
    }
};

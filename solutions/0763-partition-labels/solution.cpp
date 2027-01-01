#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto partitionLabels(std::string text) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t alphabet_size = 26;
        std::array<std::size_t, alphabet_size> last_position{};
        for (std::size_t index = 0; index < text.size(); ++index) {
            last_position.at(static_cast<std::size_t>(text[index] - 'a')) = index;
        }

        std::vector<int> lengths;
        std::size_t segment_start = 0;
        std::size_t segment_end = 0;
        for (std::size_t index = 0; index < text.size(); ++index) {
            const auto letter = static_cast<std::size_t>(text[index] - 'a');
            segment_end = std::max(segment_end, last_position.at(letter));
            if (index == segment_end) {
                lengths.push_back(static_cast<int>((segment_end - segment_start) + 1));
                segment_start = segment_end + 1;
            }
        }
        return lengths;
    }
};

#include <algorithm>
#include <array>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto partitionLabels(std::string text) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t alphabet_size = 26;
        std::array<int, alphabet_size> last_position{};
        last_position.fill(-1);
        for (std::size_t index = 0; index < text.size(); ++index) {
            const auto letter = static_cast<std::size_t>(text[index] - 'a');
            last_position[letter] = static_cast<int>(index);
        }

        std::vector<int> lengths;
        int segment_start = 0;
        int segment_end = 0;
        for (std::size_t index = 0; index < text.size(); ++index) {
            const auto letter = static_cast<std::size_t>(text[index] - 'a');
            segment_end = std::max(segment_end, last_position[letter]);
            if (static_cast<int>(index) == segment_end) {
                lengths.push_back(segment_end - segment_start + 1);
                segment_start = segment_end + 1;
            }
        }
        return lengths;
    }
};

#include <algorithm>
#include <array>
#include <cstddef>
#include <vector>

namespace {
constexpr std::size_t alphabet_size = 26;
}  // namespace

class Solution {
public:
    auto leastInterval(std::vector<char>& tasks, int n) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::array<int, alphabet_size> counts{};
        for (const char task : tasks) {
            ++counts.at(static_cast<std::size_t>(task - 'A'));
        }

        const int max_count = *std::ranges::max_element(counts);
        int max_kinds = 0;
        for (const int count : counts) {
            if (count == max_count) {
                ++max_kinds;
            }
        }

        const int frame_length = ((max_count - 1) * (n + 1)) + max_kinds;
        return std::max(frame_length, static_cast<int>(tasks.size()));
    }
};

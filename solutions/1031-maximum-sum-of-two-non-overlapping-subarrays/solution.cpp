#include <algorithm>
#include <cstddef>
#include <vector>

namespace {

struct WindowLengths {
    int leading;
    int trailing;
};

auto best_ordered_sum(const std::vector<int>& prefix, const WindowLengths& lengths) -> int {
    const std::size_t total = prefix.size() - 1;
    const auto first_size = static_cast<std::size_t>(lengths.leading);
    const auto second_size = static_cast<std::size_t>(lengths.trailing);

    std::vector<int> best_first(total, 0);
    int running_best = 0;
    for (std::size_t end = first_size - 1; end < total; ++end) {
        const int window = prefix[end + 1] - prefix[end + 1 - first_size];
        running_best = std::max(running_best, window);
        best_first[end] = running_best;
    }

    int best = 0;
    for (std::size_t start = first_size; start + second_size <= total; ++start) {
        const int window = prefix[start + second_size] - prefix[start];
        best = std::max(best, best_first[start - 1] + window);
    }

    return best;
}

}  // namespace

class Solution {
public:
    auto maxSumTwoNoOverlap(std::vector<int>& nums, int firstLen, int secondLen) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> prefix(nums.size() + 1, 0);
        for (std::size_t index = 0; index < nums.size(); ++index) {
            prefix[index + 1] = prefix[index] + nums[index];
        }

        const int first_before_second = best_ordered_sum(prefix, WindowLengths{.leading = firstLen, .trailing = secondLen});
        const int second_before_first = best_ordered_sum(prefix, WindowLengths{.leading = secondLen, .trailing = firstLen});
        return std::max(first_before_second, second_before_first);
    }
};

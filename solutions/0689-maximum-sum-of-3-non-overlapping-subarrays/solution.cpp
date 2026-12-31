#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

class Solution {
public:
    auto maxSumOfThreeSubarrays(std::vector<int>& nums, int window_length) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t total_count = nums.size();
        const auto window_size = static_cast<std::size_t>(window_length);
        const std::size_t window_count = total_count - window_size + 1;

        std::vector<std::int64_t> prefix(total_count + 1, 0);
        for (std::size_t index = 0; index < total_count; ++index) {
            prefix[index + 1] = prefix[index] + nums[index];
        }

        std::vector<std::int64_t> window_sums(window_count, 0);
        for (std::size_t index = 0; index < window_count; ++index) {
            window_sums[index] = prefix[index + window_size] - prefix[index];
        }

        std::vector<std::size_t> best_left(window_count, 0);
        for (std::size_t index = 1; index < window_count; ++index) {
            const std::size_t previous = best_left[index - 1];
            best_left[index] = window_sums[index] > window_sums[previous] ? index : previous;
        }

        std::vector<std::size_t> best_right(window_count, 0);
        best_right[window_count - 1] = window_count - 1;
        for (std::size_t index = window_count - 1; index > 0; --index) {
            const std::size_t current = index - 1;
            const std::size_t next_best = best_right[index];
            best_right[current] = window_sums[current] >= window_sums[next_best] ? current : next_best;
        }

        std::int64_t best_total = std::numeric_limits<std::int64_t>::min();
        std::array<std::size_t, 3> best_starts{0, 0, 0};
        for (std::size_t middle = window_size; middle + window_size < window_count; ++middle) {
            const std::size_t left_index = best_left[middle - window_size];
            const std::size_t right_index = best_right[middle + window_size];
            const std::int64_t total = window_sums[left_index] + window_sums[middle] + window_sums[right_index];
            if (total < best_total) {
                continue;
            }

            const std::array<std::size_t, 3> candidate{left_index, middle, right_index};
            if (total > best_total || candidate < best_starts) {
                best_total = total;
                best_starts = candidate;
            }
        }

        return {
            static_cast<int>(best_starts[0]),
            static_cast<int>(best_starts[1]),
            static_cast<int>(best_starts[2]),
        };
    }
};

#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <vector>

// NOLINTBEGIN(cppcoreguidelines-pro-bounds-constant-array-index): fixed-size DP tables indexed by validated interval bounds
namespace {

constexpr int max_stone_count = 30;

auto merge_two_at_a_time(const std::array<int, max_stone_count + 1>& prefix, const int stone_count) -> int {
    std::array<std::array<int, max_stone_count>, max_stone_count> cost;
    std::array<std::array<int, max_stone_count>, max_stone_count> split_hint;
    for (int index = 0; index < stone_count; ++index) {
        cost[index][index] = 0;
        split_hint[index][index] = index;
    }

    for (int length = 2; length <= stone_count; ++length) {
        for (int left = 0; left + length <= stone_count; ++left) {
            const int right = left + length - 1;
            const int first_split = split_hint[left][right - 1];
            const int last_split = std::min(right - 1, split_hint[left + 1][right]);
            int best_cost = cost[left][first_split] + cost[first_split + 1][right];
            int best_split = first_split;
            for (int split = first_split + 1; split <= last_split; ++split) {
                const int candidate = cost[left][split] + cost[split + 1][right];
                if (candidate <= best_cost) {
                    best_cost = candidate;
                    best_split = split;
                }
            }
            cost[left][right] = best_cost + prefix[right + 1] - prefix[left];
            split_hint[left][right] = best_split;
        }
    }

    return cost[0][stone_count - 1];
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): internal helper called from a single site in (stone_count, step) order
auto merge_with_step(const std::array<int, max_stone_count + 1>& prefix, const int stone_count, const int step) -> int {
    std::array<int, static_cast<std::size_t>(max_stone_count) * max_stone_count> cost;
    const int diagonal_step = max_stone_count + 1;
    int* diagonal_entry = cost.data();
    for (int index = 0; index < stone_count - 1; ++index) {
        *diagonal_entry = 0;
        diagonal_entry += diagonal_step;
    }
    *diagonal_entry = 0;

    const int column_increment = step * max_stone_count;
    for (int left = stone_count - 2; left >= 0; --left) {
        int distance = 0;
        const int row_offset = left * max_stone_count;
        const int next_row_offset = (left + 1) * max_stone_count;
        int* const left_row = cost.data() + row_offset;
        const int* const next_row = cost.data() + next_row_offset;
        for (int right = left + 1; right < stone_count; ++right) {
            int best = next_row[right];
            const int* row_entry = left_row + left;
            const int* column_entry = next_row + right;
            for (int split = left + step; split < right; split += step) {
                // Advance before reading so no pointer is left beyond the last processed split after the loop.
                row_entry += step;
                column_entry += column_increment;
                best = std::min(best, *row_entry + *column_entry);
            }
            ++distance;
            if (distance == step) {
                best += prefix[right + 1] - prefix[left];
                distance = 0;
            }
            left_row[right] = best;
        }
    }

    return cost[stone_count - 1];
}

}  // namespace

class Solution {
public:
    auto mergeStones(std::vector<int>& stones, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter names
        const int stone_count = static_cast<int>(stones.size());
        if (stone_count <= 1) {
            return 0;
        }

        const int step = k - 1;
        if (step < 1 || (stone_count - 1) % step != 0) {
            return -1;
        }

        std::array<int, max_stone_count + 1> prefix;
        prefix[0] = 0;
        for (int index = 0; index < stone_count; ++index) {
            prefix[index + 1] = prefix[index] + stones[index];
        }

        const int total_cost = prefix[stone_count];
        const int merge_count = (stone_count - 1) / step;
        if (merge_count == 1) {
            return total_cost;
        }
        if (merge_count == 2) {
            int best_window = std::numeric_limits<int>::max();
            for (int left = 0; left + k <= stone_count; ++left) {
                best_window = std::min(best_window, prefix[left + k] - prefix[left]);
            }
            return total_cost + best_window;
        }
        if (k == 2) {
            return merge_two_at_a_time(prefix, stone_count);
        }

        return merge_with_step(prefix, stone_count, step);
    }
};

// NOLINTEND(cppcoreguidelines-pro-bounds-constant-array-index)

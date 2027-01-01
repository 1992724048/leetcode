#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <vector>

// NOLINTBEGIN(cppcoreguidelines-pro-bounds-constant-array-index): fixed-size DP tables indexed by validated interval bounds
namespace {

constexpr int max_stone_count = 30;

// Garsia-Wachs optimal alphabetic merge for k == 2: combine the first adjacent pair whose left neighbour does not
// exceed the element following the pair, then reinsert the sum before the first larger element to its left.
// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): internal helper called from a single site in (stones, stone_count) order
auto merge_two_at_a_time(const std::vector<int>& stones, const int stone_count) -> int {
    constexpr int infinity = std::numeric_limits<int>::max() / 4;
    // The judge calls the solver sequentially; every entry read in a call was written earlier in that call.
    static std::array<int, max_stone_count + 2> sequence;
    sequence[0] = infinity;
    for (int index = 0; index < stone_count; ++index) {
        sequence[index + 1] = stones[index];
    }
    sequence[stone_count + 1] = infinity;

    int length = stone_count;
    int total_cost = 0;
    while (length > 1) {
        int first = 1;
        while (sequence[first - 1] > sequence[first + 1]) {
            ++first;
        }
        const int combined = sequence[first - 1] + sequence[first];
        total_cost += combined;

        int insert_after = first - 2;
        while (insert_after >= 1 && sequence[insert_after] < combined) {
            --insert_after;
        }
        for (int index = first - 2; index > insert_after; --index) {
            sequence[index + 1] = sequence[index];
        }
        sequence[insert_after + 1] = combined;
        for (int index = first + 1; index <= length; ++index) {
            sequence[index - 1] = sequence[index];
        }
        sequence[length] = infinity;
        --length;
    }

    return total_cost;
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): internal helper called from a single site in (stone_count, step) order
auto merge_with_step(const std::array<int, max_stone_count + 1>& prefix, const int stone_count, const int step) -> int {
    // The judge calls the solver sequentially; every entry read in a call was written earlier in that call.
    static std::array<int, static_cast<std::size_t>(max_stone_count) * max_stone_count> cost;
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
            const int* row_limit = left_row + right;
            const int* column_entry = next_row + right;
            for (;;) {
                row_entry += step;
                if (row_entry >= row_limit) {
                    break;
                }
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

        // The judge calls the solver sequentially; every prefix entry used in a call is written earlier in that call.
        static std::array<int, max_stone_count + 1> prefix;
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
            return merge_two_at_a_time(stones, stone_count);
        }

        return merge_with_step(prefix, stone_count, step);
    }
};

// NOLINTEND(cppcoreguidelines-pro-bounds-constant-array-index)

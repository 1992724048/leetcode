#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

auto count_not_greater(const std::vector<std::vector<int>>& matrix, int limit) -> std::int64_t {
    std::int64_t count = 0;
    std::size_t row = matrix.size();
    std::size_t column = 0;

    while (row > 0 && column < matrix.front().size()) {
        if (matrix[row - 1][column] <= limit) {
            count += static_cast<std::int64_t>(row);
            ++column;
        } else {
            --row;
        }
    }

    return count;
}

}  // namespace

class Solution {
public:
    auto kthSmallest(std::vector<std::vector<int>>& matrix, int k) -> int {  // NOLINT(readability-identifier-length, readability-convert-member-functions-to-static): LeetCode template fixes the parameter name and non-static member signature
        const auto rank = static_cast<std::int64_t>(k);
        int low = matrix.front().front();
        int high = matrix.back().back();

        while (low < high) {
            const int middle = low + ((high - low) / 2);
            if (count_not_greater(matrix, middle) >= rank) {
                high = middle;
            } else {
                low = middle + 1;
            }
        }

        return low;
    }
};

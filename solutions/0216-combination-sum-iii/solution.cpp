#include <cstddef>
#include <vector>

namespace {

constexpr int kMaxDigit = 9;

auto search_combinations(int next_digit, int remaining_count, int remaining_sum, std::vector<int>& current, std::vector<std::vector<int>>& results) -> void {
    if (remaining_count == 0) {
        if (remaining_sum == 0) {
            results.push_back(current);
        }

        return;
    }

    if (next_digit > kMaxDigit) {
        return;
    }

    const int min_possible_sum = ((2 * next_digit) + remaining_count - 1) * remaining_count / 2;
    const int max_possible_sum = ((2 * kMaxDigit) - remaining_count + 1) * remaining_count / 2;
    if (remaining_sum < min_possible_sum || remaining_sum > max_possible_sum) {
        return;
    }

    for (int digit = next_digit; digit <= kMaxDigit; ++digit) {
        current.push_back(digit);
        search_combinations(digit + 1, remaining_count - 1, remaining_sum - digit, current, results);
        current.pop_back();
    }
}

}  // namespace

class Solution {
public:
    auto combinationSum3(int k, int n) -> std::vector<std::vector<int>> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        std::vector<std::vector<int>> results;
        std::vector<int> current;
        current.reserve(static_cast<std::size_t>(k));
        search_combinations(1, k, n, current, results);

        return results;
    }
};

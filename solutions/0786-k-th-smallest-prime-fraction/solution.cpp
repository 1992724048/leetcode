#include <cstddef>
#include <queue>
#include <vector>

class Solution {
public:
    auto kthSmallestPrimeFraction(std::vector<int>& arr, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template fixes the non-static member signature and short parameter name
        struct FractionEntry {
            int numerator;
            int denominator;
            std::size_t numerator_index;
            std::size_t denominator_index;
        };

        const auto is_larger = [](const FractionEntry& left, const FractionEntry& right) -> bool {
            return static_cast<long long>(left.numerator) * right.denominator >
                   static_cast<long long>(right.numerator) * left.denominator;
        };
        std::priority_queue<FractionEntry, std::vector<FractionEntry>, decltype(is_larger)> pending(is_larger);

        const std::size_t length = arr.size();
        for (std::size_t index = 0; index + 1 < length; ++index) {
            pending.push(FractionEntry{.numerator = arr[index], .denominator = arr[length - 1], .numerator_index = index, .denominator_index = length - 1});
        }

        for (int step = 1; step < k; ++step) {
            const FractionEntry smallest = pending.top();
            pending.pop();
            const std::size_t next_denominator = smallest.denominator_index - 1;
            if (next_denominator > smallest.numerator_index) {
                pending.push(FractionEntry{.numerator = arr[smallest.numerator_index], .denominator = arr[next_denominator], .numerator_index = smallest.numerator_index, .denominator_index = next_denominator});
            }
        }

        const FractionEntry answer = pending.top();
        return {answer.numerator, answer.denominator};
    }
};

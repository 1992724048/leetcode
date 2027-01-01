#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr int max_array_value = 100;
constexpr std::int64_t multiplicity_modulus = 1'000'000'007;
constexpr std::int64_t triple_orderings = 6;

auto choose_two(std::int64_t count) -> std::int64_t {
    return count * (count - 1) / 2;
}

auto choose_three(std::int64_t count) -> std::int64_t {
    return count * (count - 1) * (count - 2) / triple_orderings;
}

}  // namespace

class Solution {
public:
    auto threeSumMulti(std::vector<int>& arr, int target) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::int64_t> counts(static_cast<std::size_t>(max_array_value) + 1, 0);
        for (const int value : arr) {
            ++counts[static_cast<std::size_t>(value)];
        }

        std::int64_t total = 0;
        for (int first = 0; first <= max_array_value; ++first) {
            for (int second = first; second <= max_array_value; ++second) {
                const int third = target - first - second;
                if (third < second || third > max_array_value) {
                    continue;
                }

                const std::int64_t first_count = counts[static_cast<std::size_t>(first)];
                const std::int64_t second_count = counts[static_cast<std::size_t>(second)];
                const std::int64_t third_count = counts[static_cast<std::size_t>(third)];

                std::int64_t ways = 0;
                if (first == second && second == third) {
                    ways = choose_three(first_count);
                } else if (first == second) {
                    ways = choose_two(first_count) * third_count;
                } else if (second == third) {
                    ways = first_count * choose_two(second_count);
                } else {
                    ways = first_count * second_count * third_count;
                }

                total = (total + ways) % multiplicity_modulus;
            }
        }

        return static_cast<int>(total);
    }
};

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto numFactoredBinaryTrees(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::int64_t modulo = 1'000'000'007;
        std::ranges::sort(arr);

        std::unordered_map<int, std::int64_t> ways_by_value;
        std::int64_t total = 0;

        for (const int value : arr) {
            std::int64_t ways = 1;
            for (const int factor : arr) {
                if (factor > value / factor) {
                    break;
                }
                if (value % factor != 0) {
                    continue;
                }

                const int other = value / factor;
                const auto factor_found = ways_by_value.find(factor);
                const auto other_found = ways_by_value.find(other);
                if (factor_found == ways_by_value.end() || other_found == ways_by_value.end()) {
                    continue;
                }

                if (factor == other) {
                    ways = (ways + (factor_found->second * factor_found->second)) % modulo;
                } else {
                    ways = (ways + (2 * factor_found->second * other_found->second)) % modulo;
                }
            }

            ways_by_value[value] = ways;
            total = (total + ways) % modulo;
        }

        return static_cast<int>(total);
    }
};

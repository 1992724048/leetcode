#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto lenLongestFibSubseq(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = arr.size();
        std::unordered_map<int, std::size_t> position_of;
        position_of.reserve(count);
        for (std::size_t index = 0; index < count; ++index) {
            position_of[arr[index]] = index;
        }

        std::vector<std::vector<int>> lengths(count, std::vector<int>(count, 2));
        int longest = 0;

        for (std::size_t tail = 0; tail < count; ++tail) {
            for (std::size_t middle = 0; middle < tail; ++middle) {
                const int needed = arr[tail] - arr[middle];
                const auto earlier = position_of.find(needed);
                if (earlier == position_of.end() || earlier->second >= middle) {
                    continue;
                }

                lengths[middle][tail] = lengths[earlier->second][middle] + 1;
                longest = std::max(longest, lengths[middle][tail]);
            }
        }

        return longest;
    }
};

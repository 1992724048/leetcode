#include <cstddef>
#include <iterator>
#include <map>
#include <vector>

class Solution {
public:
    auto oddEvenJumps(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t node_count = arr.size();
        std::vector<bool> odd_reachable(node_count, false);
        std::vector<bool> even_reachable(node_count, false);
        odd_reachable[node_count - 1] = true;
        even_reachable[node_count - 1] = true;

        std::map<int, std::size_t> nearest_index;
        nearest_index[arr[node_count - 1]] = node_count - 1;

        for (std::size_t offset = node_count - 1; offset > 0; --offset) {
            const std::size_t index = offset - 1;
            const int value = arr[index];

            const auto higher = nearest_index.lower_bound(value);
            if (higher != nearest_index.end()) {
                odd_reachable[index] = even_reachable[higher->second];
            }

            const auto above = nearest_index.upper_bound(value);
            if (above != nearest_index.begin()) {
                const auto chosen = std::prev(above);
                even_reachable[index] = odd_reachable[chosen->second];
            }

            nearest_index[value] = index;
        }

        int good_count = 0;
        for (const bool reachable : odd_reachable) {
            if (reachable) {
                ++good_count;
            }
        }

        return good_count;
    }
};

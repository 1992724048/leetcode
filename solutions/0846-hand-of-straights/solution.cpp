#include <cstddef>
#include <map>
#include <vector>

class Solution {
public:
    auto isNStraightHand(std::vector<int>& hand, int group_size) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        if (hand.size() % static_cast<std::size_t>(group_size) != 0) {
            return false;
        }

        std::map<int, int> counts;
        for (const int value : hand) {
            ++counts[value];
        }

        while (!counts.empty()) {
            const int start = counts.begin()->first;
            for (int offset = 0; offset < group_size; ++offset) {
                const auto found = counts.find(start + offset);
                if (found == counts.end()) {
                    return false;
                }

                --found->second;
                if (found->second == 0) {
                    counts.erase(found);
                }
            }
        }

        return true;
    }
};

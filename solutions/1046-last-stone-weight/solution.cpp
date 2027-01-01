#include <cstddef>
#include <functional>
#include <queue>
#include <vector>

class Solution {
public:
    auto lastStoneWeight(std::vector<int>& stones) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::priority_queue<int> heaviest{std::less<int>{}, stones};
        while (heaviest.size() > 1) {
            const int first = heaviest.top();
            heaviest.pop();
            const int second = heaviest.top();
            heaviest.pop();
            if (first != second) {
                heaviest.push(first - second);
            }
        }

        return heaviest.empty() ? 0 : heaviest.top();
    }
};

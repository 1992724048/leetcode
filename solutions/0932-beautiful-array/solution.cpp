#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto beautifulArray(int n) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> result{1};

        while (std::cmp_less(result.size(), n)) {
            std::vector<int> next;
            next.reserve(result.size() * 2);

            for (const int value : result) {
                if ((value * 2) - 1 <= n) {
                    next.push_back((value * 2) - 1);
                }
            }
            for (const int value : result) {
                if (value * 2 <= n) {
                    next.push_back(value * 2);
                }
            }

            result = std::move(next);
        }

        return result;
    }
};

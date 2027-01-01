#include <cstddef>
#include <vector>

class Solution {
public:
    auto findJudge(int n, std::vector<std::vector<int>>& trust) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        const auto people_count = static_cast<std::size_t>(n);
        std::vector<int> trust_given(people_count + 1, 0);
        std::vector<int> trust_received(people_count + 1, 0);

        for (const std::vector<int>& relation : trust) {
            ++trust_given[static_cast<std::size_t>(relation[0])];
            ++trust_received[static_cast<std::size_t>(relation[1])];
        }

        const int required_received = n - 1;
        for (std::size_t person = 1; person <= people_count; ++person) {
            if (trust_received[person] == required_received && trust_given[person] == 0) {
                return static_cast<int>(person);
            }
        }

        return -1;
    }
};

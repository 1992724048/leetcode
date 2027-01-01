#include <cstddef>
#include <vector>

class Solution {
public:
    auto numRabbits(std::vector<int>& answers) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::size_t max_answer_exclusive = 1000;
        std::vector<int> counts(max_answer_exclusive, 0);
        for (const int answer : answers) {
            ++counts[static_cast<std::size_t>(answer)];
        }

        int total = 0;
        for (std::size_t answer = 0; answer < counts.size(); ++answer) {
            const int count = counts[answer];
            if (count == 0) {
                continue;
            }

            const int group_size = static_cast<int>(answer) + 1;
            const int group_count = (count + group_size - 1) / group_size;
            total += group_count * group_size;
        }

        return total;
    }
};

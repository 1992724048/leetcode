#include <cstddef>
#include <vector>

class Solution {
public:
    auto sumEvenAfterQueries(std::vector<int>& nums, std::vector<std::vector<int>>& queries) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        long long even_sum = 0;
        for (const int value : nums) {
            if (value % 2 == 0) {
                even_sum += value;
            }
        }

        std::vector<int> answers;
        answers.reserve(queries.size());
        for (const std::vector<int>& query : queries) {
            const int added_value = query[0];
            const auto index = static_cast<std::size_t>(query[1]);
            const int previous = nums[index];
            if (previous % 2 == 0) {
                even_sum -= previous;
            }

            const int updated = previous + added_value;
            nums[index] = updated;
            if (updated % 2 == 0) {
                even_sum += updated;
            }

            answers.push_back(static_cast<int>(even_sum));
        }

        return answers;
    }
};

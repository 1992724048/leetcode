#include <cstddef>
#include <vector>

class Solution {
public:
    auto nextGreaterElements(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template fixes the signature
        const std::size_t count = nums.size();
        std::vector<int> answer(count, -1);
        std::vector<std::size_t> pending;
        pending.reserve(count);

        for (std::size_t step = 0; step < count * 2; ++step) {
            const std::size_t current = step % count;
            while (!pending.empty() && nums.at(pending.back()) < nums.at(current)) {
                answer.at(pending.back()) = nums.at(current);
                pending.pop_back();
            }

            pending.push_back(current);
        }

        return answer;
    }
};

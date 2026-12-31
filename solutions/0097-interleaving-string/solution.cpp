#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto isInterleave(std::string first, std::string second, std::string target) -> bool {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these by-value parameters in this order
        if (first.size() + second.size() != target.size()) {
            return false;
        }

        const std::size_t second_size = second.size();
        std::vector<bool> reachable(second_size + 1, false);
        reachable.at(0) = true;

        for (std::size_t second_used = 1; second_used <= second_size; ++second_used) {
            reachable.at(second_used) = reachable.at(second_used - 1) && second.at(second_used - 1) == target.at(second_used - 1);
        }

        for (std::size_t first_used = 1; first_used <= first.size(); ++first_used) {
            reachable.at(0) = reachable.at(0) && first.at(first_used - 1) == target.at(first_used - 1);

            for (std::size_t second_used = 1; second_used <= second_size; ++second_used) {
                const std::size_t target_index = first_used + second_used - 1;
                const bool take_first = reachable.at(second_used) && first.at(first_used - 1) == target.at(target_index);
                const bool take_second = reachable.at(second_used - 1) && second.at(second_used - 1) == target.at(target_index);
                reachable.at(second_used) = take_first || take_second;
            }
        }

        return reachable.at(second_size);
    }
};

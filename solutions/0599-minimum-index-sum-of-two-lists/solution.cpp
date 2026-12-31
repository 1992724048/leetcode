#include <limits>
#include <string>
#include <unordered_map>
#include <vector>

class Solution {
public:
    auto findRestaurant(std::vector<std::string>& list1, std::vector<std::string>& list2) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with two list parameters
        std::unordered_map<std::string, int> index_of;
        int position = 0;
        for (const std::string& name : list1) {
            index_of.emplace(name, position);
            ++position;
        }

        std::vector<std::string> result;
        int best_sum = std::numeric_limits<int>::max();
        position = 0;
        for (const std::string& name : list2) {
            const auto found = index_of.find(name);
            if (found != index_of.end()) {
                const int index_sum = found->second + position;
                if (index_sum < best_sum) {
                    best_sum = index_sum;
                    result.clear();
                    result.push_back(name);
                } else if (index_sum == best_sum) {
                    result.push_back(name);
                }
            }
            ++position;
        }

        return result;
    }
};

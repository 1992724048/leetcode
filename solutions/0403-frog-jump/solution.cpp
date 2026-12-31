#include <cstddef>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class Solution {
public:
    auto canCross(std::vector<int>& stones) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter): LeetCode template requires a non-static member function taking a mutable vector by reference
        if (stones.size() < 2) {
            return !stones.empty();
        }
        if (stones.at(1) != 1) {
            return false;
        }

        std::unordered_map<int, std::size_t> index_by_position;
        index_by_position.reserve(stones.size());
        for (std::size_t index = 0; index < stones.size(); ++index) {
            index_by_position[stones.at(index)] = index;
        }

        std::vector<std::unordered_set<int>> reachable_jumps(stones.size());
        reachable_jumps.at(0).insert(0);

        for (std::size_t index = 0; index < stones.size(); ++index) {
            for (const int jump : reachable_jumps.at(index)) {
                for (int delta = -1; delta <= 1; ++delta) {
                    const int next_jump = jump + delta;
                    if (next_jump <= 0) {
                        continue;
                    }

                    const auto found = index_by_position.find(stones.at(index) + next_jump);
                    if (found == index_by_position.end()) {
                        continue;
                    }
                    if (found->second == stones.size() - 1) {
                        return true;
                    }
                    reachable_jumps.at(found->second).insert(next_jump);
                }
            }
        }

        return false;
    }
};

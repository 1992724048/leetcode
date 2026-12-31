#include <cstddef>
#include <queue>
#include <string>

class Solution {
public:
    auto predictPartyVictory(std::string senate) -> std::string {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static): LeetCode template fixes the by-value parameter and non-static member function
        std::queue<std::size_t> radiant;
        std::queue<std::size_t> dire;
        const std::size_t total = senate.size();
        for (std::size_t index = 0; index < total; ++index) {
            if (senate[index] == 'R') {
                radiant.push(index);
            } else {
                dire.push(index);
            }
        }

        while (!radiant.empty() && !dire.empty()) {
            const std::size_t radiant_index = radiant.front();
            const std::size_t dire_index = dire.front();
            radiant.pop();
            dire.pop();

            if (radiant_index < dire_index) {
                radiant.push(radiant_index + total);
            } else {
                dire.push(dire_index + total);
            }
        }

        return radiant.empty() ? "Dire" : "Radiant";
    }
};

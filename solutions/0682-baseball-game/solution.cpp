#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto calPoints(std::vector<std::string>& operations) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> scores;
        for (const std::string& operation : operations) {
            if (operation == "C") {
                scores.pop_back();
            } else if (operation == "D") {
                scores.push_back(scores.back() * 2);
            } else if (operation == "+") {
                const std::size_t count = scores.size();
                scores.push_back(scores[count - 1] + scores[count - 2]);
            } else {
                scores.push_back(std::stoi(operation));
            }
        }

        int total = 0;
        for (const int score : scores) {
            total += score;
        }

        return total;
    }
};

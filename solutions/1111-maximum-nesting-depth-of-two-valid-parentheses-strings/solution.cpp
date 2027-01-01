#include <string>
#include <vector>

class Solution {
public:
    auto maxDepthAfterSplit(std::string seq) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::vector<int> answer;
        answer.reserve(seq.size());
        int depth = 0;

        for (const char bracket : seq) {
            if (bracket == '(') {
                answer.push_back(depth % 2);
                ++depth;
            } else {
                --depth;
                answer.push_back(depth % 2);
            }
        }

        return answer;
    }
};

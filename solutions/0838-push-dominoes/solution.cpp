#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto pushDominoes(std::string dominoes) -> std::string {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int len = static_cast<int>(dominoes.size());
        std::string result = dominoes;
        std::vector<int> pushed;
        for (int index = 0; index < len; ++index) {
            if (dominoes[index] != '.') {
                pushed.push_back(index);
            }
        }

        if (pushed.empty()) {
            return result;
        }

        const int first = pushed.front();
        if (dominoes[first] == 'L') {
            for (int index = 0; index < first; ++index) {
                result[index] = 'L';
            }
        }

        const int last = pushed.back();
        if (dominoes[last] == 'R') {
            for (int index = last + 1; index < len; ++index) {
                result[index] = 'R';
            }
        }

        for (std::size_t index = 1; index < pushed.size(); ++index) {
            const int left = pushed[index - 1];
            const int right = pushed[index];
            if (dominoes[left] == 'R' && dominoes[right] == 'L') {
                int inner_left = left + 1;
                int inner_right = right - 1;
                while (inner_left < inner_right) {
                    result[inner_left] = 'R';
                    result[inner_right] = 'L';
                    ++inner_left;
                    --inner_right;
                }
            } else if (dominoes[left] == dominoes[right]) {
                const char direction = dominoes[left];
                for (int inner = left + 1; inner < right; ++inner) {
                    result[inner] = direction;
                }
            }
        }

        return result;
    }
};

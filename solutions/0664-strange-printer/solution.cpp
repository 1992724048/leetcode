#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto strangePrinter(std::string s) -> int {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length): LeetCode template fixes the non-static signature, by-value parameter and name
        std::string compressed;
        for (const char letter : s) {
            if (compressed.empty() || compressed.back() != letter) {
                compressed.push_back(letter);
            }
        }

        const std::size_t length = compressed.size();
        std::vector<std::vector<int>> turns(length, std::vector<int>(length, 0));
        for (std::size_t step = 0; step < length; ++step) {
            const std::size_t left = length - 1 - step;
            turns[left][left] = 1;
            for (std::size_t right = left + 1; right < length; ++right) {
                int best = turns[left + 1][right] + 1;
                for (std::size_t split = left + 1; split <= right; ++split) {
                    if (compressed[split] == compressed[left]) {
                        const int inner = split == left + 1 ? 0 : turns[left + 1][split - 1];
                        best = std::min(best, inner + turns[split][right]);
                    }
                }
                turns[left][right] = best;
            }
        }

        return turns[0][length - 1];
    }
};

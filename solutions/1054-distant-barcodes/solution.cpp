#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <utility>
#include <vector>

class Solution {
public:
    auto rearrangeBarcodes(std::vector<int>& barcodes) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_map<int, int> frequency;
        frequency.reserve(barcodes.size() * 2);
        for (const int code : barcodes) {
            ++frequency[code];
        }

        std::vector<std::pair<int, int>> groups;
        groups.reserve(frequency.size());
        for (const auto& [code, count] : frequency) {
            groups.emplace_back(count, code);
        }
        std::ranges::sort(groups, [](const std::pair<int, int>& left, const std::pair<int, int>& right) -> bool {
            return left.first > right.first;
        });

        std::vector<int> arranged(barcodes.size());
        std::size_t position = 0;
        for (const auto& [count, code] : groups) {
            for (int repeat = 0; repeat < count; ++repeat) {
                arranged[position] = code;
                position += 2;
                if (position >= arranged.size()) {
                    position = 1;
                }
            }
        }

        return arranged;
    }
};

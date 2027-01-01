#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto largestValsFromLabels(std::vector<int>& values, std::vector<int>& labels, int num_wanted, int use_limit) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with a fixed parameter order
        std::vector<std::pair<int, int>> items;
        items.reserve(values.size());
        for (std::size_t index = 0; index < values.size(); ++index) {
            items.emplace_back(values[index], labels[index]);
        }

        std::ranges::sort(items, [](const std::pair<int, int>& lhs, const std::pair<int, int>& rhs) -> bool {
            return lhs.first > rhs.first;
        });

        const auto max_label = static_cast<std::size_t>(*std::ranges::max_element(labels));
        std::vector<int> usage(max_label + 1, 0);
        int total = 0;
        int chosen = 0;
        for (const auto& [value, label] : items) {
            if (chosen == num_wanted) {
                break;
            }
            const auto label_index = static_cast<std::size_t>(label);
            if (usage[label_index] >= use_limit) {
                continue;
            }
            usage[label_index] += 1;
            total += value;
            ++chosen;
        }

        return total;
    }
};

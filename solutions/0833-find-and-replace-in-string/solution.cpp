#include <algorithm>
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

class Solution {
public:
    auto findReplaceString(std::string s, std::vector<int>& indices, std::vector<std::string>& sources, std::vector<std::string>& targets) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter, parameter order and parameter name s
        std::vector<std::pair<int, std::size_t>> order;
        order.reserve(indices.size());
        for (std::size_t index = 0; index < indices.size(); ++index) {
            order.emplace_back(indices[index], index);
        }
        std::ranges::sort(order);

        std::string result;
        result.reserve(s.size());
        std::size_t cursor = 0;
        for (const auto& [position, operation] : order) {
            const auto start = static_cast<std::size_t>(position);
            if (start < cursor) {
                continue;
            }

            const std::string& source = sources[operation];
            if (start + source.size() <= s.size() && s.compare(start, source.size(), source) == 0) {
                result.append(s, cursor, start - cursor);
                result += targets[operation];
                cursor = start + source.size();
            }
        }
        result.append(s, cursor, s.size() - cursor);

        return result;
    }
};

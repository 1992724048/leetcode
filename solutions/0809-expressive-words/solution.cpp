#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace {

using LetterGroup = std::pair<char, int>;

auto split_groups(const std::string& word) -> std::vector<LetterGroup> {
    std::vector<LetterGroup> groups;
    for (const char letter : word) {
        if (!groups.empty() && groups.back().first == letter) {
            ++groups.back().second;
        } else {
            groups.emplace_back(letter, 1);
        }
    }

    return groups;
}

auto is_stretchy(const std::vector<LetterGroup>& target, const std::vector<LetterGroup>& query) -> bool {
    if (target.size() != query.size()) {
        return false;
    }

    for (std::size_t index = 0; index < target.size(); ++index) {
        if (target[index].first != query[index].first) {
            return false;
        }

        const int target_count = target[index].second;
        const int query_count = query[index].second;
        if (target_count == query_count) {
            continue;
        }
        if (target_count < query_count || target_count < 3) {
            return false;
        }
    }

    return true;
}

}  // namespace

class Solution {
public:
    auto expressiveWords(std::string s, std::vector<std::string>& words) -> int {  // NOLINT(readability-convert-member-functions-to-static, performance-unnecessary-value-param, readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and fixes the parameter name
        const std::vector<LetterGroup> target = split_groups(s);
        int stretchy_count = 0;
        for (const std::string& word : words) {
            if (is_stretchy(target, split_groups(word))) {
                ++stretchy_count;
            }
        }

        return stretchy_count;
    }
};

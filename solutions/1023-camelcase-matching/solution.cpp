#include <cctype>
#include <cstddef>
#include <string>
#include <vector>

namespace {

auto matches_pattern(const std::string& query, const std::string& pattern) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): query 与 pattern 角色不同，由调用顺序约定
    std::size_t pattern_pos = 0;
    for (const char letter : query) {
        if (pattern_pos < pattern.size() && letter == pattern[pattern_pos]) {
            ++pattern_pos;
            continue;
        }

        if (std::isupper(static_cast<unsigned char>(letter)) != 0) {
            return false;
        }
    }

    return pattern_pos == pattern.size();
}

}  // namespace

class Solution {
public:
    auto camelMatch(std::vector<std::string>& queries, std::string pattern) -> std::vector<bool> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        std::vector<bool> matched;
        matched.reserve(queries.size());
        for (const auto& query : queries) {
            matched.push_back(matches_pattern(query, pattern));
        }

        return matched;
    }
};

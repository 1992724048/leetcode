#include <cstddef>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

auto is_valid_parentheses(const std::string& candidate) -> bool {
    int balance = 0;

    for (const char symbol : candidate) {
        if (symbol == '(') {
            ++balance;
        } else if (symbol == ')') {
            --balance;
            if (balance < 0) {
                return false;
            }
        }
    }

    return balance == 0;
}

}  // namespace

class Solution {
public:
    auto removeInvalidParentheses(std::string s) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        std::vector<std::string> results;
        std::unordered_set<std::string> visited;
        std::vector<std::string> current_level;
        current_level.push_back(s);
        visited.insert(s);

        while (!current_level.empty()) {
            for (const std::string& candidate : current_level) {
                if (is_valid_parentheses(candidate)) {
                    results.push_back(candidate);
                }
            }

            if (!results.empty()) {
                break;
            }

            std::vector<std::string> next_level;
            for (const std::string& candidate : current_level) {
                for (std::size_t index = 0; index < candidate.size(); ++index) {
                    if (candidate[index] != '(' && candidate[index] != ')') {
                        continue;
                    }

                    std::string reduced = candidate.substr(0, index) + candidate.substr(index + 1);
                    if (visited.insert(reduced).second) {
                        next_level.push_back(std::move(reduced));
                    }
                }
            }

            current_level = std::move(next_level);
        }

        return results;
    }
};

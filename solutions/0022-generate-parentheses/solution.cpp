#include <cstddef>
#include <string>
#include <vector>

namespace {

void build_combinations(std::string& current, int open_count, int close_count, int pair_count, std::vector<std::string>& results) {
    if (static_cast<int>(current.size()) == pair_count * 2) {
        results.push_back(current);
        return;
    }

    if (open_count < pair_count) {
        current.push_back('(');
        build_combinations(current, open_count + 1, close_count, pair_count, results);
        current.pop_back();
    }

    if (close_count < open_count) {
        current.push_back(')');
        build_combinations(current, open_count, close_count + 1, pair_count, results);
        current.pop_back();
    }
}

}  // namespace

class Solution {
public:
    auto generateParenthesis(int n) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> results;
        std::string current;
        current.reserve(static_cast<std::size_t>(n) * 2);

        build_combinations(current, 0, 0, n, results);

        return results;
    }
};

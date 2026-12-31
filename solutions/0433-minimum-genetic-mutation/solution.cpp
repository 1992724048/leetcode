#include <cstddef>
#include <queue>
#include <string>
#include <unordered_set>
#include <vector>

namespace {

auto is_single_mutation(const std::string& first, const std::string& second) -> bool {
    std::size_t differences = 0;

    for (std::size_t index = 0; index < first.size(); ++index) {
        if (first.at(index) != second.at(index)) {
            ++differences;
            if (differences > 1) {
                return false;
            }
        }
    }

    return differences == 1;
}

}  // namespace

class Solution {
public:
    auto minMutation(std::string start_gene, std::string end_gene, std::vector<std::string>& bank) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with these by-value parameters in this order
        if (start_gene == end_gene) {
            return 0;
        }

        std::unordered_set<std::string> visited;
        std::queue<std::string> frontier;
        frontier.push(start_gene);
        visited.insert(start_gene);

        int steps = 0;
        while (!frontier.empty()) {
            ++steps;
            const std::size_t level_size = frontier.size();

            for (std::size_t i = 0; i < level_size; ++i) {
                const std::string current = frontier.front();
                frontier.pop();

                for (const std::string& candidate : bank) {
                    if (visited.contains(candidate) || !is_single_mutation(current, candidate)) {
                        continue;
                    }

                    if (candidate == end_gene) {
                        return steps;
                    }

                    visited.insert(candidate);
                    frontier.push(candidate);
                }
            }
        }

        return -1;
    }
};

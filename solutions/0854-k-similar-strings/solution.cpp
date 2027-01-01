#include <cstddef>
#include <queue>
#include <string>
#include <unordered_set>
#include <utility>

class Solution {
public:
    auto kSimilarity(std::string first, std::string second) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the by-value parameter types and names
        if (first == second) {
            return 0;
        }

        constexpr std::size_t kReservedStates = 4096;
        std::unordered_set<std::string> visited;
        visited.reserve(kReservedStates);
        visited.insert(first);
        std::queue<std::string> frontier;
        frontier.push(first);

        int steps = 0;
        while (!frontier.empty()) {
            ++steps;
            for (std::size_t remain = frontier.size(); remain > 0; --remain) {
                std::string current = frontier.front();
                frontier.pop();
                if (expand(current, second, visited, frontier)) {
                    return steps;
                }
            }
        }

        return -1;
    }

private:
    static auto has_mutual_swap(const std::string& current, const std::string& second, std::size_t mismatch) -> bool {
        for (std::size_t candidate = mismatch + 1; candidate < current.size(); ++candidate) {
            if (current[candidate] == second[mismatch] && current[mismatch] == second[candidate]) {
                return true;
            }
        }

        return false;
    }

    static auto expand(std::string& current, const std::string& second, std::unordered_set<std::string>& visited, std::queue<std::string>& frontier) -> bool {
        std::size_t mismatch = 0;
        while (current[mismatch] == second[mismatch]) {
            ++mismatch;
        }

        const bool has_mutual = has_mutual_swap(current, second, mismatch);
        for (std::size_t candidate = mismatch + 1; candidate < current.size(); ++candidate) {
            if (current[candidate] != second[mismatch]) {
                continue;
            }
            if (has_mutual && current[mismatch] != second[candidate]) {
                continue;
            }

            std::swap(current[mismatch], current[candidate]);
            if (current == second) {
                return true;
            }
            if (visited.insert(current).second) {
                frontier.push(current);
            }
            std::swap(current[mismatch], current[candidate]);
        }

        return false;
    }
};

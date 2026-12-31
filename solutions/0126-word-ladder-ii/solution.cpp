#include <cstddef>
#include <queue>
#include <ranges>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

constexpr char wildcard = '*';
constexpr int unvisited_distance = -1;

auto build_neighbors(const std::vector<std::string>& words) -> std::vector<std::vector<std::size_t>> {
    std::unordered_map<std::string, std::vector<std::size_t>> pattern_groups;
    for (std::size_t word_index = 0; word_index < words.size(); ++word_index) {
        const std::string& word = words.at(word_index);
        for (std::size_t position = 0; position < word.size(); ++position) {
            std::string pattern = word;
            pattern.at(position) = wildcard;
            pattern_groups[pattern].push_back(word_index);
        }
    }

    std::vector<std::vector<std::size_t>> neighbors(words.size());
    for (const auto& group_entry : pattern_groups) {
        const std::vector<std::size_t>& group = group_entry.second;
        for (std::size_t first = 0; first < group.size(); ++first) {
            for (std::size_t second = first + 1; second < group.size(); ++second) {
                neighbors.at(group.at(first)).push_back(group.at(second));
                neighbors.at(group.at(second)).push_back(group.at(first));
            }
        }
    }

    return neighbors;
}

auto collect_paths(std::size_t node, std::size_t start, const std::vector<std::vector<std::size_t>>& parents,
                   const std::vector<std::string>& words, std::vector<std::size_t>& reversed_path,
                   std::vector<std::vector<std::string>>& results) -> void {
    reversed_path.push_back(node);

    if (node == start) {
        std::vector<std::string> path;
        path.reserve(reversed_path.size());
        for (const std::size_t node_index : std::views::reverse(reversed_path)) {
            path.push_back(words.at(node_index));
        }

        results.push_back(std::move(path));
    } else {
        for (const std::size_t parent : parents.at(node)) {
            collect_paths(parent, start, parents, words, reversed_path, results);
        }
    }

    reversed_path.pop_back();
}

}  // namespace

class Solution {
public:
    auto findLadders(std::string beginWord, std::string endWord, std::vector<std::string>& wordList) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value string parameters
        std::unordered_map<std::string, std::size_t> index_by_word;
        for (std::size_t index = 0; index < wordList.size(); ++index) {
            index_by_word.emplace(wordList.at(index), index);
        }

        const auto end_entry = index_by_word.find(endWord);
        if (end_entry == index_by_word.end()) {
            return {};
        }
        const std::size_t end_index = end_entry->second;

        std::vector<std::string> words = wordList;
        std::size_t start_index = words.size();
        const auto start_entry = index_by_word.find(beginWord);
        if (start_entry != index_by_word.end()) {
            start_index = start_entry->second;
        } else {
            words.push_back(beginWord);
        }

        if (start_index == end_index) {
            return {{words.at(start_index)}};
        }

        const std::vector<std::vector<std::size_t>> neighbors = build_neighbors(words);
        std::vector<int> distance(words.size(), unvisited_distance);
        std::vector<std::vector<std::size_t>> parents(words.size());
        std::queue<std::size_t> pending;
        distance.at(start_index) = 0;
        pending.push(start_index);

        while (!pending.empty()) {
            const std::size_t current = pending.front();
            pending.pop();
            const int next_distance = distance.at(current) + 1;
            for (const std::size_t neighbor : neighbors.at(current)) {
                if (distance.at(neighbor) == unvisited_distance) {
                    distance.at(neighbor) = next_distance;
                    pending.push(neighbor);
                }
                if (distance.at(neighbor) == next_distance) {
                    parents.at(neighbor).push_back(current);
                }
            }
        }

        if (distance.at(end_index) == unvisited_distance) {
            return {};
        }

        std::vector<std::vector<std::string>> results;
        std::vector<std::size_t> reversed_path;
        collect_paths(end_index, start_index, parents, words, reversed_path, results);

        return results;
    }
};

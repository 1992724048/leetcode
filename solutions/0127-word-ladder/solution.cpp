#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

constexpr char wildcard = '*';
constexpr int unreachable_distance = 0;
constexpr int start_distance = 1;

auto pattern_of(const std::string& word, std::size_t position) -> std::string {
    std::string pattern = word;
    pattern.at(position) = wildcard;
    return pattern;
}

}  // namespace

class Solution {
public:
    auto ladderLength(std::string beginWord, std::string endWord, std::vector<std::string>& wordList) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value string parameters
        std::unordered_map<std::string, std::size_t> index_by_word;
        for (std::size_t index = 0; index < wordList.size(); ++index) {
            index_by_word.emplace(wordList.at(index), index);
        }

        const auto end_entry = index_by_word.find(endWord);
        if (end_entry == index_by_word.end()) {
            return unreachable_distance;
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
            return start_distance;
        }

        std::unordered_map<std::string, std::vector<std::size_t>> pattern_buckets;
        for (std::size_t word_index = 0; word_index < words.size(); ++word_index) {
            const std::string& word = words.at(word_index);
            for (std::size_t position = 0; position < word.size(); ++position) {
                pattern_buckets[pattern_of(word, position)].push_back(word_index);
            }
        }

        std::vector<int> distance(words.size(), unreachable_distance);
        std::vector<std::size_t> queue;
        queue.reserve(words.size());
        distance.at(start_index) = start_distance;
        queue.push_back(start_index);

        for (std::size_t head = 0; head < queue.size(); ++head) {
            const std::size_t current = queue.at(head);
            const std::string& current_word = words.at(current);
            const int next_distance = distance.at(current) + 1;
            for (std::size_t position = 0; position < current_word.size(); ++position) {
                const auto bucket_entry = pattern_buckets.find(pattern_of(current_word, position));
                if (bucket_entry == pattern_buckets.end()) {
                    continue;
                }

                for (const std::size_t neighbor : bucket_entry->second) {
                    if (distance.at(neighbor) != unreachable_distance) {
                        continue;
                    }
                    distance.at(neighbor) = next_distance;
                    if (neighbor == end_index) {
                        return next_distance;
                    }
                    queue.push_back(neighbor);
                }

                pattern_buckets.erase(bucket_entry);
            }
        }

        return unreachable_distance;
    }
};

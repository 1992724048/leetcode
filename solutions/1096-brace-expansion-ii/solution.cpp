#include <cstddef>
#include <set>
#include <string>
#include <string_view>
#include <vector>

namespace {

using WordSet = std::set<std::string>;

auto concatenate(const WordSet& left, const WordSet& right) -> WordSet {  // NOLINT(bugprone-easily-swappable-parameters): prefix set must come before suffix set
    WordSet merged;
    for (const std::string& prefix : left) {
        for (const std::string& suffix : right) {
            merged.insert(prefix + suffix);
        }
    }
    return merged;
}

auto parse_union(std::string_view expression, std::size_t& pos) -> WordSet;

auto parse_sequence(std::string_view expression, std::size_t& pos) -> WordSet {
    WordSet sequence{std::string()};
    while (pos < expression.size() && expression[pos] != '}' && expression[pos] != ',') {
        WordSet factor;
        if (expression[pos] == '{') {
            ++pos;
            factor = parse_union(expression, pos);
            ++pos;
        } else {
            factor.insert(std::string(1, expression[pos]));
            ++pos;
        }
        sequence = concatenate(sequence, factor);
    }
    return sequence;
}

auto parse_union(std::string_view expression, std::size_t& pos) -> WordSet {
    WordSet alternatives;
    while (true) {
        WordSet sequence = parse_sequence(expression, pos);
        alternatives.merge(sequence);
        if (pos < expression.size() && expression[pos] == ',') {
            ++pos;
            continue;
        }
        break;
    }
    return alternatives;
}

}  // namespace

class Solution {
public:
    auto braceExpansionII(std::string expression) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        std::size_t pos = 0;
        const WordSet words = parse_union(expression, pos);
        std::vector<std::string> sorted_words(words.begin(), words.end());
        return sorted_words;
    }
};

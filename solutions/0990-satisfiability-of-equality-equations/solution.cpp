#include <array>
#include <cstddef>
#include <string>
#include <vector>

namespace {

constexpr std::size_t alphabet_size = 26;

class DisjointSet {
public:
    DisjointSet() {
        for (std::size_t index = 0; index < parent_.size(); ++index) {
            parent_.at(index) = static_cast<int>(index);
        }
    }

    auto find(int value) -> int {
        const auto index = static_cast<std::size_t>(value);
        if (parent_.at(index) != value) {
            parent_.at(index) = find(parent_.at(index));
        }
        return parent_.at(index);
    }

    auto unite(int first, int second) -> void {  // NOLINT(bugprone-easily-swappable-parameters): the two variables come in equation order
        const int first_root = find(first);
        const int second_root = find(second);
        if (first_root != second_root) {
            parent_.at(static_cast<std::size_t>(first_root)) = second_root;
        }
    }

private:
    std::array<int, alphabet_size> parent_{};
};

}  // namespace

class Solution {
public:
    auto equationsPossible(std::vector<std::string>& equations) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        DisjointSet groups;
        for (const std::string& equation : equations) {
            if (equation[1] == '=') {
                groups.unite(equation[0] - 'a', equation[3] - 'a');
            }
        }

        for (const std::string& equation : equations) {
            if (equation[1] == '!' && groups.find(equation[0] - 'a') == groups.find(equation[3] - 'a')) {
                return false;
            }
        }

        return true;
    }
};

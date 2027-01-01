#include <cstddef>
#include <string>

namespace {

auto resolve_backspace(const std::string& text, int index) -> int {
    int pending = 0;
    while (index >= 0) {
        if (text[static_cast<std::size_t>(index)] == '#') {
            ++pending;
        } else if (pending > 0) {
            --pending;
        } else {
            return index;
        }
        --index;
    }

    return -1;
}

}  // namespace

class Solution {
public:
    auto backspaceCompare(std::string first, std::string second) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        int first_index = static_cast<int>(first.size()) - 1;
        int second_index = static_cast<int>(second.size()) - 1;

        while (first_index >= 0 || second_index >= 0) {
            first_index = resolve_backspace(first, first_index);
            second_index = resolve_backspace(second, second_index);
            if (first_index < 0 || second_index < 0) {
                return first_index < 0 && second_index < 0;
            }
            if (first[first_index] != second[second_index]) {
                return false;
            }
            --first_index;
            --second_index;
        }

        return true;
    }
};

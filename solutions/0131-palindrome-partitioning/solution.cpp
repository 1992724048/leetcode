#include <cstddef>
#include <string>
#include <vector>

namespace {

auto build_palindrome_table(const std::string& text) -> std::vector<std::vector<bool>> {
    const std::size_t length = text.size();
    std::vector<std::vector<bool>> palindrome(length, std::vector<bool>(length, false));

    for (std::size_t left = length; left-- > 0;) {
        for (std::size_t right = left; right < length; ++right) {
            if (text[left] == text[right] && (right - left < 2 || palindrome[left + 1][right - 1])) {
                palindrome[left][right] = true;
            }
        }
    }

    return palindrome;
}

auto collect_partitions(const std::string& text, std::size_t start, const std::vector<std::vector<bool>>& palindrome,
                        std::vector<std::string>& current, std::vector<std::vector<std::string>>& partitions) -> void {
    if (start == text.size()) {
        partitions.push_back(current);
        return;
    }

    for (std::size_t end = start; end < text.size(); ++end) {
        if (!palindrome[start][end]) {
            continue;
        }

        current.push_back(text.substr(start, end - start + 1));
        collect_partitions(text, end + 1, palindrome, current, partitions);
        current.pop_back();
    }
}

}  // namespace

class Solution {
public:
    auto partition(std::string text) -> std::vector<std::vector<std::string>> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value string parameter
        const std::vector<std::vector<bool>> palindrome = build_palindrome_table(text);
        std::vector<std::vector<std::string>> partitions;
        std::vector<std::string> current;

        collect_partitions(text, 0, palindrome, current, partitions);

        return partitions;
    }
};

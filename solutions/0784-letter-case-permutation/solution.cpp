#include <cstddef>
#include <string>
#include <vector>

namespace {

void expand_case_variants(std::string& current, std::size_t index, std::vector<std::string>& results) {
    if (index == current.size()) {
        results.push_back(current);
        return;
    }

    const char character = current[index];
    const bool is_lower = character >= 'a' && character <= 'z';
    const bool is_upper = character >= 'A' && character <= 'Z';
    if (!is_lower && !is_upper) {
        expand_case_variants(current, index + 1, results);
        return;
    }

    current[index] = is_lower ? static_cast<char>(character - 'a' + 'A') : static_cast<char>(character - 'A' + 'a');
    expand_case_variants(current, index + 1, results);
    current[index] = character;
    expand_case_variants(current, index + 1, results);
}

}  // namespace

class Solution {
public:
    auto letterCasePermutation(std::string s) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template fixes the non-static member signature, by-value parameter and parameter name s
        std::vector<std::string> results;
        expand_case_variants(s, 0, results);
        return results;
    }
};

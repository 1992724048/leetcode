#include <algorithm>
#include <cstddef>
#include <string>

namespace {

constexpr int min_length = 6;
constexpr int max_length = 20;

auto count_missing_types(const std::string& password) -> int {
    bool has_lower = false;
    bool has_upper = false;
    bool has_digit = false;
    for (const char symbol : password) {
        has_lower = has_lower || (symbol >= 'a' && symbol <= 'z');
        has_upper = has_upper || (symbol >= 'A' && symbol <= 'Z');
        has_digit = has_digit || (symbol >= '0' && symbol <= '9');
    }

    return static_cast<int>(!has_lower) + static_cast<int>(!has_upper) + static_cast<int>(!has_digit);
}

}  // namespace

class Solution {
public:
    auto strongPasswordChecker(std::string password) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and by-value parameter
        const auto length = static_cast<int>(password.size());
        const int missing_types = count_missing_types(password);
        if (length < min_length) {
            return std::max(min_length - length, missing_types);
        }

        int total_replacements = 0;
        int mod_zero_runs = 0;
        int mod_one_runs = 0;
        for (std::size_t start = 0; start < password.size();) {
            auto end = start + 1;
            while (end < password.size() && password[end] == password[start]) {
                ++end;
            }

            const auto run_length = static_cast<int>(end - start);
            total_replacements += run_length / 3;
            if (run_length >= 3 && run_length % 3 == 0) {
                ++mod_zero_runs;
            }
            if (run_length >= 4 && run_length % 3 == 1) {
                ++mod_one_runs;
            }

            start = end;
        }

        if (length <= max_length) {
            return std::max(total_replacements, missing_types);
        }

        const auto deletions = length - max_length;
        auto deletion_budget = deletions;
        auto saved_replacements = 0;

        // A run of length 3m can drop one replacement with a single deletion; 3m+1 runs need two.
        const auto cost_one_savings = std::min(deletion_budget, mod_zero_runs);
        saved_replacements += cost_one_savings;
        deletion_budget -= cost_one_savings;

        const auto cost_two_savings = std::min(deletion_budget / 2, mod_one_runs);
        saved_replacements += cost_two_savings;
        deletion_budget -= 2 * cost_two_savings;

        const auto cost_three_savings = std::min(deletion_budget / 3, total_replacements - saved_replacements);
        saved_replacements += cost_three_savings;

        const auto remaining_replacements = total_replacements - saved_replacements;
        return deletions + std::max(remaining_replacements, missing_types);
    }
};

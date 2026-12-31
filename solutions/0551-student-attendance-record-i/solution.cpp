#include <algorithm>
#include <string>

namespace {

constexpr int max_absent_days = 1;
constexpr const char* late_streak_pattern = "LLL";

}  // namespace

class Solution {
public:
    auto checkRecord(std::string s) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,performance-unnecessary-value-param): LeetCode template fixes the non-static signature, the parameter name, and the by-value string parameter
        const auto absent_count = std::count(s.begin(), s.end(), 'A');
        const bool has_long_late_streak = s.find(late_streak_pattern) != std::string::npos;

        return absent_count <= max_absent_days && !has_long_late_streak;
    }
};

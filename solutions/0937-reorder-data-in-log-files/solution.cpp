#include <algorithm>
#include <cctype>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

class Solution {
public:
    auto reorderLogFiles(std::vector<std::string>& logs) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> letter_logs;
        std::vector<std::string> digit_logs;

        for (const std::string& log : logs) {
            const std::size_t space = log.find(' ');
            const bool is_digit = std::isdigit(static_cast<unsigned char>(log[space + 1])) != 0;
            if (is_digit) {
                digit_logs.push_back(log);
            } else {
                letter_logs.push_back(log);
            }
        }

        std::ranges::stable_sort(letter_logs, [](const std::string& left, const std::string& right) -> bool {
            const std::size_t left_space = left.find(' ');
            const std::size_t right_space = right.find(' ');
            const auto left_content = std::string_view(left).substr(left_space + 1);
            const auto right_content = std::string_view(right).substr(right_space + 1);
            if (left_content != right_content) {
                return left_content < right_content;
            }

            const auto left_identifier = std::string_view(left).substr(0, left_space);
            const auto right_identifier = std::string_view(right).substr(0, right_space);
            return left_identifier < right_identifier;
        });

        letter_logs.insert(letter_logs.end(), digit_logs.begin(), digit_logs.end());
        return letter_logs;
    }
};

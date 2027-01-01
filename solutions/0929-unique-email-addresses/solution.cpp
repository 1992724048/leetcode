#include <cstddef>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

class Solution {
public:
    auto numUniqueEmails(std::vector<std::string>& emails) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::unordered_set<std::string> unique;

        for (const std::string& email : emails) {
            const std::size_t at_position = email.find('@');
            std::string normalized;
            for (std::size_t index = 0; index < at_position; ++index) {
                const char symbol = email[index];
                if (symbol == '+') {
                    break;
                }
                if (symbol != '.') {
                    normalized.push_back(symbol);
                }
            }

            normalized.append(email, at_position, std::string::npos);
            unique.insert(std::move(normalized));
        }

        return static_cast<int>(unique.size());
    }
};

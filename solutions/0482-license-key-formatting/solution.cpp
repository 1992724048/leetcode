#include <cctype>
#include <cstddef>
#include <string>

class Solution {
public:
    auto licenseKeyFormatting(std::string s, int k) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length,performance-unnecessary-value-param): LeetCode template fixes the non-static member signature and parameter names
        std::string cleaned;
        cleaned.reserve(s.size());
        for (const char symbol : s) {
            if (symbol != '-') {
                cleaned.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(symbol))));
            }
        }

        if (cleaned.empty()) {
            return {};
        }

        const auto group_size = static_cast<std::size_t>(k);
        const std::size_t remainder = cleaned.size() % group_size;
        const std::size_t first_size = (remainder == 0) ? group_size : remainder;

        std::string formatted;
        formatted.reserve(cleaned.size() + ((cleaned.size() - 1) / group_size));
        formatted.append(cleaned, 0, first_size);
        for (std::size_t pos = first_size; pos < cleaned.size(); pos += group_size) {
            formatted.push_back('-');
            formatted.append(cleaned, pos, group_size);
        }

        return formatted;
    }
};

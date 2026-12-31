#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto convert(std::string text, int num_rows) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        if (num_rows == 1) {
            return text;
        }

        const auto row_count = static_cast<std::size_t>(num_rows);
        const std::size_t cycle_length = 2 * (row_count - 1);
        std::vector<std::string> rows(row_count);

        for (std::size_t index = 0; index < text.size(); ++index) {
            const std::size_t offset = index % cycle_length;
            const std::size_t row_index = offset < row_count ? offset : cycle_length - offset;
            rows[row_index].push_back(text[index]);
        }

        std::string result;
        result.reserve(text.size());
        for (const std::string& row_text : rows) {
            result += row_text;
        }

        return result;
    }
};

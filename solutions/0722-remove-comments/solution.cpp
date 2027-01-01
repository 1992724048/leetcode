#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto removeComments(std::vector<std::string>& source) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<std::string> stripped;
        std::string current_line;
        bool inside_block = false;
        for (const std::string& line : source) {
            std::size_t position = 0;
            while (position < line.size()) {
                const bool has_next = position + 1 < line.size();
                if (!inside_block && has_next && line[position] == '/' && line[position + 1] == '*') {
                    inside_block = true;
                    position += 2;
                } else if (inside_block && has_next && line[position] == '*' && line[position + 1] == '/') {
                    inside_block = false;
                    position += 2;
                } else if (!inside_block && has_next && line[position] == '/' && line[position + 1] == '/') {
                    break;
                } else if (inside_block) {
                    ++position;
                } else {
                    current_line.push_back(line[position]);
                    ++position;
                }
            }

            if (!inside_block && !current_line.empty()) {
                stripped.push_back(current_line);
                current_line.clear();
            }
        }

        return stripped;
    }
};

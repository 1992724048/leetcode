#include <string>

class Solution {
public:
    auto alphabetBoardPath(std::string target) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr int kColumns = 5;
        std::string path;
        int current_row = 0;
        int current_column = 0;

        for (const char letter : target) {
            const int flat_index = static_cast<int>(letter - 'a');
            const int target_row = flat_index / kColumns;
            const int target_column = flat_index % kColumns;

            // Move up and left first so the cursor never leaves the board at the short bottom row.
            while (current_row > target_row) {
                path.push_back('U');
                --current_row;
            }
            while (current_column > target_column) {
                path.push_back('L');
                --current_column;
            }
            while (current_row < target_row) {
                path.push_back('D');
                ++current_row;
            }
            while (current_column < target_column) {
                path.push_back('R');
                ++current_column;
            }

            path.push_back('!');
        }

        return path;
    }
};

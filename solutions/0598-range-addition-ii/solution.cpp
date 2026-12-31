#include <algorithm>
#include <vector>

class Solution {
public:
    auto maxCount(int rows, int columns, std::vector<std::vector<int>>& ops) -> int {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template requires a non-static member function with two dimension parameters
        int min_rows = rows;
        int min_columns = columns;

        for (const std::vector<int>& operation : ops) {
            min_rows = std::min(min_rows, operation[0]);
            min_columns = std::min(min_columns, operation[1]);
        }

        return min_rows * min_columns;
    }
};

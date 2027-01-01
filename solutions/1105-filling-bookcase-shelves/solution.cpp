#include <algorithm>
#include <cstddef>
#include <limits>
#include <vector>

class Solution {
public:
    auto minHeightShelves(std::vector<std::vector<int>>& books, int shelf_width) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t book_count = books.size();
        std::vector<int> best(book_count + 1, std::numeric_limits<int>::max());
        best[0] = 0;
        for (std::size_t end = 1; end <= book_count; ++end) {
            int shelf_height = 0;
            int shelf_used_width = 0;
            for (std::size_t start = end; start-- > 0;) {
                shelf_used_width += books[start][0];
                if (shelf_used_width > shelf_width) {
                    break;
                }
                shelf_height = std::max(shelf_height, books[start][1]);
                best[end] = std::min(best[end], best[start] + shelf_height);
            }
        }

        return best[book_count];
    }
};

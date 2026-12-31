#include <cstddef>
#include <numeric>
#include <vector>

class Solution {
public:
    auto hIndex(std::vector<int>& citations) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int paper_count = static_cast<int>(citations.size());
        int low = 0;
        int high = paper_count - 1;
        int h_index = 0;

        while (low <= high) {
            const int middle = std::midpoint(low, high);
            const int cited_papers = paper_count - middle;
            if (citations[static_cast<std::size_t>(middle)] >= cited_papers) {
                h_index = cited_papers;
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }

        return h_index;
    }
};

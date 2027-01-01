#include <cstddef>
#include <utility>
#include <vector>

class Solution {
public:
    auto prevPermOpt1(std::vector<int>& arr) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = arr.size();
        std::size_t pivot = count;
        for (std::size_t index = count - 1; index > 0; --index) {
            if (arr[index - 1] > arr[index]) {
                pivot = index - 1;
                break;
            }
        }

        if (pivot == count) {
            return arr;
        }

        std::size_t swap_index = pivot + 1;
        for (std::size_t index = pivot + 1; index < count; ++index) {
            if (arr[index] < arr[pivot] && arr[index] > arr[swap_index]) {
                swap_index = index;
            }
        }

        std::swap(arr[pivot], arr[swap_index]);
        return arr;
    }
};

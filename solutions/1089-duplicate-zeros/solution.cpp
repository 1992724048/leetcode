#include <cstddef>
#include <vector>

class Solution {
public:
    auto duplicateZeros(std::vector<int>& arr) -> void {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int length = static_cast<int>(arr.size());
        int zero_count = 0;
        for (const int value : arr) {
            if (value == 0) {
                ++zero_count;
            }
        }

        int write = length + zero_count - 1;
        for (int read = length - 1; read >= 0; --read) {
            const auto read_index = static_cast<std::size_t>(read);
            if (write >= 0 && write < length) {
                arr[static_cast<std::size_t>(write)] = arr[read_index];
            }
            if (arr[read_index] == 0) {
                --write;
                if (write >= 0 && write < length) {
                    arr[static_cast<std::size_t>(write)] = 0;
                }
            }
            --write;
        }
    }
};

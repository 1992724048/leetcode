#include <algorithm>
#include <cstddef>
#include <vector>

class Solution {
public:
    auto addNegabinary(std::vector<int>& arr1, std::vector<int>& arr2) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        std::vector<int> digits;
        digits.reserve(std::max(arr1.size(), arr2.size()) + 2);

        const std::size_t max_length = std::max(arr1.size(), arr2.size());
        int carry = 0;
        for (std::size_t offset = 0; offset < max_length || carry != 0; ++offset) {
            int sum = carry;
            if (offset < arr1.size()) {
                sum += arr1[arr1.size() - 1 - offset];
            }
            if (offset < arr2.size()) {
                sum += arr2[arr2.size() - 1 - offset];
            }

            const int digit = ((sum % 2) + 2) % 2;
            carry = (digit - sum) / 2;
            digits.push_back(digit);
        }

        while (digits.size() > 1 && digits.back() == 0) {
            digits.pop_back();
        }

        std::ranges::reverse(digits);
        return digits;
    }
};

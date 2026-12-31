#include <cstddef>
#include <string>

class Solution {
public:
    auto removeKdigits(std::string num, int k) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with parameters named num and k
        std::string smallest;
        smallest.reserve(num.size());

        for (const char digit : num) {
            while (k > 0 && !smallest.empty() && smallest.back() > digit) {
                smallest.pop_back();
                --k;
            }
            smallest.push_back(digit);
        }

        while (k > 0 && !smallest.empty()) {
            smallest.pop_back();
            --k;
        }

        std::size_t first_non_zero = 0;
        while (first_non_zero < smallest.size() && smallest.at(first_non_zero) == '0') {
            ++first_non_zero;
        }

        if (first_non_zero == smallest.size()) {
            return "0";
        }

        return smallest.substr(first_non_zero);
    }
};

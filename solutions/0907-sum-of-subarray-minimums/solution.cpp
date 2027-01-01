#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto sumSubarrayMins(std::vector<int>& arr) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        constexpr std::int64_t kModulus = 1'000'000'007;
        const std::size_t length = arr.size();
        std::vector<std::size_t> increasing;
        increasing.reserve(length);
        std::vector<std::int64_t> suffix_mins(length, 0);
        std::int64_t total = 0;

        for (std::size_t index = 0; index < length; ++index) {
            while (!increasing.empty() && arr[increasing.back()] >= arr[index]) {
                increasing.pop_back();
            }

            std::int64_t current = 0;
            if (increasing.empty()) {
                current = static_cast<std::int64_t>(arr[index]) * static_cast<std::int64_t>(index + 1);
            } else {
                const std::size_t previous = increasing.back();
                const auto span_contribution = static_cast<std::int64_t>(arr[index]) * static_cast<std::int64_t>(index - previous);
                current = suffix_mins[previous] + span_contribution;
            }

            suffix_mins[index] = current % kModulus;
            total = (total + suffix_mins[index]) % kModulus;
            increasing.push_back(index);
        }

        return static_cast<int>(total);
    }
};

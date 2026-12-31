#include <cstddef>
#include <cstdint>
#include <vector>

class Solution {
public:
    auto reversePairs(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        buffer_.resize(nums.size());

        return merge_count(nums, 0, static_cast<int>(nums.size()));
    }

private:
    [[nodiscard]] auto merge_count(std::vector<int>& nums, int begin, int end) -> int {
        if (end - begin <= 1) {
            return 0;
        }

        const int middle = begin + ((end - begin) / 2);
        int count = merge_count(nums, begin, middle) + merge_count(nums, middle, end);

        int right = middle;
        for (int left = begin; left < middle; ++left) {
            while (right < end && static_cast<std::int64_t>(nums.at(static_cast<std::size_t>(left)))
                    > (2 * static_cast<std::int64_t>(nums.at(static_cast<std::size_t>(right))))) {
                ++right;
            }
            count += right - middle;
        }

        int left = begin;
        right = middle;
        int write = begin;
        while (left < middle && right < end) {
            if (nums.at(static_cast<std::size_t>(left)) <= nums.at(static_cast<std::size_t>(right))) {
                buffer_.at(static_cast<std::size_t>(write)) = nums.at(static_cast<std::size_t>(left));
                ++left;
            } else {
                buffer_.at(static_cast<std::size_t>(write)) = nums.at(static_cast<std::size_t>(right));
                ++right;
            }
            ++write;
        }
        while (left < middle) {
            buffer_.at(static_cast<std::size_t>(write)) = nums.at(static_cast<std::size_t>(left));
            ++left;
            ++write;
        }
        while (right < end) {
            buffer_.at(static_cast<std::size_t>(write)) = nums.at(static_cast<std::size_t>(right));
            ++right;
            ++write;
        }

        for (int index = begin; index < end; ++index) {
            nums.at(static_cast<std::size_t>(index)) = buffer_.at(static_cast<std::size_t>(index));
        }

        return count;
    }

    std::vector<int> buffer_;
};

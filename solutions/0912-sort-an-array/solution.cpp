#include <cstddef>
#include <vector>

class Solution {
public:
    auto sortArray(std::vector<int>& nums) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> buffer(nums.size());
        merge_sort(nums, buffer, 0, nums.size());
        return nums;
    }

private:
    static auto merge_sort(std::vector<int>& nums, std::vector<int>& buffer, std::size_t left, std::size_t right) -> void {  // NOLINT(bugprone-easily-swappable-parameters): internal helper receives the ordered range bounds left then right
        if (right - left <= 1) {
            return;
        }

        const std::size_t middle = left + ((right - left) / 2);
        merge_sort(nums, buffer, left, middle);
        merge_sort(nums, buffer, middle, right);
        merge_halves(nums, buffer, left, middle, right);
    }

    static auto merge_halves(std::vector<int>& nums, std::vector<int>& buffer, std::size_t left, std::size_t middle, std::size_t right) -> void {  // NOLINT(bugprone-easily-swappable-parameters): internal helper receives the ordered range bounds left, middle, right
        std::size_t first = left;
        std::size_t second = middle;
        std::size_t output = left;

        while (first < middle && second < right) {
            if (nums[first] <= nums[second]) {
                buffer[output] = nums[first];
                ++first;
            } else {
                buffer[output] = nums[second];
                ++second;
            }
            ++output;
        }

        while (first < middle) {
            buffer[output] = nums[first];
            ++first;
            ++output;
        }

        while (second < right) {
            buffer[output] = nums[second];
            ++second;
            ++output;
        }

        for (std::size_t index = left; index < right; ++index) {
            nums[index] = buffer[index];
        }
    }
};

#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>

namespace {

auto max_subsequence(const std::vector<int>& numbers, std::size_t length) -> std::vector<int> {
    std::size_t remaining_drops = numbers.size() - length;
    std::vector<int> chosen;
    for (const int number : numbers) {
        while (remaining_drops > 0 && !chosen.empty() && chosen.back() < number) {
            chosen.pop_back();
            remaining_drops -= 1;
        }
        chosen.push_back(number);
    }
    chosen.resize(length);
    return chosen;
}

auto suffix_is_greater(const std::vector<int>& greater, std::size_t greater_pos,
    const std::vector<int>& other, std::size_t other_pos) -> bool {
    while (greater_pos < greater.size() && other_pos < other.size()
        && greater[greater_pos] == other[other_pos]) {
        greater_pos += 1;
        other_pos += 1;
    }
    if (other_pos == other.size()) {
        return greater_pos < greater.size();
    }
    if (greater_pos == greater.size()) {
        return false;
    }
    return greater[greater_pos] > other[other_pos];
}

auto merge_sequences(const std::vector<int>& first, const std::vector<int>& second) -> std::vector<int> {  // NOLINT(bugprone-easily-swappable-parameters): the merge order matches the caller's first/second array order
    std::vector<int> merged;
    merged.reserve(first.size() + second.size());
    std::size_t first_pos = 0;
    std::size_t second_pos = 0;
    while (first_pos < first.size() && second_pos < second.size()) {
        if (suffix_is_greater(first, first_pos, second, second_pos)) {
            merged.push_back(first[first_pos]);
            first_pos += 1;
        } else {
            merged.push_back(second[second_pos]);
            second_pos += 1;
        }
    }
    while (first_pos < first.size()) {
        merged.push_back(first[first_pos]);
        first_pos += 1;
    }
    while (second_pos < second.size()) {
        merged.push_back(second[second_pos]);
        second_pos += 1;
    }
    return merged;
}

}  // namespace

class Solution {
public:
    auto maxNumber(std::vector<int>& nums1, std::vector<int>& nums2, int k) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature, parameter names and order
        const auto target = static_cast<std::size_t>(k);
        const std::size_t first_min = target > nums2.size() ? target - nums2.size() : 0;
        const std::size_t first_max = std::min(target, nums1.size());
        std::vector<int> best;
        for (std::size_t take = first_min; take <= first_max; ++take) {
            const std::vector<int> first_part = max_subsequence(nums1, take);
            const std::vector<int> second_part = max_subsequence(nums2, target - take);
            std::vector<int> merged = merge_sequences(first_part, second_part);
            if (best.empty() || std::ranges::lexicographical_compare(best, merged)) {
                best = std::move(merged);
            }
        }
        return best;
    }
};

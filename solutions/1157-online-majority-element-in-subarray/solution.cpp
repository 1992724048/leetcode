#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <vector>

class MajorityChecker {
public:
    explicit MajorityChecker(std::vector<int>& arr) {
        const std::size_t count = arr.size();
        while (leaf_count_ < count) {
            leaf_count_ *= 2;
        }

        tree_.assign(leaf_count_ * 2, Candidate{.value = 0, .count = 0});
        for (std::size_t index = 0; index < count; ++index) {
            const int value = arr[index];
            tree_[leaf_count_ + index] = Candidate{.value = value, .count = 1};
            positions_[value].push_back(static_cast<int>(index));
        }
        for (std::size_t node = leaf_count_ - 1; node > 0; --node) {
            tree_[node] = merge_candidates(tree_[node * 2], tree_[(node * 2) + 1]);
        }
    }

    auto query(int left, int right, int threshold) -> int {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (left, right, threshold) parameter order
        const int candidate = query_candidate(left, right);
        if (candidate == 0) {
            return -1;
        }

        const auto found = positions_.find(candidate);
        if (found == positions_.end()) {
            return -1;
        }

        const std::vector<int>& occurrences = found->second;
        const auto first = std::ranges::lower_bound(occurrences, left);
        const auto last = std::ranges::upper_bound(occurrences, right);
        const int occurrences_in_range = static_cast<int>(last - first);

        return occurrences_in_range >= threshold ? candidate : -1;
    }

private:
    struct Candidate {
        int value;
        int count;
    };

    [[nodiscard]] static auto merge_candidates(Candidate first, Candidate second) -> Candidate {
        if (first.count == 0) {
            return second;
        }
        if (second.count == 0) {
            return first;
        }
        if (first.value == second.value) {
            return Candidate{.value = first.value, .count = first.count + second.count};
        }
        if (first.count > second.count) {
            return Candidate{.value = first.value, .count = first.count - second.count};
        }
        if (second.count > first.count) {
            return Candidate{.value = second.value, .count = second.count - first.count};
        }

        return Candidate{.value = 0, .count = 0};
    }

    [[nodiscard]] auto query_candidate(int left, int right) const -> int {  // NOLINT(bugprone-easily-swappable-parameters): callers pass the subarray bounds in (left, right) order
        const int leaf_count = static_cast<int>(leaf_count_);
        int low = leaf_count + left;
        int high = leaf_count + right;
        Candidate left_result{.value = 0, .count = 0};
        Candidate right_result{.value = 0, .count = 0};

        while (low <= high) {
            if (low % 2 == 1) {
                left_result = merge_candidates(left_result, tree_[static_cast<std::size_t>(low)]);
                ++low;
            }
            if (high % 2 == 0) {
                right_result = merge_candidates(tree_[static_cast<std::size_t>(high)], right_result);
                --high;
            }
            low /= 2;
            high /= 2;
        }

        return merge_candidates(left_result, right_result).value;
    }

    std::vector<Candidate> tree_;
    std::unordered_map<int, std::vector<int>> positions_;
    std::size_t leaf_count_ = 1;
};

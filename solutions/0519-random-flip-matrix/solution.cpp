#include <random>
#include <unordered_map>
#include <vector>

class Solution {
public:
    Solution(int rows, int cols)  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the two integer dimension parameters
        : total_cells_(rows * cols), remaining_(rows * cols), cols_(cols) {}

    auto flip() -> std::vector<int> {
        std::uniform_int_distribution<int> distribution(0, remaining_ - 1);
        const int picked = distribution(generator_);

        const auto picked_entry = mapping_.find(picked);
        const int actual = picked_entry == mapping_.end() ? picked : picked_entry->second;

        const int last = remaining_ - 1;
        int last_actual = last;
        const auto last_entry = mapping_.find(last);
        if (last_entry != mapping_.end()) {
            last_actual = last_entry->second;
        }
        if (picked != last) {
            mapping_[picked] = last_actual;
        }
        mapping_.erase(last);
        --remaining_;

        return {actual / cols_, actual % cols_};
    }

    auto reset() -> void {
        mapping_.clear();
        remaining_ = total_cells_;
    }

private:
    int total_cells_;
    int remaining_;
    int cols_;
    std::unordered_map<int, int> mapping_;
    std::mt19937 generator_{std::random_device{}()};
};

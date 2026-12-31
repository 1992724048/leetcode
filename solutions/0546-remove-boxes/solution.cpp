#include <algorithm>
#include <cstddef>
#include <ranges>
#include <vector>

namespace {

class BoxRemover {
    struct Workspace {
        const int* weights;
        const int* previous_same;
        const int* chain_positions;
        const int* chain_tails;
        const std::size_t* capacity;
        const std::size_t* chain_bases;
        const std::size_t* chain_strides;
        std::size_t* chain_left_bases;
        const std::size_t* offset;
        int* memo;
    };

public:
    explicit BoxRemover(const std::vector<int>& boxes) {
        compress_runs(boxes);
        build_links_and_layout();
    }

    auto max_points() -> int {
        const int run_count = static_cast<int>(colors_.size());
        if (run_count == 0) {
            return 0;
        }

        const Workspace workspace{
            .weights = weights_.data(),
            .previous_same = previous_same_.data(),
            .chain_positions = chain_positions_.data(),
            .chain_tails = chain_tails_.data(),
            .capacity = capacity_.data(),
            .chain_bases = chain_bases_.data(),
            .chain_strides = chain_strides_.data(),
            .chain_left_bases = chain_left_bases_.data(),
            .offset = offset_.data(),
            .memo = memo_.data(),
        };

        for (int right = 0; right < run_count; ++right) {
            compute_right(workspace, right);
        }

        return workspace.memo[workspace.offset[static_cast<std::size_t>(run_count - 1)]];
    }

private:
    auto compute_right(const Workspace& workspace, int right) -> void {
        const auto right_index = static_cast<std::size_t>(right);
        const auto stride = workspace.capacity[right_index];
        int* const row = workspace.memo + workspace.offset[right_index];

        const int* previous_row = row;
        std::size_t previous_stride = stride;
        if (right > 0) {
            const auto previous_index = static_cast<std::size_t>(right - 1);
            previous_row = workspace.memo + workspace.offset[previous_index];
            previous_stride = workspace.capacity[previous_index];
        }

        build_chain(workspace, right, previous_row, previous_stride);

        int valid_entries = static_cast<int>(chain_positions_.size());
        for (int left = 0; left <= right; ++left) {
            const auto left_index = static_cast<std::size_t>(left);
            while (valid_entries > 0 && workspace.chain_positions[static_cast<std::size_t>(valid_entries - 1)] < left) {
                --valid_entries;
            }

            const int without_right = (left < right) ? previous_row[left_index * previous_stride] : 0;
            fill_state(workspace, left, right, row + (left_index * stride), without_right, valid_entries);
        }
    }

    auto build_chain(const Workspace& workspace, int right, const int* previous_row, std::size_t previous_stride) -> void {
        chain_positions_.clear();
        chain_bases_.clear();
        chain_strides_.clear();
        chain_tails_.clear();
        for (int split = workspace.previous_same[static_cast<std::size_t>(right)]; split >= 0;
             split = workspace.previous_same[static_cast<std::size_t>(split)]) {
            const auto split_index = static_cast<std::size_t>(split);
            chain_positions_.push_back(split);
            chain_bases_.push_back(workspace.offset[split_index]);
            chain_strides_.push_back(workspace.capacity[split_index]);
            chain_tails_.push_back(previous_row[(split_index + 1) * previous_stride]);
        }
    }

    static auto fill_state(const Workspace& workspace, int left, int right, int* state, int without_right, int valid_entries) -> void {  // NOLINT(bugprone-easily-swappable-parameters): private helper called from a single site with positional arguments
        const auto right_index = static_cast<std::size_t>(right);
        const auto stride = workspace.capacity[right_index];
        const int right_weight = workspace.weights[right_index];

        if (left == right) {
            for (std::size_t extra = 0; extra < stride; ++extra) {
                const int merged = static_cast<int>(extra) + right_weight;
                state[extra] = merged * merged;
            }
            return;
        }

        if (left + 1 == right) {
            const int left_weight = workspace.weights[static_cast<std::size_t>(left)];
            const int left_square = left_weight * left_weight;
            for (std::size_t extra = 0; extra < stride; ++extra) {
                const int merged = static_cast<int>(extra) + right_weight;
                state[extra] = (merged * merged) + left_square;
            }
            return;
        }

        const auto left_index = static_cast<std::size_t>(left);
        const std::size_t* const bases = workspace.chain_bases;
        const std::size_t* const strides = workspace.chain_strides;
        std::size_t* const left_bases = workspace.chain_left_bases;
        for (int entry = 0; entry < valid_entries; ++entry) {
            const auto entry_index = static_cast<std::size_t>(entry);
            left_bases[entry_index] = bases[entry_index] + (left_index * strides[entry_index]);
        }

        const int* const tails = workspace.chain_tails;
        const int* const memo = workspace.memo;
        for (std::size_t extra = 0; extra < stride; ++extra) {
            const int merged = static_cast<int>(extra) + right_weight;
            const auto merged_offset = static_cast<std::size_t>(merged);
            int best = (merged * merged) + without_right;
            for (int entry = 0; entry < valid_entries; ++entry) {
                const auto entry_index = static_cast<std::size_t>(entry);
                const int merged_points = memo[left_bases[entry_index] + merged_offset];
                const int candidate = merged_points + tails[entry_index];
                best = std::max(best, candidate);
            }
            state[extra] = best;
        }
    }

    auto compress_runs(const std::vector<int>& boxes) -> void {
        colors_.reserve(boxes.size());
        weights_.reserve(boxes.size());
        for (const int box : boxes) {
            if (!colors_.empty() && colors_.back() == box) {
                ++weights_.back();
                continue;
            }

            colors_.push_back(box);
            weights_.push_back(1);
        }
    }

    auto build_links_and_layout() -> void {
        const std::size_t run_count = colors_.size();
        previous_same_.assign(run_count, -1);
        if (run_count == 0) {
            return;
        }

        std::vector<int> distinct(colors_);
        std::ranges::sort(distinct);
        const auto unique_end = std::ranges::unique(distinct);
        distinct.erase(unique_end.begin(), unique_end.end());

        std::vector<std::size_t> slots(run_count, 0);
        for (std::size_t index = 0; index < run_count; ++index) {
            const auto position = std::ranges::lower_bound(distinct, colors_[index]);
            slots[index] = static_cast<std::size_t>(position - distinct.begin());
        }

        std::vector<int> last_position(distinct.size(), -1);
        for (std::size_t index = 0; index < run_count; ++index) {
            const std::size_t slot = slots[index];
            previous_same_[index] = last_position[slot];
            last_position[slot] = static_cast<int>(index);
        }

        capacity_.assign(run_count, 0);
        std::vector<int> suffix_weight(distinct.size(), 0);
        for (std::size_t reverse = run_count; reverse > 0; --reverse) {
            const std::size_t index = reverse - 1;
            const std::size_t slot = slots[index];
            capacity_[index] = static_cast<std::size_t>(suffix_weight[slot]) + 1;
            suffix_weight[slot] += weights_[index];
        }

        offset_.assign(run_count, 0);
        std::size_t total_states = 0;
        for (std::size_t index = 0; index < run_count; ++index) {
            offset_[index] = total_states;
            total_states += (index + 1) * capacity_[index];
        }

        memo_.assign(total_states, 0);
        chain_positions_.reserve(run_count);
        chain_bases_.reserve(run_count);
        chain_strides_.reserve(run_count);
        chain_tails_.reserve(run_count);
        chain_left_bases_.resize(run_count);
    }

    std::vector<int> colors_;
    std::vector<int> weights_;
    std::vector<int> previous_same_;
    std::vector<int> chain_positions_;
    std::vector<int> chain_tails_;
    std::vector<std::size_t> capacity_;
    std::vector<std::size_t> chain_bases_;
    std::vector<std::size_t> chain_strides_;
    std::vector<std::size_t> chain_left_bases_;
    std::vector<std::size_t> offset_;
    std::vector<int> memo_;
};

}  // namespace

class Solution {
public:
    auto removeBoxes(std::vector<int>& boxes) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        BoxRemover remover(boxes);

        return remover.max_points();
    }
};

#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

enum class VisitState : std::uint8_t {
    Unseen,
    Visiting,
    Finished,
};

}  // namespace

class Solution {
public:
    auto circularArrayLoop(std::vector<int>& nums) -> bool {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(nums.size());
        std::vector<VisitState> state(static_cast<std::size_t>(count), VisitState::Unseen);
        std::vector<int> enter_step(static_cast<std::size_t>(count), 0);
        const auto next_index = [count](int index, int step) -> int {
            return (((index + step) % count) + count) % count;
        };

        for (int start = 0; start < count; ++start) {
            if (state.at(static_cast<std::size_t>(start)) != VisitState::Unseen) {
                continue;
            }

            const bool forward = nums.at(static_cast<std::size_t>(start)) > 0;
            std::vector<int> walk;
            int current = start;
            while (state.at(static_cast<std::size_t>(current)) == VisitState::Unseen
                   && (nums.at(static_cast<std::size_t>(current)) > 0) == forward) {
                const auto position = static_cast<std::size_t>(current);
                state.at(position) = VisitState::Visiting;
                enter_step.at(position) = static_cast<int>(walk.size());
                walk.push_back(current);

                current = next_index(current, nums.at(position));
            }

            const auto final_position = static_cast<std::size_t>(current);
            if (state.at(final_position) == VisitState::Visiting && (nums.at(final_position) > 0) == forward) {
                const int cycle_length = static_cast<int>(walk.size()) - enter_step.at(final_position);
                if (cycle_length > 1) {
                    return true;
                }
            }

            for (const int index : walk) {
                state.at(static_cast<std::size_t>(index)) = VisitState::Finished;
            }
        }

        return false;
    }
};

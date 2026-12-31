#include <bit>
#include <cstdint>

class Solution {
public:
    auto flipLights(int n, int presses) -> int {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters, readability-identifier-length): LeetCode template fixes the non-static signature and parameter names
        constexpr int max_tracked_bulbs = 6;
        constexpr int mask_count = 16;
        const int tracked = n < max_tracked_bulbs ? n : max_tracked_bulbs;
        std::uint64_t seen = 0;
        int distinct = 0;

        for (int mask = 0; mask < mask_count; ++mask) {
            const int used = std::popcount(static_cast<unsigned>(mask));
            if (used > presses || ((presses - used) % 2) != 0) {
                continue;
            }

            const int state = state_for_mask(mask, tracked);
            const std::uint64_t slot = std::uint64_t{1} << state;
            if ((seen & slot) == 0) {
                seen |= slot;
                ++distinct;
            }
        }

        return distinct;
    }

private:
    static auto state_for_mask(const int mask, const int tracked) -> int {  // NOLINT(bugprone-easily-swappable-parameters): mask is the button subset and tracked is the bulb count
        int state = 0;
        for (int bulb = 0; bulb < tracked; ++bulb) {
            const int label = bulb + 1;
            int effects = 1;
            if (label % 2 == 0) {
                effects |= 2;
            } else {
                effects |= 4;
            }
            if (label % 3 == 1) {
                effects |= 1 << 3;
            }
            if (std::popcount(static_cast<unsigned>(mask & effects)) % 2 == 1) {
                state |= 1 << bulb;
            }
        }

        return state;
    }
};

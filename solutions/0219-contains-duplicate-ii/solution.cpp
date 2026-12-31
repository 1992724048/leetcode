#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

struct WindowSlot {
    int key;
    int last_index_plus_one;
};

inline constexpr std::uint32_t hash_seed_first = 0x7FEB352DU;
inline constexpr std::uint32_t hash_seed_second = 0x846CA68BU;
inline constexpr std::uint32_t hash_shift_wide = 16U;
inline constexpr std::uint32_t hash_shift_narrow = 15U;

auto hash_value(const int value) -> std::size_t {
    auto mixed = static_cast<std::uint32_t>(value);
    mixed ^= mixed >> hash_shift_wide;
    mixed *= hash_seed_first;
    mixed ^= mixed >> hash_shift_narrow;
    mixed *= hash_seed_second;
    mixed ^= mixed >> hash_shift_wide;
    return static_cast<std::size_t>(mixed);
}

}  // namespace

class Solution {
public:
    auto containsNearbyDuplicate(std::vector<int>& nums, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the non-static member signature and parameter name
        if (k <= 0 || nums.size() < 2) {
            return false;
        }

        const auto count = nums.size();
        const auto window_limit = static_cast<std::size_t>(k);

        auto capacity = std::size_t{4};
        while (capacity < count * 2) {
            capacity <<= 1U;
        }

        std::vector<WindowSlot> table(capacity);
        const auto mask = capacity - 1;

        for (std::size_t index = 0; index < count; ++index) {
            const int value = nums[index];
            auto slot_index = hash_value(value) & mask;

            while (true) {
                WindowSlot& slot = table[slot_index];
                if (slot.last_index_plus_one == 0) {
                    slot.key = value;
                    slot.last_index_plus_one = static_cast<int>(index) + 1;
                    break;
                }

                if (slot.key == value) {
                    const auto previous = static_cast<std::size_t>(slot.last_index_plus_one - 1);
                    if (index - previous <= window_limit) {
                        return true;
                    }

                    slot.last_index_plus_one = static_cast<int>(index) + 1;
                    break;
                }

                slot_index = (slot_index + 1) & mask;
            }
        }

        return false;
    }
};

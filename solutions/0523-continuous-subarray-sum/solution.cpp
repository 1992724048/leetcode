#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::uint32_t kEmptySlot = 0xFFFFFFFFU;
constexpr std::uint32_t kHashMultiplier = 2654435761U;
constexpr std::size_t kMinHashCapacity = 8;

struct HashLayout {
    std::uint32_t mask;
    std::uint32_t shift;
};

auto check_with_direct_table(const std::vector<int>& nums, std::uint32_t modulus) -> bool {
    std::vector<std::uint8_t> seen(modulus, 0);
    seen[0] = 1;

    std::uint32_t remainder = 0;
    std::uint32_t previous = 0;
    for (std::size_t index = 0; index < nums.size(); ++index) {
        const auto value = static_cast<std::uint32_t>(nums[index]);
        if (value < modulus) {
            remainder += value;
            if (remainder >= modulus) {
                remainder -= modulus;
            }
        } else {
            remainder = (remainder + value) % modulus;
        }
        if (index >= 1) {
            if (seen[remainder] != 0) {
                return true;
            }
            seen[previous] = 1;
        }
        previous = remainder;
    }

    return false;
}

auto check_with_hash_table(const std::vector<int>& nums, std::uint32_t modulus, HashLayout layout) -> bool {
    const std::size_t capacity = static_cast<std::size_t>(layout.mask) + 1;
    const std::uint32_t mask = layout.mask;
    const std::uint32_t shift = layout.shift;
    std::vector<std::uint32_t> slots(capacity, kEmptySlot);

    const auto contains = [&slots, mask, shift](std::uint32_t value) -> bool {
        std::size_t slot = (value * kHashMultiplier) >> shift;
        while (slots[slot] != kEmptySlot) {
            if (slots[slot] == value) {
                return true;
            }
            slot = (slot + 1) & mask;
        }
        return false;
    };
    const auto insert = [&slots, mask, shift](std::uint32_t value) -> void {
        std::size_t slot = (value * kHashMultiplier) >> shift;
        while (slots[slot] != kEmptySlot && slots[slot] != value) {
            slot = (slot + 1) & mask;
        }
        slots[slot] = value;
    };

    insert(0);
    std::uint32_t remainder = 0;
    std::uint32_t previous = 0;
    for (std::size_t index = 0; index < nums.size(); ++index) {
        const auto value = static_cast<std::uint32_t>(nums[index]);
        if (value < modulus) {
            remainder += value;
            if (remainder >= modulus) {
                remainder -= modulus;
            }
        } else {
            remainder = (remainder + value) % modulus;
        }
        if (index >= 1) {
            if (contains(remainder)) {
                return true;
            }
            insert(previous);
        }
        previous = remainder;
    }

    return false;
}

}  // namespace

class Solution {
public:
    auto checkSubarraySum(std::vector<int>& nums, int k) -> bool {  // NOLINT(readability-convert-member-functions-to-static,readability-non-const-parameter,readability-identifier-length): LeetCode template requires a non-static member function with parameter name k
        const std::size_t count = nums.size();
        if (count < 2) {
            return false;
        }
        if (k == 1) {
            return true;
        }

        std::size_t capacity = kMinHashCapacity;
        while (capacity < count * 2) {
            capacity <<= 1U;
        }

        const auto modulus = static_cast<std::uint32_t>(k);
        if (static_cast<std::uint64_t>(modulus) <= static_cast<std::uint64_t>(capacity) * 4) {
            return check_with_direct_table(nums, modulus);
        }

        const auto layout = HashLayout{
            .mask = static_cast<std::uint32_t>(capacity - 1),
            .shift = static_cast<std::uint32_t>(32 - std::countr_zero(static_cast<std::uint32_t>(capacity))),
        };
        return check_with_hash_table(nums, modulus, layout);
    }
};

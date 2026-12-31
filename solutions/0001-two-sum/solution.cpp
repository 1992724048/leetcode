#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <unordered_map>
#include <vector>

namespace {

constexpr std::size_t kHashTableSize = 65536;
constexpr std::size_t kCapacityFactor = 6;
constexpr std::size_t kMinHashCapacity = 16;
constexpr std::size_t kHashSlotBytes = 8;
constexpr std::size_t kCacheLineBytes = 64;
constexpr std::uint32_t kHashMultiplier = 2654435761U;
constexpr std::size_t kMaxStoredIndex = std::numeric_limits<std::uint16_t>::max();

struct HashSlot {
    int key = 0;
    std::uint16_t index = 0;
    std::uint16_t epoch = 0;
};

static_assert(sizeof(HashSlot) == kHashSlotBytes, "HashSlot must stay at 8 bytes");

alignas(kCacheLineBytes) std::array<HashSlot, kHashTableSize> g_hash_table{};
std::uint16_t g_hash_epoch = 0;

[[nodiscard]] auto hash_table_at(std::size_t index) -> HashSlot& {
    return *(g_hash_table.begin() + static_cast<std::ptrdiff_t>(index));
}

[[nodiscard]] auto hash_slot(int key, unsigned shift) -> std::size_t {
    return (static_cast<std::uint32_t>(key) * kHashMultiplier) >> shift;
}

[[nodiscard]] auto two_sum_unordered(const std::vector<int>& nums, int target) -> std::vector<int> {
    std::unordered_map<int, int> value_to_index;
    value_to_index.reserve(nums.size());

    for (std::size_t index = 0; index < nums.size(); ++index) {
        const int complement = target - nums[index];
        const auto match = value_to_index.find(complement);
        if (match != value_to_index.end()) {
            return {match->second, static_cast<int>(index)};
        }

        value_to_index.emplace(nums[index], static_cast<int>(index));
    }

    return {};
}

}  // namespace

class Solution {
public:
    auto twoSum(std::vector<int>& nums, int target) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        if (count > kMaxStoredIndex || count * kCapacityFactor > kHashTableSize) {
            return two_sum_unordered(nums, target);
        }

        ++g_hash_epoch;
        std::uint16_t epoch = g_hash_epoch;
        if (epoch == 0) {
            g_hash_table.fill(HashSlot{});
            g_hash_epoch = 1;
            epoch = 1;
        }

        std::size_t capacity = kMinHashCapacity;
        while (capacity < count * kCapacityFactor) {
            capacity <<= 1U;
        }
        const std::size_t mask = capacity - 1;
        const unsigned shift = 32U - static_cast<unsigned>(std::countr_zero(capacity));

        for (std::size_t index = 0; index < count; ++index) {
            const int value = nums[index];
            const int complement = target - value;

            std::size_t slot = hash_slot(complement, shift);
            for (;;) {
                const HashSlot& entry = hash_table_at(slot);
                if (entry.epoch != epoch) {
                    break;
                }
                if (entry.key == complement) {
                    return {static_cast<int>(entry.index), static_cast<int>(index)};
                }
                slot = (slot + 1) & mask;
            }

            slot = hash_slot(value, shift);
            for (;;) {
                HashSlot& entry = hash_table_at(slot);
                if (entry.epoch != epoch) {
                    entry = HashSlot{.key = value, .index = static_cast<std::uint16_t>(index), .epoch = epoch};
                    break;
                }
                if (entry.key == value) {
                    break;
                }
                slot = (slot + 1) & mask;
            }
        }

        return {};
    }
};

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <vector>

namespace {

// LeetCode constrains nums[i] to [-1e9, 1e9], so no bucket id reaches INT32_MIN.
constexpr std::int32_t EMPTY_KEY = std::numeric_limits<std::int32_t>::min();
constexpr std::uint64_t HASH_MULTIPLIER = 0x9E3779B97F4A7C15ULL;
constexpr std::uint64_t HASH_SHIFT = 32;
constexpr std::size_t MIN_CAPACITY = 16;
constexpr std::size_t MAX_TABLE_CAPACITY = 1U << 18U;
constexpr std::size_t RICH_SLOT_FACTOR = 16;

struct BucketEntry {
    std::int32_t key;
    std::int32_t value;
};

auto floor_div(std::int32_t dividend, std::int32_t divisor) -> std::int32_t {
    const std::int32_t quotient = dividend / divisor;
    return dividend % divisor < 0 ? quotient - 1 : quotient;
}

auto hash_bucket(std::int32_t bucket) -> std::size_t {
    std::uint64_t mixed = static_cast<std::uint64_t>(static_cast<std::uint32_t>(bucket)) * HASH_MULTIPLIER;
    mixed ^= mixed >> HASH_SHIFT;
    return static_cast<std::size_t>(mixed);
}

auto next_power_of_two(std::size_t value) -> std::size_t {
    std::size_t capacity = MIN_CAPACITY;
    while (capacity < value) {
        capacity <<= 1U;
    }
    return capacity;
}

class BucketWindow {
public:
    explicit BucketWindow(std::size_t max_entries) {
        const std::size_t baseline = next_power_of_two((max_entries + 1) * 2);
        const std::size_t rich = next_power_of_two((max_entries + 1) * RICH_SLOT_FACTOR);
        const std::size_t capacity = std::max(std::min(rich, MAX_TABLE_CAPACITY), baseline);

        mask_ = capacity - 1;
        keys_.assign(capacity, EMPTY_KEY);
        values_.resize(capacity);
    }

    auto find_value(std::int32_t bucket, std::int32_t& stored) const -> bool {
        std::size_t index = hash_bucket(bucket) & mask_;
        for (;;) {
            const std::int32_t key = keys_[index];
            if (key == EMPTY_KEY) {
                return false;
            }
            if (key == bucket) {
                stored = values_[index];
                return true;
            }
            index = (index + 1) & mask_;
        }
    }

    auto insert(BucketEntry entry) -> void {
        std::size_t index = hash_bucket(entry.key) & mask_;
        while (keys_[index] != EMPTY_KEY && keys_[index] != entry.key) {
            index = (index + 1) & mask_;
        }
        keys_[index] = entry.key;
        values_[index] = entry.value;
    }

    auto erase(std::int32_t bucket) -> void {
        std::size_t hole = hash_bucket(bucket) & mask_;
        while (keys_[hole] != EMPTY_KEY && keys_[hole] != bucket) {
            hole = (hole + 1) & mask_;
        }
        if (keys_[hole] == EMPTY_KEY) {
            return;
        }

        std::size_t next = (hole + 1) & mask_;
        while (keys_[next] != EMPTY_KEY) {
            const std::size_t home = hash_bucket(keys_[next]) & mask_;
            if (((hole - home) & mask_) < ((next - home) & mask_)) {
                keys_[hole] = keys_[next];
                values_[hole] = values_[next];
                hole = next;
            }
            next = (next + 1) & mask_;
        }
        keys_[hole] = EMPTY_KEY;
    }

private:
    std::vector<std::int32_t> keys_;
    std::vector<std::int32_t> values_;
    std::size_t mask_ = 0;
};

}  // namespace

class Solution {
public:
    auto containsNearbyAlmostDuplicate(std::vector<int>& nums, int indexDiff, int valueDiff) -> bool {  // NOLINT(readability-convert-member-functions-to-static, bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter names
        const std::size_t count = nums.size();
        if (count < 2 || indexDiff <= 0 || valueDiff < 0) {
            return false;
        }

        const auto window_limit = static_cast<std::size_t>(indexDiff);
        const auto max_gap = static_cast<std::int64_t>(valueDiff);
        if (window_limit == 1) {
            for (std::size_t index = 1; index < count; ++index) {
                const std::int64_t delta = static_cast<std::int64_t>(nums[index]) - nums[index - 1];
                if (delta >= -max_gap && delta <= max_gap) {
                    return true;
                }
            }
            return false;
        }

        // valueDiff <= 1e9 per constraints, so bucket_width fits in int32.
        const auto bucket_width = static_cast<std::int32_t>(max_gap + 1);
        const std::size_t max_entries = std::min(count, window_limit) + 1;

        BucketWindow window(max_entries);
        std::vector<std::int32_t> bucket_ids(count);
        for (std::size_t index = 0; index < count; ++index) {
            bucket_ids[index] = floor_div(static_cast<std::int32_t>(nums[index]), bucket_width);
        }

        for (std::size_t index = 0; index < count; ++index) {
            const auto value = static_cast<std::int64_t>(nums[index]);
            const std::int32_t bucket = bucket_ids[index];
            const auto lower_bucket = static_cast<std::int32_t>(static_cast<std::int64_t>(bucket) - 1);
            const auto upper_bucket = static_cast<std::int32_t>(static_cast<std::int64_t>(bucket) + 1);

            std::int32_t stored = 0;
            if (window.find_value(bucket, stored)) {
                return true;
            }
            if (window.find_value(lower_bucket, stored) && value - stored <= max_gap) {
                return true;
            }
            if (window.find_value(upper_bucket, stored) && stored - value <= max_gap) {
                return true;
            }

            window.insert(BucketEntry{.key = bucket, .value = nums[index]});
            if (index >= window_limit) {
                window.erase(bucket_ids[index - window_limit]);
            }
        }

        return false;
    }
};

#include <array>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <span>
#include <vector>

namespace {

constexpr int kMarkBlock = 8;
constexpr std::size_t kDummyCount = 64;
constexpr std::size_t kDummyMask = kDummyCount - 1;
constexpr int kScanBlock = 16;
constexpr int kScanWords = 8;
constexpr unsigned long long kSignBits = 0x8000000080000000ULL;

static_assert((kDummyCount & kDummyMask) == 0, "dummy count must be a power of two");
static_assert(kScanWords * 2 == kScanBlock, "each 64-bit word covers two int slots");

auto mark_present_branchy(std::span<int> data) -> void {
    const int count = static_cast<int>(data.size());
    int* const items = data.data();
    int base = 0;
    for (; base + kMarkBlock <= count; base += kMarkBlock) {
        std::array<int, kMarkBlock> values;
        int* const buffer = values.data();
        for (int offset = 0; offset < kMarkBlock; ++offset) {
            buffer[offset] = std::abs(items[base + offset]);
        }

        for (int offset = 0; offset < kMarkBlock; ++offset) {
            const int value = buffer[offset];
            if (value <= count) {
                items[value - 1] = -std::abs(items[value - 1]);
            }
        }
    }

    for (; base < count; ++base) {
        const int value = std::abs(items[base]);
        if (value <= count) {
            items[value - 1] = -std::abs(items[value - 1]);
        }
    }
}

auto mark_present_branchless(std::span<int> data) -> void {
    const int count = static_cast<int>(data.size());
    int* const items = data.data();
    std::array<int, kDummyCount> dummies{};
    int* const dummy_ptr = dummies.data();
    int base = 0;
    for (; base + kMarkBlock <= count; base += kMarkBlock) {
        std::array<int, kMarkBlock> values;
        int* const buffer = values.data();
        for (int offset = 0; offset < kMarkBlock; ++offset) {
            buffer[offset] = std::abs(items[base + offset]);
        }

        for (int offset = 0; offset < kMarkBlock; ++offset) {
            const int value = buffer[offset];
            const std::size_t dummy_index = static_cast<std::size_t>(base + offset) & kDummyMask;
            int* const slot = (value <= count) ? items + value - 1 : dummy_ptr + dummy_index;
            *slot = -std::abs(*slot);
        }
    }

    for (; base < count; ++base) {
        const int value = std::abs(items[base]);
        int* const slot = (value <= count) ? items + value - 1
                                           : dummy_ptr + (static_cast<std::size_t>(base) & kDummyMask);
        *slot = -std::abs(*slot);
    }
}

auto find_first_positive(std::span<const int> data, int sentinel) -> int {
    const int count = static_cast<int>(data.size());
    const int* const items = data.data();
    int index = 0;
    for (; index + kScanBlock <= count; index += kScanBlock) {
        std::array<unsigned long long, kScanWords> words;
        std::memcpy(words.data(), items + index, kScanBlock * sizeof(int));

        const unsigned long long merged = ((words[0] & words[1]) & (words[2] & words[3])) &
                                          ((words[4] & words[5]) & (words[6] & words[7]));
        if ((merged & kSignBits) != kSignBits) {
            for (int offset = 0; offset < kScanBlock; ++offset) {
                if (items[index + offset] > 0) {
                    return index + offset + 1;
                }
            }
        }
    }

    for (; index < count; ++index) {
        if (items[index] > 0) {
            return index + 1;
        }
    }

    return sentinel;
}

}  // namespace

class Solution {
public:
    auto firstMissingPositive(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int count = static_cast<int>(nums.size());
        const int sentinel = count + 1;
        int* const data = nums.data();

        int in_range_count = 0;
        for (int index = 0; index < count; ++index) {
            const int value = data[index];
            const bool in_range = value >= 1 && value <= count;
            data[index] = in_range ? value : sentinel;
            in_range_count += static_cast<int>(in_range);
        }

        if (in_range_count == 0) {
            return 1;
        }

        const int low_threshold = count / 16;
        const int high_threshold = count - (count / 8);
        if (in_range_count > low_threshold && in_range_count < high_threshold) {
            mark_present_branchless(nums);
        } else {
            mark_present_branchy(nums);
        }

        return find_first_positive(nums, sentinel);
    }
};

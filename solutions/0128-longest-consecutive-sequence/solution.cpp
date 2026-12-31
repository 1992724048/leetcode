#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>

namespace {

constexpr std::uint32_t kSignBit = 0x80000000U;
constexpr std::uint32_t kFullDigitMask = 0x7FFU;
constexpr std::uint32_t kTopDigitMask = 0x3FFU;
constexpr unsigned kDigitBits = 11U;
constexpr unsigned kTopPass = 2U;
constexpr std::size_t kBucketCount = 2048;
constexpr std::size_t kTopBucketCount = 1024;
constexpr std::uint32_t kOneDigitLimit = 1U << kDigitBits;
constexpr std::uint32_t kTwoDigitLimit = 1U << (kDigitBits * kTopPass);

auto required_passes(const std::uint32_t spread_bits) -> unsigned {
    if (spread_bits >= kTwoDigitLimit) {
        return 3;
    }
    if (spread_bits >= kOneDigitLimit) {
        return 2;
    }
    return 1;
}

struct RadixDigit {
    std::size_t bucket_count;
    std::uint32_t shift;
    std::uint32_t mask;
};

auto make_digit(const unsigned pass) -> RadixDigit {
    const std::uint32_t shift = pass * kDigitBits;
    if (pass == kTopPass) {
        return RadixDigit{.bucket_count = kTopBucketCount, .shift = shift, .mask = kTopDigitMask};
    }
    return RadixDigit{.bucket_count = kBucketCount, .shift = shift, .mask = kFullDigitMask};
}

auto scatter_pass(const std::uint32_t* source, std::uint32_t* target, const std::size_t count, const RadixDigit& digit, std::vector<std::size_t>& bucket_offsets) -> void {
    std::fill_n(bucket_offsets.begin(), digit.bucket_count, std::size_t{0});

    for (std::size_t idx = 0; idx < count; ++idx) {
        ++bucket_offsets[(source[idx] >> digit.shift) & digit.mask];
    }

    std::size_t offset = 0;
    for (std::size_t bucket = 0; bucket < digit.bucket_count; ++bucket) {
        const std::size_t bucket_size = bucket_offsets[bucket];
        bucket_offsets[bucket] = offset;
        offset += bucket_size;
    }

    for (std::size_t idx = 0; idx < count; ++idx) {
        const std::uint32_t value = source[idx];
        target[bucket_offsets[(value >> digit.shift) & digit.mask]++] = value;
    }
}

}  // namespace

class Solution {
public:
    auto longestConsecutive(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        if (count == 0) {
            return 0;
        }

        std::uint32_t spread_bits = 0;
        const std::uint32_t first_key = static_cast<std::uint32_t>(nums[0]) ^ kSignBit;
        for (const int value : nums) {
            spread_bits |= (static_cast<std::uint32_t>(value) ^ kSignBit) ^ first_key;
        }
        if (spread_bits == 0) {
            return 1;
        }

        const auto pass_count = required_passes(spread_bits);
        const auto storage = std::make_unique_for_overwrite<std::uint32_t[]>(count * 2);  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): runtime-sized radix buffer, zero-initialization is wasted work here
        std::uint32_t* source = storage.get();
        std::uint32_t* target = storage.get() + count;
        for (std::size_t idx = 0; idx < count; ++idx) {
            source[idx] = static_cast<std::uint32_t>(nums[idx]) ^ kSignBit;
        }

        std::vector<std::size_t> bucket_offsets(kBucketCount);
        for (unsigned pass = 0; pass < pass_count; ++pass) {
            scatter_pass(source, target, count, make_digit(pass), bucket_offsets);
            std::swap(source, target);
        }

        int longest = 1;
        int length = 1;
        for (std::size_t idx = 1; idx < count; ++idx) {
            const std::uint64_t diff = static_cast<std::uint64_t>(source[idx]) - static_cast<std::uint64_t>(source[idx - 1]);
            if (diff == 0) {
                continue;
            }
            if (diff == 1) {
                ++length;
            } else {
                length = 1;
            }
            longest = std::max(longest, length);
        }

        return longest;
    }
};

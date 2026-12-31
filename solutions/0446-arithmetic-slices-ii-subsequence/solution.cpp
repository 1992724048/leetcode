#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr std::uint64_t diff_bias = 0x100000000ULL;
constexpr unsigned radix_bits = 17;
constexpr std::size_t radix_size = std::size_t{1} << radix_bits;
constexpr std::uint64_t radix_mask = radix_size - 1;
// payload 打包 (current << 16) | previous，题面约束 n <= 1000 远小于 2^16
constexpr unsigned payload_index_shift = 16;
constexpr std::uint32_t payload_index_mask = 0xFFFFU;

auto radix_pass(const std::vector<std::uint64_t>& keys_in, const std::vector<std::uint32_t>& payloads_in,
    std::vector<std::uint64_t>& keys_out, std::vector<std::uint32_t>& payloads_out, const unsigned shift,
    std::vector<std::uint32_t>& offsets) -> void {
    std::ranges::fill(offsets, 0);

    for (const std::uint64_t key : keys_in) {
        ++offsets[static_cast<std::size_t>((key >> shift) & radix_mask)];
    }

    std::uint32_t running = 0;
    for (std::size_t bucket = 0; bucket < radix_size; ++bucket) {
        const std::uint32_t bucket_count = offsets[bucket];
        offsets[bucket] = running;
        running += bucket_count;
    }

    for (std::size_t idx = 0; idx < keys_in.size(); ++idx) {
        const std::uint64_t key = keys_in[idx];
        const auto bucket = static_cast<std::size_t>((key >> shift) & radix_mask);
        const std::uint32_t target = offsets[bucket]++;
        keys_out[target] = key;
        payloads_out[target] = payloads_in[idx];
    }
}

}  // namespace

class Solution {
public:
    auto numberOfArithmeticSlices(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t count = nums.size();
        if (count < 3) {
            return 0;
        }

        const std::size_t pair_count = count * (count - 1) / 2;
        std::vector<std::uint64_t> keys_first(pair_count);
        std::vector<std::uint32_t> payloads_first(pair_count);
        std::vector<std::uint64_t> keys_second(pair_count);
        std::vector<std::uint32_t> payloads_second(pair_count);
        std::vector<std::uint32_t> offsets(radix_size);

        std::size_t cursor = 0;
        for (std::size_t current = 0; current < count; ++current) {
            const std::int64_t current_value = nums[current];
            for (std::size_t previous = 0; previous < current; ++previous) {
                const std::int64_t difference = current_value - static_cast<std::int64_t>(nums[previous]);
                const std::uint32_t payload = (static_cast<std::uint32_t>(current) << payload_index_shift) | static_cast<std::uint32_t>(previous);
                keys_first[cursor] = static_cast<std::uint64_t>(difference) + diff_bias;
                payloads_first[cursor] = payload;
                ++cursor;
            }
        }

        // 差值为 33 位编码，两趟 17 位 LSD 基数排序；稳定性保持 (current, previous) 生成顺序，DP 依赖 current 递增
        radix_pass(keys_first, payloads_first, keys_second, payloads_second, 0, offsets);
        radix_pass(keys_second, payloads_second, keys_first, payloads_first, radix_bits, offsets);

        std::vector<std::int64_t> state(count, 0);
        std::int64_t total = 0;
        std::size_t group_begin = 0;
        while (group_begin < pair_count) {
            const std::uint64_t group_key = keys_first[group_begin];
            std::size_t group_end = group_begin + 1;
            while (group_end < pair_count && keys_first[group_end] == group_key) {
                ++group_end;
            }

            // 单元素差值组只有一对下标，无法延长已有等差子序列，状态保持全零可直接跳过
            if (group_end - group_begin == 1) {
                group_begin = group_end;
                continue;
            }

            for (std::size_t idx = group_begin; idx < group_end; ++idx) {
                const std::uint32_t payload = payloads_first[idx];
                const std::size_t previous = payload & payload_index_mask;
                const std::size_t current = payload >> payload_index_shift;
                const std::int64_t extended = state[previous];
                total += extended;
                state[current] += extended + 1;
            }

            for (std::size_t idx = group_begin; idx < group_end; ++idx) {
                const std::uint32_t payload = payloads_first[idx];
                state[payload & payload_index_mask] = 0;
                state[payload >> payload_index_shift] = 0;
            }

            group_begin = group_end;
        }

        return static_cast<int>(total);
    }
};

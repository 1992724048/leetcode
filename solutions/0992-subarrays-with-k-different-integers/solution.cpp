#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

#ifdef _MSC_VER
#define NOINLINE_LOOP __declspec(noinline)
#else
#define NOINLINE_LOOP __attribute__((noinline))
#endif

constexpr int kWordShift = 6;
constexpr int kWordMask = 63;
constexpr int kWordBits = 64;
constexpr unsigned kHighWordShift = 32U;

// Uses 64-bit accumulators: narrowing the running sum to 32 bits is measurably
// slower on the target microarchitecture, so the high-word check keeps the
// loop 64-bit without changing the result for valid inputs (total <= 2e8).
auto count_exactly_one(const std::vector<int>& nums) -> int {
    long long total = 0;
    std::size_t run_length = 1;
    for (std::size_t i = 1; i < nums.size(); ++i) {
        if (nums[i] == nums[i - 1]) {
            ++run_length;
        } else {
            run_length = 1;
        }
        total += static_cast<long long>(run_length);
    }
    if (nums.empty()) {
        return 0;
    }
    total += 1;
    if ((static_cast<unsigned long long>(total) >> kHighWordShift) != 0ULL) {
        return 0;
    }
    return static_cast<int>(total);
}

// Phase-2 loops are kept out of line as separate helpers so the compiler
// allocates registers and lays out each hot loop independently; inlining all
// variants into one large function measurably slowed the common branchy loop.

// Branchy form: best when the advance condition is nearly constant (or has a
// regular period) so its branch is easy to predict.
NOINLINE_LOOP auto finish_branchy_loop(const int* cursor, const int* end, std::uint16_t* last, const int* data,
                                       // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 相邻整型参数按状态顺序唯一传入，无交换风险
                                       int position, int oldest, int left, long long total) -> long long {
    for (; cursor != end; ++cursor, ++position) {
        const int value = *cursor;
        const int previous = last[value];
        last[value] = static_cast<std::uint16_t>(position);
        if (previous < left) {
            left = oldest + 1;
        }
        if (previous <= oldest) {
            int next_oldest = oldest + 1;
            // NOLINTNEXTLINE(modernize-use-integer-sign-comparison): 位置均不超过 n, 无符号转换无意义
            while (last[data[static_cast<std::size_t>(next_oldest - 1)]] != next_oldest) {
                ++next_oldest;
            }
            oldest = next_oldest;
        }
        total += static_cast<long long>(oldest - left + 1);
    }
    return total;
}

// Branchless form: only pays off when the advance condition is close to an
// unpredictable coin flip; it trades the branch for a loop-carried add.
NOINLINE_LOOP auto finish_scan_loop(const int* cursor, const int* end, std::uint16_t* last, const int* data,
                                    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 相邻整型参数按状态顺序唯一传入，无交换风险
                                    int position, int oldest, int left, long long total) -> long long {
    for (; cursor != end; ++cursor, ++position) {
        const int value = *cursor;
        const int previous = last[value];
        last[value] = static_cast<std::uint16_t>(position);
        if (previous < left) {
            left = oldest + 1;
        }
        int next_oldest = oldest + static_cast<int>(previous <= oldest);
        // NOLINTNEXTLINE(modernize-use-integer-sign-comparison): 位置均不超过 n, 无符号转换无意义
        while (last[data[static_cast<std::size_t>(next_oldest - 1)]] != next_oldest) {
            ++next_oldest;
        }
        oldest = next_oldest;
        total += static_cast<long long>(oldest - left + 1);
    }
    return total;
}

// Bitset form: bit p marks whether position p is currently the latest
// occurrence of some value. Within a compact window these positions are dense,
// so the next boundary is found with a single word test and countr_zero
// instead of walking positions one by one.
NOINLINE_LOOP auto finish_bitset_loop(const int* cursor, const int* end, std::uint16_t* last, const int* data,
                                      // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): 相邻整型参数按状态顺序唯一传入，无交换风险
                                      int position, int oldest, int left, long long total,
                                      std::uint64_t* last_bits) -> long long {
    // NOLINTBEGIN(bugprone-signed-bitwise): 位运算对象均为非负位置索引
    for (int scan_position = oldest; scan_position < position; ++scan_position) {
        // NOLINTNEXTLINE(modernize-use-integer-sign-comparison): 位置均不超过 n, 无符号转换无意义
        if (last[data[static_cast<std::size_t>(scan_position - 1)]] == scan_position) {
            last_bits[static_cast<unsigned>(scan_position) >> kWordShift] |=
                1ULL << (static_cast<unsigned>(scan_position) & kWordMask);
        }
    }
    for (; cursor != end; ++cursor, ++position) {
        const int value = *cursor;
        const int previous = last[value];
        last[value] = static_cast<std::uint16_t>(position);
        last_bits[static_cast<unsigned>(previous) >> kWordShift] &=
            ~(1ULL << (static_cast<unsigned>(previous) & kWordMask));
        last_bits[static_cast<unsigned>(position) >> kWordShift] |=
            1ULL << (static_cast<unsigned>(position) & kWordMask);
        if (previous < left) {
            left = oldest + 1;
        }
        const int search_from = oldest + static_cast<int>(previous <= oldest);
        const unsigned word_index = static_cast<unsigned>(search_from) >> kWordShift;
        const auto bit_offset = static_cast<unsigned>(search_from) & kWordMask;
        const std::uint64_t head_word = last_bits[word_index] & (~0ULL << bit_offset);
        int next_oldest = 0;
        if (head_word != 0) {
            next_oldest = (static_cast<int>(word_index) * kWordBits) + std::countr_zero(head_word);
        } else {
            unsigned next_word = word_index + 1U;
            while (last_bits[next_word] == 0ULL) {
                ++next_word;
            }
            next_oldest = (static_cast<int>(next_word) * kWordBits) + std::countr_zero(last_bits[next_word]);
        }
        oldest = next_oldest;
        total += static_cast<long long>(oldest - left + 1);
    }
    // NOLINTEND(bugprone-signed-bitwise)
    return total;
}

#undef NOINLINE_LOOP

auto count_exact_k(const std::vector<int>& nums, const int distinct_limit) -> long long {
    const std::size_t size = nums.size();
    const std::size_t domain_size = size + 1;

    // 值为 last_positions[value]：该值上一次出现的位置（1 起始，0 表示尚未出现）。
    // 工作区跨调用复用，无需重复分配。
    static std::vector<std::uint16_t> last_positions;
    if (last_positions.size() < domain_size) {
        last_positions.assign(domain_size, 0U);
    } else {
        std::fill_n(last_positions.data(), domain_size, static_cast<std::uint16_t>(0));
    }

    std::uint16_t* const last = last_positions.data();
    const int* const data = nums.data();
    const int* cursor = data;
    const int* const end = cursor + size;
    const int count = static_cast<int>(size);
    long long total = 0;
    int distinct = 0;
    int position = 1;

    // 第一阶段：只统计不同值个数（无分支自增），直到前缀首次凑满
    // distinct_limit 个不同值；此时 oldest 取前缀中各值最后出现位置的最小值。
    // 若整个数组的不同值都不足 distinct_limit 个，则答案为 0。
    for (; cursor != end; ++cursor, ++position) {
        const int value = *cursor;
        const int previous = last[value];
        last[value] = static_cast<std::uint16_t>(position);
        distinct += static_cast<int>(previous == 0);
        if (distinct == distinct_limit) {
            break;
        }
    }
    if (distinct < distinct_limit) {
        return 0;
    }
    int oldest = 1;
    // NOLINTNEXTLINE(modernize-use-integer-sign-comparison): 位置均不超过 n, 无符号转换无意义
    while (last[data[static_cast<std::size_t>(oldest - 1)]] != oldest) {
        ++oldest;
    }
    total += oldest;
    ++position;
    ++cursor;

    // 第二阶段：窗口（后缀 [left, position]）恰好含 distinct_limit 个不同值，
    // oldest 是窗口内各值最后出现位置的最小值（窗口左端可延伸到的最早不同值
    // 边界），每步贡献为 oldest - left + 1。先采样 256 个元素的“推进率”：
    // - 推进与否接近常量或呈规律行程（跳变少）时，分支好预测，用带分支循环；
    // - 推进与否近似 50% 随机混合时，带分支循环会大量分支预测失败，改用
    //   无分支写法（next = oldest + 条件）。
    constexpr int kSampleSize = 256;
    constexpr int kMinimumAdaptiveLength = 8192;
    const int remaining = count - position + 1;
    if (remaining < kMinimumAdaptiveLength) {
        return finish_branchy_loop(cursor, end, last, data, position, oldest, 1, total);
    }

    int left = 1;
    int advance_samples = 0;
    int advance_transitions = 0;
    int previous_advance = -1;
    for (int sample = 0; sample < kSampleSize; ++sample, ++cursor, ++position) {
        const int value = *cursor;
        const int previous = last[value];
        last[value] = static_cast<std::uint16_t>(position);
        if (previous < left) {
            left = oldest + 1;
        }
        const int advance = static_cast<int>(previous <= oldest);
        advance_samples += advance;
        if (previous_advance >= 0 && advance != previous_advance) {
            ++advance_transitions;
        }
        previous_advance = advance;
        if (advance != 0) {
            int next_oldest = oldest + 1;
            // NOLINTNEXTLINE(modernize-use-integer-sign-comparison): 位置均不超过 n, 无符号转换无意义
            while (last[data[static_cast<std::size_t>(next_oldest - 1)]] != next_oldest) {
                ++next_oldest;
            }
            oldest = next_oldest;
        }
        total += static_cast<long long>(oldest - left + 1);
    }

    const bool mixed_advance = advance_samples * 100 >= kSampleSize * 40 &&
                               advance_samples * 100 <= kSampleSize * 60 &&
                               advance_transitions * 100 >= kSampleSize * 15;
    if (!mixed_advance) {
        return finish_branchy_loop(cursor, end, last, data, position, oldest, left, total);
    }

    if (position - oldest <= kMinimumAdaptiveLength) {
        const std::size_t word_count =
            (static_cast<std::size_t>(count) / kWordBits) + 2;
        static std::vector<std::uint64_t> last_bit_words;
        if (last_bit_words.size() < word_count) {
            last_bit_words.assign(word_count, 0ULL);
        } else {
            std::fill_n(last_bit_words.data(), word_count, 0ULL);
        }
        return finish_bitset_loop(cursor, end, last, data, position, oldest, left, total, last_bit_words.data());
    }
    return finish_scan_loop(cursor, end, last, data, position, oldest, left, total);
}

}  // namespace

class Solution {
public:
    auto subarraysWithKDistinct(std::vector<int>& nums, int k) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function and fixes the parameter name
        if (k <= 0) {
            return 0;
        }
        if (k == 1) {
            return count_exactly_one(nums);
        }
        return static_cast<int>(count_exact_k(nums, k));
    }
};

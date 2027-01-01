#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace {

constexpr int kMaxValue = 100000;
constexpr int kMaxPrimeCount = 10000;
constexpr unsigned kPrimeIdShift = 16U;
constexpr std::uint32_t kRemainderMask = (1U << kPrimeIdShift) - 1U;

template <typename Value, std::size_t Capacity>
struct FixedArray {
    Value values[Capacity]{};  // NOLINT(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): fixed-capacity storage; callers pass validated indices

    constexpr auto operator[](const std::size_t index) -> Value& {
        return values[index];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): callers pass bounded value indices; checked access would add branches to hot loops
    }

    constexpr auto operator[](const std::size_t index) const -> const Value& {
        return values[index];  // NOLINT(cppcoreguidelines-pro-bounds-constant-array-index): callers pass bounded value indices; checked access would add branches to hot loops
    }
};

auto mark_multiples(FixedArray<std::uint32_t, kMaxValue + 1>& table, const int prime, const std::uint32_t id_part) -> void {  // NOLINT(bugprone-easily-swappable-parameters): prime and its packed id come as a pair from a single call site
    for (int multiple = prime * prime; multiple <= kMaxValue; multiple += prime) {
        if (table[static_cast<std::size_t>(multiple)] == 0) {
            table[static_cast<std::size_t>(multiple)] = id_part;
        }
    }
}

auto strip_smallest_prime(const int value, const int prime) -> int {  // NOLINT(bugprone-easily-swappable-parameters): value and its smallest prime factor come from a single call site
    if (prime == 2) {
        auto remaining = static_cast<std::uint32_t>(value);
        while ((remaining & 1U) == 0U) {
            remaining >>= 1U;
        }
        return static_cast<int>(remaining);
    }

    int remaining = value;
    for (;;) {
        const int quotient = remaining / prime;
        if (quotient * prime != remaining) {
            return remaining;
        }
        remaining = quotient;
    }
}

// factor_table[x] packs the id of the smallest prime factor of x in the high
// bits and the value left after dividing out all copies of that prime in the
// low 16 bits (at most x / 2 <= 50000). A prime x maps to its own id and 1.
auto build_factor_table() -> FixedArray<std::uint32_t, kMaxValue + 1> {
    FixedArray<std::uint32_t, kMaxValue + 1> table;
    FixedArray<int, kMaxPrimeCount + 1> id_to_prime;
    std::uint32_t next_id = 0;
    for (int prime = 2; prime <= kMaxValue; ++prime) {
        if (table[static_cast<std::size_t>(prime)] != 0) {
            continue;
        }
        ++next_id;
        const std::uint32_t id_part = next_id << kPrimeIdShift;
        id_to_prime[static_cast<std::size_t>(next_id)] = prime;
        table[static_cast<std::size_t>(prime)] = id_part | 1U;
        if (prime <= kMaxValue / prime) {
            mark_multiples(table, prime, id_part);
        }
    }

    for (int value = 2; value <= kMaxValue; ++value) {
        const std::uint32_t entry = table[static_cast<std::size_t>(value)];
        if ((entry & kRemainderMask) != 0) {
            continue;
        }
        const int prime = id_to_prime[static_cast<std::size_t>(entry >> kPrimeIdShift)];
        table[static_cast<std::size_t>(value)] = entry | static_cast<std::uint32_t>(strip_smallest_prime(value, prime));
    }

    return table;
}

auto factor_table() -> const FixedArray<std::uint32_t, kMaxValue + 1>& {
    static const FixedArray<std::uint32_t, kMaxValue + 1> table = build_factor_table();
    return table;
}

// Each component is a circular linked list of prime ids. Merging relabels the
// smaller list so the representative of any prime is a single array lookup.
class PrimeComponents {
public:
    auto reset() -> void {
        for (int id = 1; id <= kMaxPrimeCount; ++id) {
            const auto slot = static_cast<std::size_t>(id);
            component_[slot] = static_cast<std::uint16_t>(id);
            next_[slot] = static_cast<std::uint16_t>(id);
            node_count_[slot] = 1;
            number_count_[slot] = 0;
        }
        largest_ = 1;
    }

    [[nodiscard]] auto representative(const int prime_id) const -> int {
        return component_[static_cast<std::size_t>(prime_id)];
    }

    auto merge(const int first_rep, const int second_rep) -> int {  // NOLINT(bugprone-easily-swappable-parameters): both arguments are component representatives of the same kind and the merge is symmetric
        int large = first_rep;
        int small = second_rep;
        if (node_count_[static_cast<std::size_t>(large)] < node_count_[static_cast<std::size_t>(small)]) {
            const int temporary = large;
            large = small;
            small = temporary;
        }

        const auto small_slot = static_cast<std::size_t>(small);
        component_[small_slot] = static_cast<std::uint16_t>(large);
        int member = next_[small_slot];
        while (member != small) {
            component_[static_cast<std::size_t>(member)] = static_cast<std::uint16_t>(large);
            member = next_[static_cast<std::size_t>(member)];
        }

        const auto large_slot = static_cast<std::size_t>(large);
        const auto next_large = next_[large_slot];
        next_[large_slot] = next_[small_slot];
        next_[small_slot] = next_large;
        node_count_[large_slot] = static_cast<std::uint16_t>(node_count_[large_slot] + node_count_[small_slot]);
        number_count_[large_slot] = static_cast<std::uint16_t>(number_count_[large_slot] + number_count_[small_slot]);
        return large;
    }

    auto add_number(const int rep) -> void {
        const auto slot = static_cast<std::size_t>(rep);
        const int count = static_cast<int>(number_count_[slot]) + 1;
        number_count_[slot] = static_cast<std::uint16_t>(count);
        largest_ = std::max(largest_, count);
    }

    [[nodiscard]] auto largest() const -> int {
        return largest_;
    }

private:
    FixedArray<std::uint16_t, kMaxPrimeCount + 1> component_{};
    FixedArray<std::uint16_t, kMaxPrimeCount + 1> next_{};
    FixedArray<std::uint16_t, kMaxPrimeCount + 1> node_count_{};
    FixedArray<std::uint16_t, kMaxPrimeCount + 1> number_count_{};
    int largest_ = 1;
};

PrimeComponents prime_components;

}  // namespace

class Solution {
public:
    auto largestComponentSize(std::vector<int>& nums) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        prime_components.reset();
        const auto& table = factor_table();
        const auto count = static_cast<int>(nums.size());

        for (int index = 0; index < count; ++index) {
            int remaining = nums[static_cast<std::size_t>(index)];
            if (remaining <= 1) {
                continue;
            }

            std::uint32_t entry = table[static_cast<std::size_t>(remaining)];
            int root = prime_components.representative(static_cast<int>(entry >> kPrimeIdShift));
            remaining = static_cast<int>(entry & kRemainderMask);
            while (remaining > 1) {
                entry = table[static_cast<std::size_t>(remaining)];
                const int other_root = prime_components.representative(static_cast<int>(entry >> kPrimeIdShift));
                remaining = static_cast<int>(entry & kRemainderMask);
                if (other_root != root) {
                    root = prime_components.merge(root, other_root);
                }
            }

            prime_components.add_number(root);
        }

        return prime_components.largest();
    }
};

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr int palindromic_modulus = 1'000'000'007;
constexpr std::size_t alphabet_size = 4;

class PalindromicCounter {
public:
    explicit PalindromicCounter(std::string_view text)
        : text_(text),
          size_(static_cast<int>(text.size())),
          next_same_(text.size(), -1),
          previous_same_(text.size(), -1),
          table_(text.size(), std::vector<int>(text.size(), 0)) {
        fill_neighbours();
    }

    auto count_all() -> int {
        for (int left = size_ - 1; left >= 0; --left) {
            table_[static_cast<std::size_t>(left)][static_cast<std::size_t>(left)] = 1;
            for (int right = left + 1; right < size_; ++right) {
                table_[static_cast<std::size_t>(left)][static_cast<std::size_t>(right)] = count_range(left, right);
            }
        }

        return at(0, size_ - 1);
    }

private:
    void fill_neighbours() {
        std::vector<int> last_seen(alphabet_size, -1);
        for (int position = 0; position < size_; ++position) {
            const auto letter = static_cast<std::size_t>(text_[static_cast<std::size_t>(position)] - 'a');
            previous_same_[static_cast<std::size_t>(position)] = last_seen[letter];
            last_seen[letter] = position;
        }

        last_seen.assign(alphabet_size, -1);
        for (int position = size_ - 1; position >= 0; --position) {
            const auto letter = static_cast<std::size_t>(text_[static_cast<std::size_t>(position)] - 'a');
            next_same_[static_cast<std::size_t>(position)] = last_seen[letter];
            last_seen[letter] = position;
        }
    }

    [[nodiscard]] auto at(int row, int column) const -> int {
        return table_[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)];
    }

    [[nodiscard]] auto count_range(int left, int right) const -> int {
        if (text_[static_cast<std::size_t>(left)] != text_[static_cast<std::size_t>(right)]) {
            const int inner = right > left + 1 ? at(left + 1, right - 1) : 0;
            return normalize(static_cast<long long>(at(left + 1, right)) + at(left, right - 1) - inner);
        }

        if (right == left + 1) {
            return 2;
        }

        const long long doubled = 2LL * at(left + 1, right - 1);
        const int lower = next_same_[static_cast<std::size_t>(left)] < right ? next_same_[static_cast<std::size_t>(left)] : size_;
        const int upper = previous_same_[static_cast<std::size_t>(right)] > left ? previous_same_[static_cast<std::size_t>(right)] : -1;
        if (lower > upper) {
            return static_cast<int>((doubled + 2) % palindromic_modulus);
        }

        if (lower == upper) {
            return static_cast<int>((doubled + 1) % palindromic_modulus);
        }

        const int overlap = lower + 1 <= upper - 1 ? at(lower + 1, upper - 1) : 0;
        return normalize(doubled - overlap);
    }

    static auto normalize(long long value) -> int {
        value %= palindromic_modulus;
        if (value < 0) {
            value += palindromic_modulus;
        }

        return static_cast<int>(value);
    }

    std::string_view text_;
    int size_;
    std::vector<int> next_same_;
    std::vector<int> previous_same_;
    std::vector<std::vector<int>> table_;
};

}  // namespace

class Solution {
public:
    auto countPalindromicSubsequences(std::string text) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        if (text.empty()) {
            return 0;
        }

        PalindromicCounter counter(text);
        return counter.count_all();
    }
};

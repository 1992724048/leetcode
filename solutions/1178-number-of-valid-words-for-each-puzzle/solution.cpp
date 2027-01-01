#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace {

constexpr char first_letter = 'a';
constexpr unsigned alphabet_size = 26;
constexpr int max_word_letters = 7;
constexpr std::uint32_t hash_multiplier = 2654435761U;
constexpr std::size_t mask_block_size = 16;
constexpr std::size_t unroll_width = 4;
constexpr std::size_t table_slot_factor = 8;
constexpr std::size_t min_table_capacity = 16;
constexpr std::size_t char_table_size = 256;
constexpr std::uint32_t key_mask = (std::uint32_t{1} << alphabet_size) - 1U;
constexpr unsigned generation_shift = alphabet_size;
constexpr unsigned generation_limit = 63;

constexpr auto make_letter_bits() -> std::array<std::uint32_t, char_table_size> {
    std::array<std::uint32_t, char_table_size> table{};
    std::uint32_t* const raw = table.data();
    for (unsigned index = 0; index < alphabet_size; ++index) {
        raw[static_cast<std::size_t>(first_letter) + index] = 1U << index;
    }
    return table;
}

constexpr std::array<std::uint32_t, char_table_size> letter_bits = make_letter_bits();

auto letter_bit(const char letter) -> std::uint32_t {
    const std::uint32_t* const table = letter_bits.data();
    return table[static_cast<unsigned char>(letter)];
}

auto word_mask(const std::string& word) -> std::uint32_t {
    const char* const data = word.data();
    const std::size_t size = word.size();
    const std::size_t head_end = std::min(size, mask_block_size);
    std::uint32_t mask = 0;
    std::size_t index = 0;
    while (index + unroll_width <= head_end) {
        mask |= letter_bit(data[index]) | letter_bit(data[index + 1]) | letter_bit(data[index + 2]) | letter_bit(data[index + 3]);
        index += unroll_width;
    }
    while (index < head_end) {
        mask |= letter_bit(data[index]);
        ++index;
    }
    if (std::popcount(mask) > max_word_letters) {
        return 0;
    }
    if (head_end == size) {
        return mask;
    }
    while (index + unroll_width <= size) {
        mask |= letter_bit(data[index]) | letter_bit(data[index + 1]) | letter_bit(data[index + 2]) | letter_bit(data[index + 3]);
        index += unroll_width;
    }
    while (index < size) {
        mask |= letter_bit(data[index]);
        ++index;
    }
    if (std::popcount(mask) > max_word_letters) {
        return 0;
    }
    return mask;
}

struct SharedState {
    std::vector<std::uint32_t> tags;
    std::vector<int> counts;
    std::vector<std::uint32_t> valid_masks;
    unsigned generation = 0;
};

struct CounterView {
    std::uint32_t* tags = nullptr;
    int* counts = nullptr;
    std::uint32_t table_mask = 0;
    unsigned hash_shift = 0;
    std::uint32_t generation_bits = 0;
};

auto shared_state() -> SharedState& {
    static thread_local SharedState state;
    return state;
}

auto collect_valid_masks(SharedState& shared, const std::vector<std::string>& words) -> void {
    std::vector<std::uint32_t>& valid_masks = shared.valid_masks;
    valid_masks.clear();
    valid_masks.reserve(words.size());
    for (const std::string& word : words) {
        const std::uint32_t mask = word_mask(word);
        if (mask != 0) {
            valid_masks.push_back(mask);
        }
    }
}

// Hash slots carry a generation tag above the 26-bit mask, so consecutive calls
// reuse the same table without clearing it.
auto prepare_table(SharedState& shared) -> CounterView {
    std::vector<std::uint32_t>& tags = shared.tags;
    std::vector<int>& counts = shared.counts;
    const std::size_t wanted_capacity = std::bit_ceil(std::max<std::size_t>(min_table_capacity, shared.valid_masks.size() * table_slot_factor));
    if (tags.size() < wanted_capacity) {
        tags.assign(wanted_capacity, 0U);
        counts.resize(wanted_capacity);
        shared.generation = 0;
    }
    ++shared.generation;
    if (shared.generation > generation_limit) {
        std::ranges::fill(tags, 0U);
        shared.generation = 1;
    }

    const std::size_t capacity = tags.size();
    return CounterView{
        .tags = tags.data(),
        .counts = counts.data(),
        .table_mask = static_cast<std::uint32_t>(capacity - 1),
        .hash_shift = static_cast<unsigned>(std::numeric_limits<std::uint32_t>::digits - std::countr_zero(static_cast<std::uint32_t>(capacity))),
        .generation_bits = shared.generation << generation_shift,
    };
}

auto fill_counter(const SharedState& shared, const CounterView& view) -> void {
    std::uint32_t* const tags = view.tags;
    int* const counts = view.counts;
    for (const std::uint32_t mask : shared.valid_masks) {
        const std::uint32_t tag = view.generation_bits | mask;
        std::uint32_t slot = (mask * hash_multiplier) >> view.hash_shift;
        while (true) {
            const std::uint32_t diff = tags[slot] ^ tag;
            if (diff == 0) {
                ++counts[slot];
                break;
            }
            if (diff > key_mask) {
                tags[slot] = tag;
                counts[slot] = 1;
                break;
            }
            slot = (slot + 1) & view.table_mask;
        }
    }
}

auto count_puzzle_matches(const std::string& puzzle, const CounterView& view) -> int {
    const std::uint32_t first_bit = letter_bit(puzzle[0]);
    std::uint32_t other_bits = 0;
    for (std::size_t position = 1; position < puzzle.size(); ++position) {
        other_bits |= letter_bit(puzzle[position]);
    }

    const std::uint32_t base_tag = view.generation_bits | first_bit;
    int total = 0;
    std::uint32_t subset = other_bits;
    while (true) {
        const std::uint32_t key = subset | first_bit;
        const std::uint32_t expected_tag = base_tag | subset;
        std::uint32_t slot = (key * hash_multiplier) >> view.hash_shift;
        while (true) {
            const std::uint32_t diff = view.tags[slot] ^ expected_tag;
            if (diff == 0) {
                total += view.counts[slot];
                break;
            }
            if (diff > key_mask) {
                break;
            }
            slot = (slot + 1) & view.table_mask;
        }
        if (subset == 0) {
            break;
        }
        subset = (subset - 1) & other_bits;
    }
    return total;
}

}  // namespace

class Solution {
public:
    auto findNumOfValidWords(std::vector<std::string>& words, std::vector<std::string>& puzzles) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters): LeetCode template fixes the non-static member signature and parameter order
        SharedState& shared = shared_state();
        collect_valid_masks(shared, words);
        const CounterView view = prepare_table(shared);
        fill_counter(shared, view);

        std::vector<int> answers;
        answers.reserve(puzzles.size());
        for (const std::string& puzzle : puzzles) {
            answers.push_back(count_puzzle_matches(puzzle, view));
        }
        return answers;
    }
};

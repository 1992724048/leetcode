#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace {

constexpr int unreachable_distance = 0;
constexpr int start_distance = 1;
constexpr std::int32_t no_entry = -1;

constexpr unsigned letter_code_bits = 5;
constexpr unsigned word_length_bits = 4;
constexpr std::uint64_t letter_code_mask = 0x1FU;
constexpr std::uint64_t hash_multiplier = 0x9E3779B97F4A7C15ULL;
constexpr std::uint64_t key_present_bit = std::uint64_t{1} << 63U;
constexpr std::size_t minimum_table_size = 16;

constexpr unsigned pattern_bits = 50;
constexpr unsigned word_length_shift = pattern_bits;
constexpr unsigned wildcard_position_shift = word_length_shift + word_length_bits;

struct TableLayout {
    std::size_t size;
    std::size_t mask;
    unsigned shift;
};

auto make_table_layout(const std::size_t max_entries) -> TableLayout {
    std::size_t size = minimum_table_size;
    while (size < max_entries * 2U) {
        size <<= 1U;
    }
    constexpr auto hash_bits = static_cast<unsigned>(std::numeric_limits<std::uint64_t>::digits);
    const auto bits = static_cast<unsigned>(std::countr_zero(size));
    return TableLayout{.size = size, .mask = size - 1U, .shift = hash_bits - bits};
}

struct PatternLink {
    std::uint64_t key;
    std::uint32_t word_index;
};

class PatternTable {
public:
    explicit PatternTable(const std::size_t max_entries)
        : layout_(make_table_layout(max_entries)),
          keys_(layout_.size, 0),
          heads_(layout_.size, no_entry) {
        words_.reserve(max_entries);
        links_.reserve(max_entries);
    }

    auto add(const PatternLink& link) -> void {
        const std::size_t slot = locate_slot(link.key);
        if (keys_[slot] == 0) {
            keys_[slot] = link.key;
        }
        words_.push_back(link.word_index);
        links_.push_back(heads_[slot]);
        heads_[slot] = static_cast<std::int32_t>(words_.size() - 1U);
    }

    auto take_bucket(const std::uint64_t key) -> std::int32_t {
        const std::size_t slot = locate_slot(key);
        if (keys_[slot] != key) {
            return no_entry;
        }
        const std::int32_t head = heads_[slot];
        heads_[slot] = no_entry;
        return head;
    }

    [[nodiscard]] auto entry_word(const std::int32_t entry) const -> std::uint32_t {
        return words_[static_cast<std::size_t>(entry)];
    }

    [[nodiscard]] auto entry_next(const std::int32_t entry) const -> std::int32_t {
        return links_[static_cast<std::size_t>(entry)];
    }

private:
    [[nodiscard]] auto locate_slot(const std::uint64_t key) const -> std::size_t {
        auto slot = static_cast<std::size_t>((key * hash_multiplier) >> layout_.shift);
        while (keys_[slot] != 0 && keys_[slot] != key) {
            slot = (slot + 1U) & layout_.mask;
        }
        return slot;
    }

    TableLayout layout_;
    std::vector<std::uint64_t> keys_;
    std::vector<std::int32_t> heads_;
    std::vector<std::uint32_t> words_;
    std::vector<std::int32_t> links_;
};

auto pack_word(const std::string_view word) -> std::uint64_t {
    std::uint64_t packed = 0;
    for (const char letter : word) {
        const std::uint64_t code = (static_cast<std::uint64_t>(static_cast<unsigned>(letter - 'a')) + 1U) & letter_code_mask;
        packed = (packed << letter_code_bits) | code;
    }
    return packed;
}

class PatternEncoder {
public:
    explicit PatternEncoder(const std::size_t word_length)
        : word_length_(word_length),
          length_field_(static_cast<std::uint64_t>(word_length) << word_length_shift) {}

    [[nodiscard]] auto key_for(const std::uint64_t packed_word, const std::size_t wildcard_position) const -> std::uint64_t {  // NOLINT(bugprone-easily-swappable-parameters): packed word and wildcard position are distinct operands
        const auto field_shift = static_cast<unsigned>((word_length_ - 1U - wildcard_position) * letter_code_bits);
        const std::uint64_t pattern_code = packed_word & ~(letter_code_mask << field_shift);
        return key_present_bit |
               (static_cast<std::uint64_t>(wildcard_position) << wildcard_position_shift) |
               length_field_ |
               pattern_code;
    }

private:
    std::size_t word_length_;
    std::uint64_t length_field_;
};

struct SearchSide {
    std::vector<int> distances;
    std::vector<std::uint32_t> frontier;
};

struct LadderProblem {
    std::span<const std::uint64_t> word_codes;
    std::size_t word_length;
    std::uint32_t start_index;
    std::uint32_t end_index;
};

class LadderSearch {
public:
    explicit LadderSearch(const LadderProblem& problem)
        : word_codes_(problem.word_codes),
          encoder_(problem.word_length),
          table_(problem.word_codes.size() * problem.word_length),
          word_length_(problem.word_length),
          start_side_{.distances = std::vector<int>(problem.word_codes.size(), unreachable_distance), .frontier = {}},
          end_side_{.distances = std::vector<int>(problem.word_codes.size(), unreachable_distance), .frontier = {}} {
        for (std::size_t index = 0; index < word_codes_.size(); ++index) {
            for (std::size_t position = 0; position < word_length_; ++position) {
                table_.add(PatternLink{
                    .key = encoder_.key_for(word_codes_[index], position),
                    .word_index = static_cast<std::uint32_t>(index),
                });
            }
        }
        start_side_.distances[problem.start_index] = start_distance;
        end_side_.distances[problem.end_index] = start_distance;
        start_side_.frontier.push_back(problem.start_index);
        end_side_.frontier.push_back(problem.end_index);
        next_frontier_.reserve(word_codes_.size());
    }

    [[nodiscard]] auto run() -> int {
        while (!start_side_.frontier.empty() && !end_side_.frontier.empty()) {
            const bool expand_start = start_side_.frontier.size() <= end_side_.frontier.size();
            const int best_distance = expand(expand_start);
            if (best_distance != unreachable_distance) {
                return best_distance;
            }
            SearchSide& expanded_side = expand_start ? start_side_ : end_side_;
            expanded_side.frontier.swap(next_frontier_);
        }
        return unreachable_distance;
    }

private:
    auto expand(const bool from_start) -> int {
        SearchSide& own = from_start ? start_side_ : end_side_;
        const SearchSide& other = from_start ? end_side_ : start_side_;
        next_frontier_.clear();
        int best_distance = unreachable_distance;
        for (const std::uint32_t current : own.frontier) {
            const int candidate_distance = own.distances[current] + 1;
            const std::uint64_t code = word_codes_[current];
            for (std::size_t position = 0; position < word_length_; ++position) {
                std::int32_t entry = table_.take_bucket(encoder_.key_for(code, position));
                while (entry != no_entry) {
                    const std::uint32_t neighbor = table_.entry_word(entry);
                    entry = table_.entry_next(entry);
                    if (own.distances[neighbor] != unreachable_distance) {
                        continue;
                    }
                    own.distances[neighbor] = candidate_distance;
                    const int other_distance = other.distances[neighbor];
                    if (other_distance != unreachable_distance) {
                        const int total_distance = candidate_distance + other_distance - 1;
                        if (best_distance == unreachable_distance || total_distance < best_distance) {
                            best_distance = total_distance;
                        }
                        continue;
                    }
                    next_frontier_.push_back(neighbor);
                }
            }
        }
        return best_distance;
    }

    std::span<const std::uint64_t> word_codes_;
    PatternEncoder encoder_;
    PatternTable table_;
    std::size_t word_length_;
    SearchSide start_side_;
    SearchSide end_side_;
    std::vector<std::uint32_t> next_frontier_;
};

}  // namespace

class Solution {
public:
    auto ladderLength(std::string beginWord, std::string endWord, std::vector<std::string>& wordList) -> int {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value string parameters
        const std::uint64_t begin_code = pack_word(beginWord);
        const std::uint64_t end_code = pack_word(endWord);
        const std::size_t word_count = wordList.size();
        std::size_t end_index = word_count;
        std::size_t start_index = word_count;
        std::vector<std::uint64_t> word_codes;
        word_codes.reserve(word_count + 1);
        for (std::size_t index = 0; index < word_count; ++index) {
            const std::uint64_t code = pack_word(wordList[index]);
            if (code == end_code) {
                end_index = index;
            }
            if (code == begin_code) {
                start_index = index;
            }
            word_codes.push_back(code);
        }
        if (end_index == word_count) {
            return unreachable_distance;
        }
        if (start_index == word_count) {
            start_index = word_codes.size();
            word_codes.push_back(begin_code);
        }
        if (start_index == end_index) {
            return start_distance;
        }

        const LadderProblem problem{
            .word_codes = std::span<const std::uint64_t>(word_codes),
            .word_length = beginWord.size(),
            .start_index = static_cast<std::uint32_t>(start_index),
            .end_index = static_cast<std::uint32_t>(end_index),
        };
        LadderSearch search(problem);
        return search.run();
    }
};

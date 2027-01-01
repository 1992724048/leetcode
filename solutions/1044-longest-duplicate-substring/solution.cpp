#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <string>
#include <vector>

namespace {

using Index = std::uint32_t;

constexpr Index kMaxSymbol = 26;
constexpr std::size_t kAlphabetSize = static_cast<std::size_t>(kMaxSymbol) + 1;
constexpr std::uint8_t kLType = 0;
constexpr std::uint8_t kSType = 1;
constexpr Index kInvalid = std::numeric_limits<Index>::max();
constexpr std::size_t kComplexityProbeRounds = 4;

struct Scratch {
    std::vector<Index> prefix;
    std::vector<Index> order;
    std::vector<Index> next_order;
    std::vector<Index> equivalence;
    std::vector<Index> next_equivalence;
    std::vector<Index> bucket_ends;
    std::vector<Index> next_bucket_ends;
    std::vector<Index> rank;
    std::vector<Index> symbols;
};

struct SaLevel {
    std::vector<std::uint8_t> types;
    std::vector<Index> sa;
    std::vector<Index> cursor;
    std::vector<Index> lms;
    std::vector<Index> sorted_lms;
    std::vector<Index> next_lms;
    std::vector<Index> lms_index;
    std::vector<Index> reduced;
    std::vector<Index> bucket_sizes;
    std::vector<Index> bucket_starts;
};

struct SaInput {
    const Index* symbols;
    std::size_t length;
    Index upper;
};

auto shift_back(const Index position, const Index width, const Index total) -> Index {
    return position >= width ? position - width : position + total - width;
}

template <typename Element>
auto ensure_size(std::vector<Element>& buffer, const std::size_t required) -> void {
    if (buffer.size() < required) {
        buffer.resize(required);
    }
}

auto sa_level_pool() -> std::vector<SaLevel>& {
    thread_local std::vector<SaLevel> levels;
    return levels;
}

auto ensure_sa_level(const std::size_t depth) -> SaLevel& {
    std::vector<SaLevel>& levels = sa_level_pool();
    if (levels.size() <= depth) {
        levels.resize(depth + 1);
    }
    return levels[depth];
}

auto minimal_period(const std::string& text, std::vector<Index>& prefix_buffer) -> std::size_t {
    const std::size_t length = text.size();
    ensure_size(prefix_buffer, length);
    Index* const prefix = prefix_buffer.data();
    const char* const data = text.data();

    prefix[0] = 0;
    for (std::size_t index = 1; index < length; ++index) {
        std::size_t matched = prefix[index - 1];
        while (matched > 0 && data[index] != data[matched]) {
            matched = prefix[matched - 1];
        }
        if (data[index] == data[matched]) {
            ++matched;
        }
        prefix[index] = static_cast<Index>(matched);
    }
    return length - prefix[length - 1];
}

auto build_initial_order(const std::string& text, Scratch& scratch) -> Index {
    const std::size_t length = text.size();
    const Index total = static_cast<Index>(length) + 1;

    std::array<Index, kAlphabetSize> counts{};
    Index* const count_data = counts.data();
    ++count_data[0];
    for (std::size_t position = 0; position < length; ++position) {
        ++count_data[static_cast<unsigned char>(text[position]) - 'a' + 1];
    }
    for (std::size_t symbol = 1; symbol < kAlphabetSize; ++symbol) {
        count_data[symbol] += count_data[symbol - 1];
    }

    Index* const order = scratch.order.data();
    order[--count_data[0]] = total - 1;
    for (std::size_t position = 0; position < length; ++position) {
        const std::size_t symbol = static_cast<unsigned char>(text[position]) - 'a' + 1;
        order[--count_data[symbol]] = static_cast<Index>(position);
    }

    Index* const equivalence = scratch.equivalence.data();
    Index* const bucket_ends = scratch.bucket_ends.data();
    equivalence[order[0]] = 0;
    Index class_id = 0;
    for (std::size_t index = 1; index < total; ++index) {
        const Index current = order[index];
        const Index previous = order[index - 1];
        if (previous == total - 1 || text[previous] != text[current]) {
            bucket_ends[class_id] = static_cast<Index>(index);
            ++class_id;
        }
        equivalence[current] = class_id;
    }
    bucket_ends[class_id] = total;
    return class_id + 1;
}

auto sort_shifted(Scratch& scratch, const Index width, const Index total) -> void {
    const Index* const order = scratch.order.data();
    const Index* const equivalence = scratch.equivalence.data();
    Index* const bucket_ends = scratch.bucket_ends.data();
    Index* const next_order = scratch.next_order.data();

    for (std::size_t index = total; index-- > 0;) {
        const Index position = shift_back(order[index], width, total);
        next_order[--bucket_ends[equivalence[position]]] = position;
    }
}

auto refine_order(Scratch& scratch, const Index width, const Index total) -> Index {
    const Index* const order = scratch.next_order.data();
    const Index* const equivalence = scratch.equivalence.data();
    Index* const next_equivalence = scratch.next_equivalence.data();
    Index* const next_bucket_ends = scratch.next_bucket_ends.data();

    Index class_id = 0;
    next_equivalence[order[0]] = 0;
    for (std::size_t index = 1; index < total; ++index) {
        const Index current = order[index];
        const Index previous = order[index - 1];
        const Index current_tail = current + width < total ? current + width : current + width - total;
        const Index previous_tail = previous + width < total ? previous + width : previous + width - total;
        const bool same = equivalence[current] == equivalence[previous] && equivalence[current_tail] == equivalence[previous_tail];
        const Index previous_class = class_id;
        class_id += same ? 0 : 1;
        next_bucket_ends[previous_class] = static_cast<Index>(index);
        next_equivalence[current] = class_id;
    }
    next_bucket_ends[class_id] = total;

    scratch.order.swap(scratch.next_order);
    scratch.equivalence.swap(scratch.next_equivalence);
    scratch.bucket_ends.swap(scratch.next_bucket_ends);
    return class_id + 1;
}

auto prepare_types(const SaInput& input, SaLevel& level) -> void {
    ensure_size(level.types, input.length);
    std::uint8_t* const types = level.types.data();
    const Index* const symbols = input.symbols;
    types[input.length - 1] = kSType;
    for (std::size_t index = input.length - 1; index-- > 0;) {
        const Index current = symbols[index];
        const Index next = symbols[index + 1];
        const auto ordered = static_cast<std::uint8_t>(current < next ? kSType : kLType);
        types[index] = current == next ? types[index + 1] : ordered;
    }
}

auto prepare_buckets(const SaInput& input, SaLevel& level) -> void {
    const std::size_t alphabet = static_cast<std::size_t>(input.upper) + 1;
    ensure_size(level.bucket_sizes, alphabet);
    ensure_size(level.bucket_starts, alphabet);
    ensure_size(level.cursor, alphabet);
    Index* const bucket_sizes = level.bucket_sizes.data();
    Index* const bucket_starts = level.bucket_starts.data();
    std::fill_n(bucket_sizes, alphabet, Index{0});
    for (std::size_t index = 0; index < input.length; ++index) {
        ++bucket_sizes[input.symbols[index]];
    }
    Index running = 0;
    for (std::size_t symbol = 0; symbol < alphabet; ++symbol) {
        bucket_starts[symbol] = running;
        running += bucket_sizes[symbol];
    }
}

auto collect_lms(const SaInput& input, SaLevel& level) -> std::size_t {
    ensure_size(level.lms_index, input.length);
    ensure_size(level.lms, (input.length / 2) + 2);
    Index* const lms_index = level.lms_index.data();
    Index* const lms = level.lms.data();
    const std::uint8_t* const types = level.types.data();
    std::size_t lms_count = 0;
    for (std::size_t position = 1; position < input.length; ++position) {
        const bool is_lms = types[position] == kSType && types[position - 1] == kLType;
        lms[lms_count] = static_cast<Index>(position);
        lms_index[position] = static_cast<Index>(lms_count);
        lms_count += is_lms ? 1U : 0U;
    }
    return lms_count;
}

auto induce_order(const SaInput& input, SaLevel& level, const Index* order, const std::size_t order_count) -> void {
    const std::size_t length = input.length;
    const std::size_t alphabet = static_cast<std::size_t>(input.upper) + 1;
    const Index* const symbols = input.symbols;
    const std::uint8_t* const types = level.types.data();
    Index* const suffix_order = level.sa.data();
    Index* const cursor = level.cursor.data();
    const Index* const bucket_starts = level.bucket_starts.data();
    const Index* const bucket_sizes = level.bucket_sizes.data();

    std::fill_n(suffix_order, length, kInvalid);

    for (std::size_t symbol = 0; symbol < alphabet; ++symbol) {
        cursor[symbol] = bucket_starts[symbol] + bucket_sizes[symbol];
    }
    for (std::size_t index = order_count; index-- > 0;) {
        const Index position = order[index];
        suffix_order[--cursor[symbols[position]]] = position;
    }

    std::copy(bucket_starts, bucket_starts + alphabet, cursor);
    for (std::size_t index = 0; index < length; ++index) {
        const Index position = suffix_order[index];
        if (position > 0 && position < length && types[position - 1] == kLType) {
            const Index candidate = position - 1;
            suffix_order[cursor[symbols[candidate]]++] = candidate;
        }
    }

    for (std::size_t symbol = 0; symbol < alphabet; ++symbol) {
        cursor[symbol] = bucket_starts[symbol] + bucket_sizes[symbol];
    }
    for (std::size_t index = length; index-- > 0;) {
        const Index position = suffix_order[index];
        if (position > 0 && position < length && types[position - 1] == kSType) {
            const Index candidate = position - 1;
            suffix_order[--cursor[symbols[candidate]]] = candidate;
        }
    }
}

auto collect_sorted_lms(const SaInput& input, SaLevel& level, const std::size_t lms_count) -> void {
    ensure_size(level.sorted_lms, lms_count + 1);
    Index* const sorted_lms = level.sorted_lms.data();
    const Index* const suffix_order = level.sa.data();
    const std::uint8_t* const types = level.types.data();
    std::size_t sorted_count = 0;
    for (std::size_t index = 0; index < input.length; ++index) {
        const Index position = suffix_order[index];
        const bool is_lms = position < input.length && position > 0 && types[position] == kSType && types[position - 1] == kLType;
        sorted_lms[sorted_count] = position;
        sorted_count += is_lms ? 1U : 0U;
    }
}

auto prepare_next_lms(const SaInput& input, SaLevel& level) -> void {
    ensure_size(level.next_lms, input.length);
    Index* const next_lms = level.next_lms.data();
    const std::uint8_t* const types = level.types.data();
    auto upcoming = static_cast<Index>(input.length - 1);
    next_lms[upcoming] = upcoming;
    for (std::size_t index = input.length - 1; index-- > 0;) {
        next_lms[index] = upcoming;
        const bool is_lms = index > 0 && types[index] == kSType && types[index - 1] == kLType;
        upcoming = is_lms ? static_cast<Index>(index) : upcoming;
    }
}

auto name_lms(const SaInput& input, SaLevel& level, const std::size_t lms_count) -> Index {
    ensure_size(level.reduced, lms_count);
    Index* const reduced = level.reduced.data();
    const Index* const sorted_lms = level.sorted_lms.data();
    const Index* const next_lms = level.next_lms.data();
    const Index* const lms_index = level.lms_index.data();
    const Index* const symbols = input.symbols;

    Index reduced_upper = 0;
    reduced[lms_index[sorted_lms[0]]] = 0;
    for (std::size_t index = 1; index < lms_count; ++index) {
        const Index left = sorted_lms[index - 1];
        const Index right = sorted_lms[index];
        const auto left_span = static_cast<std::size_t>(next_lms[left] - left);
        const auto right_span = static_cast<std::size_t>(next_lms[right] - right);
        bool same = left_span == right_span;
        if (same) {
            for (std::size_t offset = 0; offset <= left_span; ++offset) {
                if (symbols[left + offset] != symbols[right + offset]) {
                    same = false;
                    break;
                }
            }
        }
        if (!same) {
            ++reduced_upper;
        }
        reduced[lms_index[right]] = reduced_upper;
    }
    return reduced_upper;
}

auto sa_is(const SaInput& input, const std::size_t depth) -> const std::vector<Index>& {
    SaLevel& level = ensure_sa_level(depth);
    ensure_size(level.sa, input.length);
    Index* const suffix_order = level.sa.data();

    if (input.length == 1) {
        suffix_order[0] = 0;
        return level.sa;
    }
    if (input.length == 2) {
        const bool ordered = input.symbols[0] < input.symbols[1];
        suffix_order[0] = ordered ? 0 : 1;
        suffix_order[1] = ordered ? 1 : 0;
        return level.sa;
    }

    prepare_types(input, level);
    prepare_buckets(input, level);
    const std::size_t lms_count = collect_lms(input, level);
    induce_order(input, level, level.lms.data(), lms_count);

    collect_sorted_lms(input, level, lms_count);
    prepare_next_lms(input, level);
    const Index reduced_upper = name_lms(input, level, lms_count);

    if (reduced_upper + 1 < lms_count) {
        const SaInput child_input{.symbols = level.reduced.data(), .length = lms_count, .upper = reduced_upper};
        const Index* const child_order = sa_is(child_input, depth + 1).data();
        SaLevel& reloaded = ensure_sa_level(depth);
        Index* const sorted_lms = reloaded.sorted_lms.data();
        const Index* const lms = reloaded.lms.data();
        for (std::size_t index = 0; index < lms_count; ++index) {
            sorted_lms[index] = lms[child_order[index]];
        }
    } else {
        Index* const sorted_lms = level.sorted_lms.data();
        const Index* const lms = level.lms.data();
        const Index* const reduced = level.reduced.data();
        for (std::size_t index = 0; index < lms_count; ++index) {
            sorted_lms[reduced[index]] = lms[index];
        }
    }

    SaLevel& final_level = ensure_sa_level(depth);
    induce_order(input, final_level, final_level.sorted_lms.data(), lms_count);
    return final_level.sa;
}

auto build_suffix_array_sa_is(const std::string& text, Scratch& scratch) -> const Index* {
    const std::size_t length = text.size();
    ensure_size(scratch.symbols, length + 1);
    Index* const symbols = scratch.symbols.data();
    for (std::size_t index = 0; index < length; ++index) {
        symbols[index] = static_cast<Index>(static_cast<unsigned char>(text[index]) - 'a') + 1;
    }
    symbols[length] = 0;

    const SaInput input{.symbols = symbols, .length = length + 1, .upper = kMaxSymbol};
    const std::vector<Index>& suffixes = sa_is(input, 0);
    return suffixes.data() + 1;
}

auto build_suffix_array(const std::string& text, Scratch& scratch) -> const Index* {
    const Index total = static_cast<Index>(text.size()) + 1;
    ensure_size(scratch.order, total);
    ensure_size(scratch.next_order, total);
    ensure_size(scratch.equivalence, total);
    ensure_size(scratch.next_equivalence, total);
    ensure_size(scratch.bucket_ends, total);
    ensure_size(scratch.next_bucket_ends, total);

    Index class_count = build_initial_order(text, scratch);
    std::size_t rounds = 0;
    for (Index width = 1; width < total && class_count < total; width <<= 1U) {
        sort_shifted(scratch, width, total);
        class_count = refine_order(scratch, width, total);
        ++rounds;
        if (rounds == kComplexityProbeRounds && static_cast<std::size_t>(class_count) * 4 < static_cast<std::size_t>(total) * 3) {
            return build_suffix_array_sa_is(text, scratch);
        }
    }
    return scratch.order.data() + 1;
}

auto find_longest_duplicate(const std::string& text) -> std::string {
    const std::size_t length = text.size();
    if (length < 2) {
        return {};
    }

    thread_local Scratch scratch;
    const std::size_t period = minimal_period(text, scratch.prefix);
    if (period * 2 <= length) {
        return text.substr(period, length - period);
    }

    const Index* const suffixes = build_suffix_array(text, scratch);

    ensure_size(scratch.rank, length);
    Index* const rank = scratch.rank.data();
    for (std::size_t index = 0; index < length; ++index) {
        rank[suffixes[index]] = static_cast<Index>(index);
    }

    const char* const data = text.data();
    std::size_t best_length = 0;
    std::size_t best_start = 0;
    std::size_t matched = 0;
    for (std::size_t start = 0; start < length; ++start) {
        const Index order_index = rank[start];
        if (order_index == 0) {
            matched = 0;
            continue;
        }

        const std::size_t other = suffixes[order_index - 1];
        const char* const left = data + start;
        const char* const right = data + other;
        while (left[matched] == right[matched]) {
            ++matched;
        }
        if (matched > best_length) {
            best_length = matched;
            best_start = start;
        }
        if (matched > 0) {
            --matched;
        }
    }

    if (best_length == 0) {
        return {};
    }
    return text.substr(best_start, best_length);
}

}  // namespace

class Solution {
public:
    auto longestDupSubstring(std::string s) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param,readability-identifier-length): LeetCode template requires a non-static member function with a by-value parameter and fixes the parameter name
        return find_longest_duplicate(s);
    }
};

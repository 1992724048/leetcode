#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <string_view>
#include <vector>

// NOLINTBEGIN(cppcoreguidelines-pro-bounds-constant-array-index): fixed-capacity trie pool, plan and word buffers are indexed by validated bounds
namespace {

using NodeIndex = std::int32_t;
using EdgeIndex = std::int32_t;

constexpr NodeIndex kNoIndex = -1;
constexpr std::size_t kMaxWordLength = 64;
constexpr std::size_t kMaxTrieNodes = std::size_t{1} << 20U;
constexpr std::size_t kMaxTrieEdges = std::size_t{1} << 20U;

struct TrieNode {
    NodeIndex first_edge;
    bool end;
};

struct TrieEdge {
    NodeIndex child;
    EdgeIndex next;
    char letter;
};

class TriePool {
public:
    auto reset() -> void {
        node_count_ = 0;
        edge_count_ = 0;
    }

    auto create_node() -> NodeIndex {
        const auto created = static_cast<NodeIndex>(node_count_);
        ++node_count_;
        nodes_[static_cast<std::size_t>(created)].first_edge = kNoIndex;
        nodes_[static_cast<std::size_t>(created)].end = false;
        return created;
    }

    auto create_edge(const TrieEdge& created) -> EdgeIndex {
        const auto index = static_cast<EdgeIndex>(edge_count_);
        ++edge_count_;
        edges_[static_cast<std::size_t>(index)] = created;
        return index;
    }

    auto node(const NodeIndex index) -> TrieNode& {
        return nodes_[static_cast<std::size_t>(index)];
    }

    auto edge(const EdgeIndex index) -> TrieEdge& {
        return edges_[static_cast<std::size_t>(index)];
    }

private:
    std::array<TrieNode, kMaxTrieNodes> nodes_;
    std::array<TrieEdge, kMaxTrieEdges> edges_;
    std::size_t node_count_;
    std::size_t edge_count_;
};

auto shared_pool() -> TriePool& {
    static TriePool pool;
    pool.reset();
    return pool;
}

[[nodiscard]] auto is_letter(const char value) -> bool {
    return value != '{' && value != '}' && value != ',';
}

struct BuildResult {
    NodeIndex root;
    std::size_t multiplicity;
};

class TrieBuilder {
public:
    TrieBuilder(const std::string_view expression, TriePool& pool) : expression_(expression), pool_(&pool) {}

    auto build() -> BuildResult {
        return parse_union();
    }

private:
    auto make_literal_run() -> BuildResult {
        const NodeIndex root = pool_->create_node();
        NodeIndex current = root;
        while (pos_ < expression_.size() && is_letter(expression_[pos_])) {
            const NodeIndex next = pool_->create_node();
            const auto edge = pool_->create_edge(TrieEdge{.child = next, .next = kNoIndex, .letter = expression_[pos_]});
            pool_->node(current).first_edge = edge;
            current = next;
            ++pos_;
        }
        pool_->node(current).end = true;
        return BuildResult{.root = root, .multiplicity = 1};
    }

    auto clone_trie(const NodeIndex source) -> NodeIndex {
        const NodeIndex copy = pool_->create_node();
        pool_->node(copy).end = pool_->node(source).end;
        EdgeIndex* link = &pool_->node(copy).first_edge;
        for (EdgeIndex current = pool_->node(source).first_edge; current != kNoIndex; current = pool_->edge(current).next) {
            const NodeIndex child_copy = clone_trie(pool_->edge(current).child);
            const char letter = pool_->edge(current).letter;
            const auto created = pool_->create_edge(TrieEdge{.child = child_copy, .next = kNoIndex, .letter = letter});
            *link = created;
            link = &pool_->edge(created).next;
        }
        return copy;
    }

    auto merge_clone(const NodeIndex target, const NodeIndex source) -> void {
        if (pool_->node(source).end) {
            pool_->node(target).end = true;
        }
        EdgeIndex* link = &pool_->node(target).first_edge;
        EdgeIndex current = pool_->node(source).first_edge;
        while (current != kNoIndex) {
            const char letter = pool_->edge(current).letter;
            while (*link != kNoIndex && pool_->edge(*link).letter < letter) {
                link = &pool_->edge(*link).next;
            }
            if (*link != kNoIndex && pool_->edge(*link).letter == letter) {
                merge_clone(pool_->edge(*link).child, pool_->edge(current).child);
                link = &pool_->edge(*link).next;
            } else {
                const NodeIndex child_copy = clone_trie(pool_->edge(current).child);
                const auto created = pool_->create_edge(TrieEdge{.child = child_copy, .next = *link, .letter = letter});
                *link = created;
                link = &pool_->edge(created).next;
            }
            current = pool_->edge(current).next;
        }
    }

    auto merge_trie(const NodeIndex target, const NodeIndex source) -> void {
        if (pool_->node(source).end) {
            pool_->node(target).end = true;
        }
        EdgeIndex* link = &pool_->node(target).first_edge;
        EdgeIndex current = pool_->node(source).first_edge;
        while (current != kNoIndex) {
            const EdgeIndex next_edge = pool_->edge(current).next;
            const char letter = pool_->edge(current).letter;
            while (*link != kNoIndex && pool_->edge(*link).letter < letter) {
                link = &pool_->edge(*link).next;
            }
            if (*link != kNoIndex && pool_->edge(*link).letter == letter) {
                merge_trie(pool_->edge(*link).child, pool_->edge(current).child);
                link = &pool_->edge(*link).next;
            } else {
                pool_->edge(current).next = *link;
                *link = current;
                link = &pool_->edge(current).next;
            }
            current = next_edge;
        }
    }

    auto concat_into(const NodeIndex target_root, const NodeIndex suffix_root) -> void {
        for (EdgeIndex current = pool_->node(target_root).first_edge; current != kNoIndex; current = pool_->edge(current).next) {
            concat_into(pool_->edge(current).child, suffix_root);
        }
        if (pool_->node(target_root).end) {
            pool_->node(target_root).end = false;
            merge_clone(target_root, suffix_root);
        }
    }

    auto parse_sequence() -> BuildResult {
        BuildResult result{.root = kNoIndex, .multiplicity = 1};
        while (pos_ < expression_.size() && expression_[pos_] != '}' && expression_[pos_] != ',') {
            BuildResult factor{.root = kNoIndex, .multiplicity = 1};
            if (expression_[pos_] == '{') {
                ++pos_;
                factor = parse_union();
                ++pos_;
            } else {
                factor = make_literal_run();
            }
            if (result.root == kNoIndex) {
                result = factor;
            } else {
                concat_into(result.root, factor.root);
                result.multiplicity *= factor.multiplicity;
            }
        }
        return result;
    }

    auto parse_union() -> BuildResult {
        BuildResult result = parse_sequence();
        while (pos_ < expression_.size() && expression_[pos_] == ',') {
            ++pos_;
            const BuildResult next = parse_sequence();
            merge_trie(result.root, next.root);
            result.multiplicity += next.multiplicity;
        }
        return result;
    }

    std::string_view expression_;
    std::size_t pos_ = 0;
    TriePool* pool_;
};

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters): recursive trie walk passes (root, depth) in fixed order
auto emit_words(TriePool& pool, const NodeIndex root, const std::size_t depth, std::array<char, kMaxWordLength>& buffer, std::vector<std::string>& words) -> void {
    if (pool.node(root).end) {
        words.emplace_back(buffer.data(), depth);
    }
    for (EdgeIndex current = pool.node(root).first_edge; current != kNoIndex; current = pool.edge(current).next) {
        buffer[depth] = pool.edge(current).letter;
        emit_words(pool, pool.edge(current).child, depth + 1, buffer, words);
    }
}

struct FastFactor {
    std::uint8_t begin;
    std::uint8_t count;
};

struct FastPlan {
    std::array<std::string_view, kMaxWordLength> word_pool{};
    std::array<FastFactor, kMaxWordLength> factors{};
    std::size_t word_count{};
    std::size_t factor_count{};
    std::size_t total_words{};
};

auto add_fast_factor(FastPlan& plan, const std::size_t begin, const std::size_t count) -> void {
    plan.factors[plan.factor_count] = FastFactor{.begin = static_cast<std::uint8_t>(begin), .count = static_cast<std::uint8_t>(count)};
    ++plan.factor_count;
    plan.total_words *= count;
}

auto validate_fast_factor(FastPlan& plan, const std::size_t begin, const std::size_t count) -> bool {
    auto first = plan.word_pool.begin() + static_cast<std::ptrdiff_t>(begin);
    std::sort(first, first + static_cast<std::ptrdiff_t>(count));
    for (std::size_t i = 1; i < count; ++i) {
        if (plan.word_pool[begin + i].starts_with(plan.word_pool[begin + i - 1])) {
            return false;
        }
    }
    return true;
}

auto take_literal_run(const std::string_view expression, std::size_t& pos) -> std::string_view {
    const std::size_t start = pos;
    while (pos < expression.size() && is_letter(expression[pos])) {
        ++pos;
    }
    return {expression.data() + start, pos - start};
}

auto parse_fast_brace(const std::string_view expression, std::size_t& pos, FastPlan& plan) -> bool {
    ++pos;
    const std::size_t begin = plan.word_count;
    while (true) {
        if (pos >= expression.size() || !is_letter(expression[pos])) {
            return false;
        }
        plan.word_pool[plan.word_count] = take_literal_run(expression, pos);
        ++plan.word_count;
        if (pos >= expression.size()) {
            return false;
        }
        if (expression[pos] == ',') {
            ++pos;
            continue;
        }
        if (expression[pos] == '}') {
            ++pos;
            break;
        }
        return false;
    }
    const std::size_t count = plan.word_count - begin;
    if (!validate_fast_factor(plan, begin, count)) {
        return false;
    }
    add_fast_factor(plan, begin, count);
    return true;
}

auto parse_fast_factor(const std::string_view expression, std::size_t& pos, FastPlan& plan) -> bool {
    if (expression[pos] == '{') {
        return parse_fast_brace(expression, pos, plan);
    }
    if (!is_letter(expression[pos])) {
        return false;
    }
    const std::size_t begin = plan.word_count;
    plan.word_pool[plan.word_count] = take_literal_run(expression, pos);
    ++plan.word_count;
    add_fast_factor(plan, begin, 1);
    return true;
}

auto try_build_fast_plan(const std::string_view expression, FastPlan& plan) -> bool {
    plan.word_count = 0;
    plan.factor_count = 0;
    plan.total_words = 1;
    std::size_t pos = 0;
    while (pos < expression.size()) {
        if (!parse_fast_factor(expression, pos, plan)) {
            return false;
        }
    }
    return plan.factor_count > 0;
}

auto emit_fast(const FastPlan& plan, const std::size_t factor_index, const std::size_t depth, std::array<char, kMaxWordLength>& buffer, std::vector<std::string>& words) -> void {
    const FastFactor factor = plan.factors[factor_index];
    if (factor_index + 1 == plan.factor_count) {
        for (std::size_t i = 0; i < factor.count; ++i) {
            const std::string_view word = plan.word_pool[factor.begin + i];
            if (word.size() == 1) {
                buffer[depth] = word[0];
                words.emplace_back(buffer.data(), depth + 1);
            } else {
                std::memcpy(buffer.data() + depth, word.data(), word.size());
                words.emplace_back(buffer.data(), depth + word.size());
            }
        }
        return;
    }
    for (std::size_t i = 0; i < factor.count; ++i) {
        const std::string_view word = plan.word_pool[factor.begin + i];
        if (word.size() == 1) {
            buffer[depth] = word[0];
            emit_fast(plan, factor_index + 1, depth + 1, buffer, words);
        } else {
            std::memcpy(buffer.data() + depth, word.data(), word.size());
            emit_fast(plan, factor_index + 1, depth + word.size(), buffer, words);
        }
    }
}

}  // namespace
// NOLINTEND(cppcoreguidelines-pro-bounds-constant-array-index)

class Solution {
public:
    auto braceExpansionII(std::string expression) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        FastPlan plan{};
        if (try_build_fast_plan(expression, plan)) {
            std::vector<std::string> words;
            words.reserve(plan.total_words);
            std::array<char, kMaxWordLength> buffer{};
            emit_fast(plan, 0, 0, buffer, words);
            return words;
        }
        TriePool& pool = shared_pool();
        TrieBuilder builder(expression, pool);
        const BuildResult result = builder.build();
        std::vector<std::string> words;
        words.reserve(result.multiplicity);
        std::array<char, kMaxWordLength> buffer{};
        emit_words(pool, result.root, 0, buffer, words);
        return words;
    }
};

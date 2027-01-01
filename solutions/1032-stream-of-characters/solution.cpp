#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>

// Aho-Corasick automaton over the given words, built from a compact trie.
// Nodes are laid out in breadth-first order; each node stores a 26-bit child mask
// plus a slice of the children array sorted by character, so child lookup is
// mask test + popcount. Query walks failure links (amortized O(1) per character).
class StreamChecker {
public:
    explicit StreamChecker(std::vector<std::string>& words) {
        std::size_t total_length = 0;
        for (const std::string& word : words) {
            total_length += word.size();
        }

        std::vector<const std::string*> sorted;
        sorted.reserve(words.size());
        for (const std::string& word : words) {
            sorted.push_back(&word);
        }
        std::ranges::sort(sorted, [](const std::string* left, const std::string* right) -> bool {
            return *left < *right;
        });

        // Raw arrays avoid value-initializing unused slots; every slot that is read is written first.
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): raw backing storage skips value-initialization
        nodes_ = std::unique_ptr<Node[]>(new Node[total_length + 1]);
        // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): raw backing storage skips value-initialization
        children_ = std::unique_ptr<std::int32_t[]>(new std::int32_t[total_length]);
        build_trie(sorted);
        build_failure_links();
    }

    auto query(char letter) -> bool {
        const auto bit = static_cast<std::uint32_t>(1U) << static_cast<std::uint32_t>(letter - 'a');
        for (;;) {
            const auto node_index = static_cast<std::size_t>(state_);
            const std::uint32_t mask = nodes_[node_index].mask;
            if ((mask & bit) != 0) {
                const std::uint32_t below = mask & (bit - 1U);
                const auto rank = static_cast<std::size_t>(std::popcount(below));
                state_ = children_[static_cast<std::size_t>(nodes_[node_index].first) + rank];
                break;
            }
            if (state_ == 0) {
                break;
            }
            state_ = static_cast<std::int32_t>(nodes_[node_index].link & kLinkMask);
        }

        return (nodes_[static_cast<std::size_t>(state_)].link & kOutputBit) != 0;
    }

private:
    static constexpr std::uint32_t kOutputBit = 0x80000000U;
    static constexpr std::uint32_t kLinkMask = 0x7FFFFFFFU;

    // mask: children present (bit i = letter 'a' + i); first: start of the children slice.
    // link: high bit = terminal/output flag, low 31 bits = failure link (valid after construction).
    // While the trie is being built, first/link temporarily hold the pending word range [lo, hi).
    struct Node {
        std::uint32_t mask;
        std::int32_t first;
        std::uint32_t link;
    };

    auto build_trie(const std::vector<const std::string*>& sorted) -> void {
        nodes_[0].first = 0;
        nodes_[0].link = static_cast<std::uint32_t>(sorted.size());
        std::size_t node_count = 1;
        std::size_t child_count = 0;
        std::size_t level_begin = 0;
        std::size_t level_end = 1;
        std::size_t depth = 0;
        while (level_begin < level_end) {
            for (std::size_t node = level_begin; node < level_end; ++node) {
                const auto range_begin = nodes_[node].first;
                const auto range_end = static_cast<std::int32_t>(nodes_[node].link);
                std::int32_t index = range_begin;
                while (index < range_end && (*sorted[static_cast<std::size_t>(index)]).size() == depth) {
                    ++index;
                }
                const std::uint32_t output = index > range_begin ? kOutputBit : 0U;

                const auto first = static_cast<std::int32_t>(child_count);
                std::uint32_t mask = 0;
                while (index < range_end) {
                    const std::string& word = *sorted[static_cast<std::size_t>(index)];
                    const char letter = word[depth];
                    std::int32_t end = index + 1;
                    while (end < range_end) {
                        const std::string& other = *sorted[static_cast<std::size_t>(end)];
                        if (other.size() <= depth || other[depth] != letter) {
                            break;
                        }
                        ++end;
                    }

                    const std::size_t child = node_count++;
                    children_[child_count++] = static_cast<std::int32_t>(child);
                    mask |= 1U << static_cast<std::uint32_t>(letter - 'a');
                    nodes_[child].first = index;
                    nodes_[child].link = static_cast<std::uint32_t>(end);
                    index = end;
                }

                nodes_[node].mask = mask;
                nodes_[node].first = first;
                nodes_[node].link = output;
            }
            level_begin = level_end;
            level_end = node_count;
            ++depth;
        }
        node_count_ = node_count;
    }

    auto build_failure_links() -> void {
        for (std::size_t node = 1; node < node_count_; ++node) {
            std::uint32_t mask = nodes_[node].mask;
            const auto first = static_cast<std::size_t>(nodes_[node].first);
            std::size_t rank = 0;
            while (mask != 0) {
                const auto slot = static_cast<std::uint32_t>(std::countr_zero(mask));
                const std::uint32_t bit = 1U << slot;
                mask ^= bit;
                const auto child = static_cast<std::size_t>(children_[first + rank]);
                ++rank;

                auto fail_index = static_cast<std::size_t>(nodes_[node].link & kLinkMask);
                std::uint32_t fail_mask = nodes_[fail_index].mask;
                while ((fail_mask & bit) == 0 && fail_index != 0) {
                    fail_index = static_cast<std::size_t>(nodes_[fail_index].link & kLinkMask);
                    fail_mask = nodes_[fail_index].mask;
                }
                std::size_t fallback = 0;
                if ((fail_mask & bit) != 0) {
                    const auto below = static_cast<std::size_t>(std::popcount(fail_mask & (bit - 1U)));
                    fallback = static_cast<std::size_t>(children_[static_cast<std::size_t>(nodes_[fail_index].first) + below]);
                }

                const std::uint32_t output = (nodes_[child].link | nodes_[fallback].link) & kOutputBit;
                nodes_[child].link = static_cast<std::uint32_t>(fallback) | output;
            }
        }
    }

    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): raw backing storage skips value-initialization
    std::unique_ptr<Node[]> nodes_;
    // NOLINTNEXTLINE(cppcoreguidelines-avoid-c-arrays,modernize-avoid-c-arrays): raw backing storage skips value-initialization
    std::unique_ptr<std::int32_t[]> children_;
    std::size_t node_count_ = 0;
    std::int32_t state_ = 0;
};

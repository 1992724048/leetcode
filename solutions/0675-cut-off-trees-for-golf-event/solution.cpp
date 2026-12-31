#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <utility>
#include <variant>
#include <vector>

namespace {

constexpr std::uint16_t kBlocked = 0xFFFFU;
constexpr std::uint16_t kNone = 0xFFFFU;
constexpr unsigned kCoordBits = 8;
constexpr unsigned kCoordMask = (1U << kCoordBits) - 1U;
constexpr unsigned kKeyLowBits = 2 * kCoordBits;
constexpr unsigned kEpochShift = 16;
constexpr std::uint64_t kKeyCoordMask = (static_cast<std::uint64_t>(1) << kKeyLowBits) - 1U;

// Coordinates live in a flat padded grid and pack into 16 bits (grid sides are at most 50).
struct GridShape {
    int rows;
    int width;

    [[nodiscard]] constexpr auto padded_size() const -> std::size_t {
        return static_cast<std::size_t>(width) * static_cast<std::size_t>(rows + 2);
    }

    [[nodiscard]] constexpr auto index(const int row, const int col) const -> std::size_t {
        return (static_cast<std::size_t>(row) * static_cast<std::size_t>(width)) + static_cast<std::size_t>(col);
    }

    // NOLINTNEXTLINE(bugprone-easily-swappable-parameters): row and column occupy fixed bit fields; the round-trip in callers fixes their order
    [[nodiscard]] static constexpr auto pack(const int row, const int col) -> std::uint16_t {
        const auto unsigned_row = static_cast<unsigned>(row);
        const auto unsigned_col = static_cast<unsigned>(col);
        return static_cast<std::uint16_t>((unsigned_row << kCoordBits) | unsigned_col);
    }
};

[[nodiscard]] constexpr auto packed_row(const std::uint16_t packed) -> int {
    return static_cast<int>(static_cast<unsigned>(packed) >> kCoordBits);
}

[[nodiscard]] constexpr auto packed_col(const std::uint16_t packed) -> int {
    return static_cast<int>(static_cast<unsigned>(packed) & kCoordMask);
}

struct GridProfile {
    bool is_forest = true;
    int open_count = 0;
    int low_degree_count = 0;
};

struct SearchEndpoints {
    int start;
    int goal;
};

auto profile_passable(const std::vector<std::uint16_t>& mask, const int width) -> GridProfile {
    const auto stride = static_cast<std::size_t>(width);
    GridProfile profile;
    for (std::size_t cell = 0; cell < mask.size(); ++cell) {
        if (mask[cell] == kBlocked) {
            continue;
        }
        ++profile.open_count;
        const int degree = static_cast<int>(mask[cell - 1] != kBlocked) +
                           static_cast<int>(mask[cell + 1] != kBlocked) +
                           static_cast<int>(mask[cell - stride] != kBlocked) +
                           static_cast<int>(mask[cell + stride] != kBlocked);
        if (degree <= 2) {
            ++profile.low_degree_count;
        }
    }
    return profile;
}

auto find_root(std::vector<std::uint16_t>& roots, const std::uint16_t value) -> std::uint16_t {
    std::uint16_t current = value;
    while (roots[current] != current) {
        roots[current] = roots[roots[current]];
        current = roots[current];
    }
    return current;
}

auto has_cycle(const std::vector<std::uint16_t>& mask, const int width) -> bool {
    const auto stride = static_cast<std::size_t>(width);
    std::vector<std::uint16_t> roots(mask.size());
    for (std::size_t cell = 0; cell < roots.size(); ++cell) {
        roots[cell] = static_cast<std::uint16_t>(cell);
    }

    for (std::size_t cell = 0; cell < mask.size(); ++cell) {
        if (mask[cell] == kBlocked) {
            continue;
        }
        for (const std::size_t neighbor : {cell + 1, cell + stride}) {
            if (mask[neighbor] == kBlocked) {
                continue;
            }
            const std::uint16_t first = find_root(roots, static_cast<std::uint16_t>(cell));
            const std::uint16_t second = find_root(roots, static_cast<std::uint16_t>(neighbor));
            if (first == second) {
                return true;
            }
            roots[second] = first;
        }
    }
    return false;
}

auto analyze_grid(const std::vector<std::uint16_t>& mask, const GridShape& shape) -> GridProfile {
    GridProfile profile = profile_passable(mask, shape.width);
    profile.is_forest = !has_cycle(mask, shape.width);
    return profile;
}

struct ForestLayout {
    std::vector<std::uint16_t> parent;
    std::vector<std::uint16_t> open_cells;
    int max_depth = 0;
};

class TreeDistanceIndex {
public:
    TreeDistanceIndex(const GridShape& shape, const std::vector<std::uint16_t>& mask)
        : width_(shape.width), padded_size_(shape.padded_size()) {
        component_.assign(padded_size_, 0);
        depth_.assign(padded_size_, 0);
        const ForestLayout layout = label_components(mask, shape);
        levels_ = std::max(1, std::bit_width(static_cast<unsigned>(layout.max_depth)));
        build_ancestors(layout);
    }

    [[nodiscard]] auto query(const SearchEndpoints& endpoints) const -> int {
        const int start_index = endpoints.start;
        const int goal_index = endpoints.goal;
        const std::uint16_t goal_component = component_[static_cast<std::size_t>(goal_index)];
        if (goal_component == 0) {
            return -1;
        }

        if (component_[static_cast<std::size_t>(start_index)] == 0) {
            int best = -1;
            const std::array<int, 4> neighbor_offsets{-width_, width_, -1, 1};
            for (const int offset : neighbor_offsets) {
                const int neighbor = start_index + offset;
                if (component_[static_cast<std::size_t>(neighbor)] != goal_component) {
                    continue;
                }
                const int candidate = 1 + tree_distance(neighbor, goal_index);
                best = best < 0 ? candidate : std::min(best, candidate);
            }
            return best;
        }

        if (component_[static_cast<std::size_t>(start_index)] != goal_component) {
            return -1;
        }
        return tree_distance(start_index, goal_index);
    }

private:
    // Labels each connected component by breadth-first traversal of the tree and records the
    // parent/depth of every open cell for binary-lifting LCA queries.
    auto label_components(const std::vector<std::uint16_t>& mask, const GridShape& shape) -> ForestLayout {
        ForestLayout layout;
        layout.parent.assign(padded_size_, 0);
        layout.open_cells.reserve(padded_size_);
        const std::array<int, 4> neighbor_offsets{-shape.width, shape.width, -1, 1};

        std::uint16_t component_id = 0;
        for (std::size_t cell = 0; cell < padded_size_; ++cell) {
            if (mask[cell] == kBlocked || component_[cell] != 0) {
                continue;
            }

            ++component_id;
            component_[cell] = component_id;
            layout.parent[cell] = static_cast<std::uint16_t>(cell);
            const std::size_t component_begin = layout.open_cells.size();
            layout.open_cells.push_back(static_cast<std::uint16_t>(cell));
            for (std::size_t head = component_begin; head < layout.open_cells.size(); ++head) {
                const std::size_t current = layout.open_cells[head];
                layout.max_depth = std::max(layout.max_depth, static_cast<int>(depth_[current]) + 1);
                for (const int offset : neighbor_offsets) {
                    const auto neighbor = static_cast<std::size_t>(static_cast<std::ptrdiff_t>(current) + offset);
                    if (mask[neighbor] == kBlocked || component_[neighbor] != 0) {
                        continue;
                    }
                    component_[neighbor] = component_id;
                    layout.parent[neighbor] = static_cast<std::uint16_t>(current);
                    depth_[neighbor] = static_cast<std::uint16_t>(depth_[current] + 1);
                    layout.open_cells.push_back(static_cast<std::uint16_t>(neighbor));
                }
            }
        }
        return layout;
    }

    // Ancestors are stored per cell (levels contiguous) so LCA walks hit a single cache line.
    void build_ancestors(const ForestLayout& layout) {
        const auto levels = static_cast<std::size_t>(levels_);
        ancestors_.resize(levels * padded_size_);
        for (const std::uint16_t cell : layout.open_cells) {
            ancestors_[(static_cast<std::size_t>(cell) * levels) + 0] = layout.parent[cell];
        }
        for (std::size_t level = 1; level < levels; ++level) {
            for (const std::uint16_t cell : layout.open_cells) {
                const std::uint16_t hidden = ancestors_[(static_cast<std::size_t>(cell) * levels) + level - 1];
                ancestors_[(static_cast<std::size_t>(cell) * levels) + level] =
                    ancestors_[(static_cast<std::size_t>(hidden) * levels) + level - 1];
            }
        }
    }

    [[nodiscard]] auto tree_distance(const int first, const int second) const -> int {
        const std::uint16_t* depth = depth_.data();
        const std::uint16_t* ancestors = ancestors_.data();
        const auto levels = static_cast<std::size_t>(levels_);
        int deep = first;
        int shallow = second;
        if (depth[deep] < depth[shallow]) {
            std::swap(deep, shallow);
        }

        auto lift = static_cast<unsigned>(depth[deep] - depth[shallow]);
        for (std::size_t level = 0; lift != 0; ++level, lift >>= 1U) {
            if ((lift & 1U) != 0) {
                deep = ancestors[(static_cast<std::size_t>(deep) * levels) + level];
            }
        }

        int lca = deep;
        if (deep != shallow) {
            const int top_level = std::bit_width(static_cast<unsigned>(depth[deep])) - 1;
            for (int level = top_level; level >= 0; --level) {
                const int deep_ancestor = ancestors[(static_cast<std::size_t>(deep) * levels) + static_cast<std::size_t>(level)];
                const int shallow_ancestor = ancestors[(static_cast<std::size_t>(shallow) * levels) + static_cast<std::size_t>(level)];
                if (deep_ancestor != shallow_ancestor) {
                    deep = deep_ancestor;
                    shallow = shallow_ancestor;
                }
            }
            lca = ancestors[static_cast<std::size_t>(deep) * levels];
        }

        return depth[first] + depth[second] - (2 * depth[lca]);
    }

    int width_;
    std::size_t padded_size_;
    int levels_ = 1;
    std::vector<std::uint16_t> component_;
    std::vector<std::uint16_t> depth_;
    std::vector<std::uint16_t> ancestors_;
};

class LevelBfs {
public:
    LevelBfs(const GridShape& shape, std::vector<std::uint16_t>&& mask)
        : width_(shape.width),
          state_(std::move(mask)),
          queue_(static_cast<std::size_t>(shape.rows) * static_cast<std::size_t>(shape.width - 2)) {}

    [[nodiscard]] auto query(const SearchEndpoints& endpoints) -> int {
        const int start_index = endpoints.start;
        const int goal_index = endpoints.goal;
        ++stamp_;
        std::uint16_t* state = state_.data();
        std::uint16_t* queue = queue_.data();
        const int width = width_;
        const std::uint16_t stamp = stamp_;

        std::size_t head = 0;
        std::size_t tail = 0;
        queue[tail++] = static_cast<std::uint16_t>(start_index);
        state[start_index] = std::max(state[start_index], stamp);

        int steps = 0;
        while (head < tail) {
            ++steps;
            const std::size_t level_end = tail;
            while (head < level_end) {
                const int current = queue[head++];
                const std::array<int, 4> neighbor_offsets{-width, width, -1, 1};
                for (const int offset : neighbor_offsets) {
                    const int next = current + offset;
                    if (state[next] >= stamp) {
                        continue;
                    }
                    if (next == goal_index) {
                        return steps;
                    }
                    state[next] = stamp;
                    queue[tail++] = static_cast<std::uint16_t>(next);
                }
            }
        }

        return -1;
    }

private:
    int width_;
    std::uint16_t stamp_ = 0;
    std::vector<std::uint16_t> state_;
    std::vector<std::uint16_t> queue_;
};

class BucketSearch {
public:
    BucketSearch(const GridShape& shape, const std::vector<std::uint16_t>& mask)
        : width_(shape.width),
          state_(mask.size(), kOpenState),
          coord_(mask.size(), 0),
          entries_(4 * mask.size()),
          prefix_stride_(static_cast<std::size_t>(shape.width) + 1),
          blocked_prefix_((static_cast<std::size_t>(shape.rows) + 3) * prefix_stride_, 0) {
        const int padded_rows = shape.rows + 2;
        for (int row = 0; row < padded_rows; ++row) {
            for (int col = 0; col < shape.width; ++col) {
                const std::size_t index = shape.index(row, col);
                coord_[index] = GridShape::pack(row, col);
                const bool blocked = mask[index] == kBlocked;
                state_[index] = blocked ? kBlockedState : kOpenState;
                const std::size_t position = (static_cast<std::size_t>(row + 1) * prefix_stride_) + static_cast<std::size_t>(col + 1);
                blocked_prefix_[position] = static_cast<std::uint16_t>(
                    static_cast<std::uint16_t>(blocked ? 1U : 0U) +
                    blocked_prefix_[position - prefix_stride_] + blocked_prefix_[position - 1] -
                    blocked_prefix_[position - prefix_stride_ - 1]);
            }
        }
    }

    [[nodiscard]] auto query(const SearchEndpoints& endpoints) -> int {
        const int start_index = endpoints.start;
        const int goal_index = endpoints.goal;
        const std::uint16_t start_packed = coord_[static_cast<std::size_t>(start_index)];
        const std::uint16_t goal_packed = coord_[static_cast<std::size_t>(goal_index)];
        const int start_row = packed_row(start_packed);
        const int start_col = packed_col(start_packed);
        const int goal_row = packed_row(goal_packed);
        const int goal_col = packed_col(goal_packed);
        const int start_h = std::abs(start_row - goal_row) + std::abs(start_col - goal_col);
        const int top = std::min(start_row, goal_row);
        const int bottom = std::max(start_row, goal_row);
        const int left = std::min(start_col, goal_col);
        const int right = std::max(start_col, goal_col);
        // An obstacle-free bounding rectangle always admits a monotone path, so Manhattan is exact.
        const auto blocked_in_rectangle = static_cast<std::uint16_t>(
            blocked_prefix_[(static_cast<std::size_t>(bottom + 1) * prefix_stride_) + static_cast<std::size_t>(right + 1)] -
            blocked_prefix_[(static_cast<std::size_t>(top) * prefix_stride_) + static_cast<std::size_t>(right + 1)] -
            blocked_prefix_[(static_cast<std::size_t>(bottom + 1) * prefix_stride_) + static_cast<std::size_t>(left)] +
            blocked_prefix_[(static_cast<std::size_t>(top) * prefix_stride_) + static_cast<std::size_t>(left)]);
        if (blocked_in_rectangle == 0) {
            return start_h;
        }

        ++generation_;
        const std::uint32_t epoch_high = static_cast<std::uint32_t>(kEpochTop - generation_) << kEpochShift;
        std::uint32_t* state = state_.data();
        const std::uint16_t* coord = coord_.data();
        Entry* entries = entries_.data();
        const int width = width_;
        const bool start_blocked = state[start_index] == kBlockedState;

        // Each move changes the Manhattan heuristic by exactly one at unit cost, so node scores
        // f = g + h only land on f or f + 2; two LIFO stacks cover the live frontier.
        std::uint16_t current_stack = 0;
        std::uint16_t ahead_stack = kNone;
        entries[0] = Entry{.node = static_cast<std::uint16_t>(start_index), .next = kNone};
        state[start_index] = epoch_high + 1;
        int entry_count = 1;

        int result = -1;
        while (true) {
            if (current_stack == kNone) {
                if (ahead_stack == kNone) {
                    break;
                }
                current_stack = ahead_stack;
                ahead_stack = kNone;
            }

            const int node = entries[current_stack].node;
            current_stack = entries[current_stack].next;
            const std::uint32_t value = state[node];
            if (value == epoch_high) {
                continue;
            }
            state[node] = epoch_high;
            const std::uint32_t stored_g = value & 0xFFFFU;
            if (node == goal_index) {
                result = static_cast<int>(stored_g) - 1;
                break;
            }

            const std::uint16_t packed = coord[node];
            const int node_row = packed_row(packed);
            const int node_col = packed_col(packed);
            const std::uint32_t limit = epoch_high + stored_g + 1;
            struct Move {
                int offset;
                bool same_level;
            };
            const std::array<Move, 4> moves{
                Move{.offset = -width, .same_level = node_row > goal_row},
                Move{.offset = width, .same_level = node_row < goal_row},
                Move{.offset = -1, .same_level = node_col > goal_col},
                Move{.offset = 1, .same_level = node_col < goal_col},
            };
            for (const Move& move : moves) {
                const int next = node + move.offset;
                if (state[next] <= limit) {
                    continue;
                }
                state[next] = limit;
                std::uint16_t& target_stack = move.same_level ? current_stack : ahead_stack;
                entries[entry_count] = Entry{.node = static_cast<std::uint16_t>(next), .next = target_stack};
                target_stack = static_cast<std::uint16_t>(entry_count);
                ++entry_count;
            }
        }

        if (start_blocked) {
            state[start_index] = kBlockedState;
        }
        return result;
    }

private:
    struct Entry {
        std::uint16_t node;
        std::uint16_t next;
    };

    // 32-bit search state: high half is an inverted generation tag (blocked stays 0x0000, which
    // never matches a live tag and always loses the "<= limit" test), low half is g + 1 with 0
    // marking a closed cell.
    static constexpr std::uint32_t kOpenState = 0xFFFFFFFFU;
    static constexpr std::uint32_t kBlockedState = 0U;
    static constexpr std::uint32_t kEpochTop = 0xFFFFU;

    int width_;
    std::uint16_t generation_ = 0;
    std::vector<std::uint32_t> state_;
    std::vector<std::uint16_t> coord_;
    std::vector<Entry> entries_;
    std::size_t prefix_stride_;
    std::vector<std::uint16_t> blocked_prefix_;
};

using PathStrategy = std::variant<TreeDistanceIndex, BucketSearch, LevelBfs>;

auto build_strategy(const std::vector<std::vector<int>>& forest, const GridShape& shape) -> PathStrategy {
    std::vector<std::uint16_t> mask(shape.padded_size(), kBlocked);
    for (int row = 0; row < shape.rows; ++row) {
        const std::vector<int>& source_row = forest[static_cast<std::size_t>(row)];
        const int cols = static_cast<int>(source_row.size());
        for (int col = 0; col < cols; ++col) {
            if (source_row[static_cast<std::size_t>(col)] != 0) {
                mask[shape.index(row + 1, col + 1)] = 0;
            }
        }
    }

    const GridProfile profile = analyze_grid(mask, shape);
    if (profile.is_forest) {
        return TreeDistanceIndex(shape, mask);
    }
    // Corridor-heavy grids make the Manhattan heuristic weak, so breadth-first search is safer.
    if (profile.low_degree_count * 4 > profile.open_count) {
        return LevelBfs(shape, std::move(mask));
    }
    return BucketSearch(shape, mask);
}

void sort_tree_keys(std::vector<std::uint64_t>& keys, const int max_height) {
    const std::size_t count = keys.size();
    if (count < 2) {
        return;
    }

    constexpr unsigned kRadixBits = 10;
    constexpr std::uint64_t kRadixMask = (static_cast<std::uint64_t>(1) << kRadixBits) - 1U;
    constexpr std::size_t kBucketCount = static_cast<std::size_t>(1) << kRadixBits;

    std::uint64_t* source = keys.data();
    std::vector<std::uint64_t> buffer(count);
    std::uint64_t* target = buffer.data();
    std::array<std::uint16_t, kBucketCount> offsets{};
    std::uint16_t* counts = offsets.data();

    for (unsigned pass = 0; (static_cast<std::uint64_t>(max_height) >> (pass * kRadixBits)) != 0; ++pass) {
        const unsigned shift = kKeyLowBits + (pass * kRadixBits);
        offsets.fill(0);
        for (std::size_t index = 0; index < count; ++index) {
            ++counts[(source[index] >> shift) & kRadixMask];
        }

        std::uint16_t running = 0;
        for (std::uint16_t& offset : offsets) {
            const std::uint16_t bucket_count = offset;
            offset = running;
            running = static_cast<std::uint16_t>(running + bucket_count);
        }

        for (std::size_t index = 0; index < count; ++index) {
            const std::uint64_t key = source[index];
            target[counts[(key >> shift) & kRadixMask]++] = key;
        }
        std::swap(source, target);
    }

    if (source != keys.data()) {
        keys.swap(buffer);
    }
}

class PathFinder {
public:
    PathFinder(const std::vector<std::vector<int>>& forest, const GridShape& shape)
        : strategy_(build_strategy(forest, shape)) {}

    [[nodiscard]] auto shortest_distance(const SearchEndpoints endpoints) -> int {
        if (endpoints.start == endpoints.goal) {
            return 0;
        }
        return std::visit([&endpoints](auto& strategy) -> int {
            return strategy.query(endpoints);
        }, strategy_);
    }

private:
    PathStrategy strategy_;
};

}  // namespace

class Solution {
public:
    auto cutOffTree(std::vector<std::vector<int>>& forest) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const int rows = static_cast<int>(forest.size());
        const int cols = static_cast<int>(forest.front().size());
        const GridShape shape{.rows = rows, .width = cols + 2};
        std::vector<std::uint64_t> keys;
        keys.reserve(static_cast<std::size_t>(rows) * static_cast<std::size_t>(cols));
        int max_height = 0;
        for (int row = 0; row < rows; ++row) {
            const std::vector<int>& source = forest[static_cast<std::size_t>(row)];
            for (int col = 0; col < cols; ++col) {
                const int height = source[static_cast<std::size_t>(col)];
                if (height > 1) {
                    keys.push_back((static_cast<std::uint64_t>(height) << kKeyLowBits) |
                                   static_cast<std::uint64_t>(GridShape::pack(row + 1, col + 1)));
                    max_height = std::max(max_height, height);
                }
            }
        }
        sort_tree_keys(keys, max_height);

        PathFinder finder(forest, shape);
        int current_index = static_cast<int>(shape.index(1, 1));
        int total_steps = 0;
        for (const std::uint64_t key : keys) {
            const auto coord = static_cast<std::uint16_t>(key & kKeyCoordMask);
            const int goal_index = static_cast<int>(shape.index(packed_row(coord), packed_col(coord)));
            const int steps = finder.shortest_distance(SearchEndpoints{.start = current_index, .goal = goal_index});
            if (steps < 0) {
                return -1;
            }

            total_steps += steps;
            current_index = goal_index;
        }

        return total_steps;
    }
};

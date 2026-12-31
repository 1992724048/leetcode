#include <atomic>
#include <cstddef>
#include <cstdint>
#include <random>
#include <utility>
#include <vector>

namespace {

constexpr std::uint32_t invalid_index = 0xFFFFFFFFU;
constexpr std::size_t initial_capacity = 16;
constexpr std::size_t load_factor_numerator = 7;
constexpr std::size_t load_factor_denominator = 10;

constexpr std::uint64_t splitmix_gamma = 0x9E3779B97F4A7C15ULL;
constexpr std::uint64_t splitmix_mul_a = 0xBF58476D1CE4E5B9ULL;
constexpr std::uint64_t splitmix_mul_b = 0x94D049BB133111EBULL;
constexpr std::uint32_t splitmix_shift_a = 30;
constexpr std::uint32_t splitmix_shift_b = 27;
constexpr std::uint32_t splitmix_shift_c = 31;

constexpr std::uint32_t hash_mul_a = 0x7FEB352DU;
constexpr std::uint32_t hash_mul_b = 0x846CA68BU;
constexpr std::uint32_t hash_shift = 16;

constexpr std::uint32_t upper_word_shift = 32;
constexpr std::uint32_t range_shift = 32;

auto mix64(std::uint64_t value) -> std::uint64_t {
    value ^= value >> splitmix_shift_a;
    value *= splitmix_mul_a;
    value ^= value >> splitmix_shift_b;
    value *= splitmix_mul_b;
    value ^= value >> splitmix_shift_c;
    return value;
}

auto initial_seed() -> std::uint64_t {
    std::random_device device;
    return (static_cast<std::uint64_t>(device()) << upper_word_shift) ^ static_cast<std::uint64_t>(device());
}

auto make_seed() -> std::uint64_t {
    static const std::uint64_t base_seed = initial_seed();
    static std::atomic<std::uint64_t> instance_counter{0};
    const std::uint64_t instance_index = instance_counter.fetch_add(1, std::memory_order_relaxed);
    return mix64(base_seed + (instance_index * splitmix_gamma));
}

auto hash_value(const int value) -> std::size_t {
    auto mixed = static_cast<std::uint32_t>(value);
    mixed ^= mixed >> hash_shift;
    mixed *= hash_mul_a;
    mixed ^= mixed >> hash_shift;
    mixed *= hash_mul_b;
    mixed ^= mixed >> hash_shift;
    return static_cast<std::size_t>(mixed);
}

} // namespace

class RandomizedCollection {
public:
    RandomizedCollection() : rng_state_(make_seed()) {}

    auto insert(int val) -> bool {
        if (buckets_.empty()) {
            buckets_.assign(initial_capacity, Bucket{.key = 0, .head = invalid_index});
        }

        std::size_t bucket_index = find_bucket(val);
        if (buckets_[bucket_index].head != invalid_index) {
            const auto node_index = static_cast<std::uint32_t>(nodes_.size());
            const std::uint32_t old_head = buckets_[bucket_index].head;
            nodes_.push_back(Node{.value = val, .prev = invalid_index, .next = old_head});
            nodes_[old_head].prev = node_index;
            buckets_[bucket_index].head = node_index;
            return false;
        }

        if (((size_ + 1) * load_factor_denominator) > (buckets_.size() * load_factor_numerator)) {
            grow_buckets();
            bucket_index = find_bucket(val);
        }

        const auto node_index = static_cast<std::uint32_t>(nodes_.size());
        nodes_.push_back(Node{.value = val, .prev = invalid_index, .next = invalid_index});
        buckets_[bucket_index] = Bucket{.key = val, .head = node_index};
        ++size_;
        return true;
    }

    auto remove(int val) -> bool {
        if (buckets_.empty()) {
            return false;
        }

        const std::size_t bucket_index = find_bucket(val);
        const std::uint32_t head = buckets_[bucket_index].head;
        if (head == invalid_index) {
            return false;
        }

        const std::uint32_t next = nodes_[head].next;
        if (next != invalid_index) {
            nodes_[next].prev = invalid_index;
            buckets_[bucket_index].head = next;
        } else {
            erase_bucket(bucket_index);
        }

        const auto last = static_cast<std::uint32_t>(nodes_.size() - 1);
        if (head != last) {
            nodes_[head] = nodes_[last];
            const std::uint32_t prev = nodes_[head].prev;
            const std::uint32_t moved_next = nodes_[head].next;
            if (prev != invalid_index) {
                nodes_[prev].next = head;
            } else {
                const std::size_t moved_bucket = find_bucket(nodes_[head].value);
                buckets_[moved_bucket].head = head;
            }
            if (moved_next != invalid_index) {
                nodes_[moved_next].prev = head;
            }
        }

        nodes_.pop_back();
        return true;
    }

    auto getRandom() -> int {
        rng_state_ += splitmix_gamma;
        const std::uint64_t random_bits = mix64(rng_state_);
        const auto uniform = static_cast<std::uint32_t>(random_bits >> range_shift);
        const auto index = static_cast<std::size_t>((static_cast<std::uint64_t>(uniform) * nodes_.size()) >> range_shift);
        return nodes_[index].value;
    }

private:
    struct Node {
        int value;
        std::uint32_t prev;
        std::uint32_t next;
    };

    struct Bucket {
        int key;
        std::uint32_t head;
    };

    [[nodiscard]] auto find_bucket(const int value) const -> std::size_t {
        const std::size_t mask = buckets_.size() - 1;
        std::size_t index = hash_value(value) & mask;
        while (true) {
            const Bucket& bucket = buckets_[index];
            if (bucket.head == invalid_index || bucket.key == value) {
                return index;
            }
            index = (index + 1) & mask;
        }
    }

    void grow_buckets() {
        std::vector<Bucket> old_buckets = std::move(buckets_);
        buckets_.assign(old_buckets.size() * 2, Bucket{.key = 0, .head = invalid_index});
        const std::size_t mask = buckets_.size() - 1;
        for (const Bucket& bucket : old_buckets) {
            if (bucket.head == invalid_index) {
                continue;
            }
            std::size_t index = hash_value(bucket.key) & mask;
            while (buckets_[index].head != invalid_index) {
                index = (index + 1) & mask;
            }
            buckets_[index] = bucket;
        }
    }

    void erase_bucket(const std::size_t start) {
        const std::size_t mask = buckets_.size() - 1;
        std::size_t hole = start;
        std::size_t cursor = (hole + 1) & mask;
        while (buckets_[cursor].head != invalid_index) {
            const std::size_t home = hash_value(buckets_[cursor].key) & mask;
            if (((hole - home) & mask) < ((cursor - home) & mask)) {
                buckets_[hole] = buckets_[cursor];
                hole = cursor;
            }
            cursor = (cursor + 1) & mask;
        }
        buckets_[hole] = Bucket{.key = 0, .head = invalid_index};
        --size_;
    }

    std::vector<Node> nodes_;
    std::vector<Bucket> buckets_;
    std::size_t size_ = 0;
    std::uint64_t rng_state_ = 0;
};

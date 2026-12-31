#include <cstddef>
#include <vector>

class LFUCache {
private:
    static constexpr int kMaxKey = 100000;
    static constexpr int kNull = -1;

    struct Node {
        int key;
        int value;
        int bucket;
        int prev;
        int next;
    };

    struct Bucket {
        int frequency;
        int head;
        int tail;
        int prev;
        int next;
    };

public:
    explicit LFUCache(int capacity)
        : capacity_(capacity),
          key_to_node_(to_size(kMaxKey) + 1, kNull) {
        if (capacity_ > 0) {
            nodes_.reserve(to_size(capacity_));
            buckets_.reserve(to_size(capacity_));
        }
    }

    auto get(int key) -> int {
        if (key < 0 || key > kMaxKey) {
            return kNull;
        }

        const int node_index = key_to_node_[to_size(key)];
        if (node_index == kNull) {
            return kNull;
        }

        touch(node_index);
        return nodes_[to_size(node_index)].value;
    }

    auto put(int key, int value) -> void {  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the (key, value) parameter order
        if (capacity_ <= 0 || key < 0 || key > kMaxKey) {
            return;
        }

        const std::size_t key_slot = to_size(key);
        const int existing = key_to_node_[key_slot];
        if (existing != kNull) {
            nodes_[to_size(existing)].value = value;
            touch(existing);
            return;
        }

        if (size_ == capacity_) {
            evict_one();
        }

        const int node_index = allocate_node();
        Node& node = nodes_[to_size(node_index)];
        node.key = key;
        node.value = value;
        node.bucket = kNull;
        node.prev = kNull;
        node.next = kNull;

        int target = first_bucket_;
        if (target == kNull || buckets_[to_size(target)].frequency != 1) {
            target = insert_new_bucket(kNull, 1);
        }

        attach_front(target, node_index);
        node.bucket = target;
        key_to_node_[key_slot] = node_index;
        ++size_;
    }

private:
    static auto to_size(int value) -> std::size_t {
        return static_cast<std::size_t>(value);
    }

    auto allocate_node() -> int {
        if (free_node_ != kNull) {
            const int index = free_node_;
            free_node_ = nodes_[to_size(index)].next;
            return index;
        }

        const int index = static_cast<int>(nodes_.size());
        nodes_.push_back(Node{.key = 0, .value = 0, .bucket = kNull, .prev = kNull, .next = kNull});
        return index;
    }

    auto allocate_bucket(int frequency) -> int {
        int index = free_bucket_;
        if (index == kNull) {
            index = static_cast<int>(buckets_.size());
            buckets_.push_back(Bucket{.frequency = frequency, .head = kNull, .tail = kNull, .prev = kNull, .next = kNull});
            return index;
        }

        free_bucket_ = buckets_[to_size(index)].next;
        Bucket& bucket = buckets_[to_size(index)];
        bucket.frequency = frequency;
        bucket.head = kNull;
        bucket.tail = kNull;
        bucket.prev = kNull;
        bucket.next = kNull;
        return index;
    }

    auto release_bucket(int bucket_index) -> void {
        Bucket& bucket = buckets_[to_size(bucket_index)];
        bucket.next = free_bucket_;
        free_bucket_ = bucket_index;
    }

    auto insert_new_bucket(int prev_bucket, int frequency) -> int {  // NOLINT(bugprone-easily-swappable-parameters): bucket link slot and frequency are separate opaque handles at the single insertion point
        const int next_bucket = prev_bucket != kNull ? buckets_[to_size(prev_bucket)].next : first_bucket_;
        const int bucket_index = allocate_bucket(frequency);
        Bucket& bucket = buckets_[to_size(bucket_index)];
        bucket.prev = prev_bucket;
        bucket.next = next_bucket;

        if (prev_bucket != kNull) {
            buckets_[to_size(prev_bucket)].next = bucket_index;
        } else {
            first_bucket_ = bucket_index;
        }

        if (next_bucket != kNull) {
            buckets_[to_size(next_bucket)].prev = bucket_index;
        }

        return bucket_index;
    }

    auto detach_bucket(int bucket_index) -> void {
        const int prev_bucket = buckets_[to_size(bucket_index)].prev;
        const int next_bucket = buckets_[to_size(bucket_index)].next;

        if (prev_bucket != kNull) {
            buckets_[to_size(prev_bucket)].next = next_bucket;
        } else {
            first_bucket_ = next_bucket;
        }

        if (next_bucket != kNull) {
            buckets_[to_size(next_bucket)].prev = prev_bucket;
        }
    }

    auto attach_front(int bucket_index, int node_index) -> void {
        Bucket& bucket = buckets_[to_size(bucket_index)];
        Node& node = nodes_[to_size(node_index)];
        node.prev = kNull;
        node.next = bucket.head;

        if (bucket.head != kNull) {
            nodes_[to_size(bucket.head)].prev = node_index;
        } else {
            bucket.tail = node_index;
        }

        bucket.head = node_index;
    }

    auto detach_node(int node_index) -> void {
        Node& node = nodes_[to_size(node_index)];
        Bucket& bucket = buckets_[to_size(node.bucket)];

        if (node.prev != kNull) {
            nodes_[to_size(node.prev)].next = node.next;
        } else {
            bucket.head = node.next;
        }

        if (node.next != kNull) {
            nodes_[to_size(node.next)].prev = node.prev;
        } else {
            bucket.tail = node.prev;
        }

        node.prev = kNull;
        node.next = kNull;
    }

    auto evict_one() -> void {
        const int bucket_index = first_bucket_;
        const int victim_index = buckets_[to_size(bucket_index)].tail;
        Node& victim = nodes_[to_size(victim_index)];
        key_to_node_[to_size(victim.key)] = kNull;

        detach_node(victim_index);
        if (buckets_[to_size(bucket_index)].head == kNull) {
            detach_bucket(bucket_index);
            release_bucket(bucket_index);
        }

        victim.next = free_node_;
        free_node_ = victim_index;
        --size_;
    }

    auto touch(int node_index) -> void {
        const int bucket_index = nodes_[to_size(node_index)].bucket;
        const int frequency = buckets_[to_size(bucket_index)].frequency;
        const int prev_bucket = buckets_[to_size(bucket_index)].prev;
        const int next_bucket = buckets_[to_size(bucket_index)].next;

        detach_node(node_index);
        const bool bucket_empty = buckets_[to_size(bucket_index)].head == kNull;
        if (bucket_empty) {
            detach_bucket(bucket_index);
            release_bucket(bucket_index);
        }

        int target = next_bucket;
        if (target == kNull || buckets_[to_size(target)].frequency != frequency + 1) {
            const int anchor_prev = bucket_empty ? prev_bucket : bucket_index;
            target = insert_new_bucket(anchor_prev, frequency + 1);
        }

        attach_front(target, node_index);
        nodes_[to_size(node_index)].bucket = target;
    }

    int capacity_;
    int size_ = 0;
    int first_bucket_ = kNull;
    int free_node_ = kNull;
    int free_bucket_ = kNull;
    std::vector<int> key_to_node_;
    std::vector<Node> nodes_;
    std::vector<Bucket> buckets_;
};

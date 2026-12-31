#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

class AllOne {
private:
    struct KeyNode {
        const std::string* key = nullptr;
        KeyNode* prev = nullptr;
        KeyNode* next = nullptr;
        int bucket = -1;
    };

    struct Bucket {
        KeyNode* head = nullptr;
        int count = 0;
        int prev = -1;
        int next = -1;
    };

public:
    AllOne() = default;

    auto inc(std::string key) -> void {
        const auto [entry, inserted] = keys_.try_emplace(std::move(key));
        KeyNode& node = entry->second;

        if (inserted) {
            node.key = &entry->first;
            int target = bucket_head_;
            if (target == -1 || bucket_at(target).count != 1) {
                target = acquire_bucket(1);
                link_bucket(target, -1, bucket_head_);
            }

            push_front(target, node);
            return;
        }

        const int current = node.bucket;
        const int current_count = bucket_at(current).count;
        const int next_bucket = bucket_at(current).next;
        int target = next_bucket;
        if (next_bucket == -1 || bucket_at(next_bucket).count != current_count + 1) {
            target = acquire_bucket(current_count + 1);
            link_bucket(target, current, next_bucket);
        }

        unlink_key(node);
        push_front(target, node);
        if (bucket_at(current).head == nullptr) {
            unlink_bucket(current);
            release_bucket(current);
        }
    }

    auto dec(std::string key) -> void {  // NOLINT(performance-unnecessary-value-param): LeetCode template fixes the by-value string parameter
        const auto entry = keys_.find(key);
        KeyNode& node = entry->second;
        const int current = node.bucket;
        const int current_count = bucket_at(current).count;

        if (current_count == 1) {
            unlink_key(node);
            if (bucket_at(current).head == nullptr) {
                unlink_bucket(current);
                release_bucket(current);
            }
            keys_.erase(entry);
            return;
        }

        const int prev_bucket = bucket_at(current).prev;
        int target = prev_bucket;
        if (prev_bucket == -1 || bucket_at(prev_bucket).count != current_count - 1) {
            target = acquire_bucket(current_count - 1);
            link_bucket(target, prev_bucket, current);
        }

        unlink_key(node);
        push_front(target, node);
        if (bucket_at(current).head == nullptr) {
            unlink_bucket(current);
            release_bucket(current);
        }
    }

    auto getMaxKey() -> std::string {
        if (bucket_tail_ == -1) {
            return "";
        }

        return *bucket_at(bucket_tail_).head->key;
    }

    auto getMinKey() -> std::string {
        if (bucket_head_ == -1) {
            return "";
        }

        return *bucket_at(bucket_head_).head->key;
    }

private:
    auto bucket_at(const int index) -> Bucket& {
        return buckets_[static_cast<std::size_t>(index)];
    }

    auto acquire_bucket(const int count) -> int {
        int index = -1;
        if (free_buckets_.empty()) {
            index = static_cast<int>(buckets_.size());
            buckets_.push_back(Bucket{});
        } else {
            index = free_buckets_.back();
            free_buckets_.pop_back();
        }

        Bucket& bucket = bucket_at(index);
        bucket.count = count;
        bucket.head = nullptr;
        bucket.prev = -1;
        bucket.next = -1;
        return index;
    }

    auto release_bucket(const int index) -> void {
        free_buckets_.push_back(index);
    }

    auto link_bucket(const int index, const int prev, const int next) -> void {
        Bucket& bucket = bucket_at(index);
        bucket.prev = prev;
        bucket.next = next;

        if (prev != -1) {
            bucket_at(prev).next = index;
        } else {
            bucket_head_ = index;
        }

        if (next != -1) {
            bucket_at(next).prev = index;
        } else {
            bucket_tail_ = index;
        }
    }

    auto unlink_bucket(const int index) -> void {
        const int prev = bucket_at(index).prev;
        const int next = bucket_at(index).next;

        if (prev != -1) {
            bucket_at(prev).next = next;
        } else {
            bucket_head_ = next;
        }

        if (next != -1) {
            bucket_at(next).prev = prev;
        } else {
            bucket_tail_ = prev;
        }
    }

    auto push_front(const int bucket_index, KeyNode& node) -> void {
        Bucket& bucket = bucket_at(bucket_index);
        node.prev = nullptr;
        node.next = bucket.head;
        node.bucket = bucket_index;

        if (bucket.head != nullptr) {
            bucket.head->prev = &node;
        }
        bucket.head = &node;
    }

    auto unlink_key(KeyNode& node) -> void {
        Bucket& bucket = bucket_at(node.bucket);
        if (node.prev != nullptr) {
            node.prev->next = node.next;
        } else {
            bucket.head = node.next;
        }

        if (node.next != nullptr) {
            node.next->prev = node.prev;
        }
        node.prev = nullptr;
        node.next = nullptr;
    }

    std::unordered_map<std::string, KeyNode> keys_;
    std::vector<Bucket> buckets_;
    std::vector<int> free_buckets_;
    int bucket_head_ = -1;
    int bucket_tail_ = -1;
};

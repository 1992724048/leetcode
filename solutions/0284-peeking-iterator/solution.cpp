#include <vector>

class PeekingIterator : public Iterator {
public:
    PeekingIterator(const std::vector<int>& nums) : Iterator(nums) {}

    auto peek() -> int {
        if (!has_peeked_) {
            peeked_value_ = Iterator::next();
            has_peeked_ = true;
        }

        return peeked_value_;
    }

    auto next() -> int {  // NOLINT(bugprone-derived-method-shadowing-base-method): LeetCode template requires overriding the Iterator interface methods
        if (has_peeked_) {
            has_peeked_ = false;
            return peeked_value_;
        }

        return Iterator::next();
    }

    [[nodiscard]] auto hasNext() const -> bool {  // NOLINT(bugprone-derived-method-shadowing-base-method): LeetCode template requires overriding the Iterator interface methods
        return has_peeked_ || Iterator::hasNext();
    }

private:
    bool has_peeked_ = false;
    int peeked_value_ = 0;
};

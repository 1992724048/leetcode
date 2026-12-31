#include <cstddef>
#include <vector>

class NestedIterator {
public:
    explicit NestedIterator(std::vector<NestedInteger>& nested_list) {
        collect(nested_list);
    }

    auto next() -> int {
        const int value = values_[position_];
        ++position_;
        return value;
    }

    [[nodiscard]] auto hasNext() const -> bool {
        return position_ < values_.size();
    }

private:
    void collect(const std::vector<NestedInteger>& nested_list) {
        for (const NestedInteger& item : nested_list) {
            if (item.isInteger()) {
                values_.push_back(item.getInteger());
            } else {
                collect(item.getList());
            }
        }
    }

    std::vector<int> values_;
    std::size_t position_ = 0;
};

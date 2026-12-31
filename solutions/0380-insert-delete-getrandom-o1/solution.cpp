#include <cstddef>
#include <random>
#include <unordered_map>
#include <vector>

class RandomizedSet {
public:
    RandomizedSet() = default;

    auto insert(int val) -> bool {
        if (index_of_.contains(val)) {
            return false;
        }

        index_of_.emplace(val, values_.size());
        values_.push_back(val);
        return true;
    }

    auto remove(int val) -> bool {
        const auto found = index_of_.find(val);
        if (found == index_of_.end()) {
            return false;
        }

        const std::size_t removed_index = found->second;
        const int last_value = values_.back();
        values_[removed_index] = last_value;
        index_of_[last_value] = removed_index;

        values_.pop_back();
        index_of_.erase(found);
        return true;
    }

    auto getRandom() -> int {
        std::uniform_int_distribution<std::size_t> distribution(0, values_.size() - 1);
        return values_[distribution(generator_)];
    }

private:
    std::vector<int> values_;
    std::unordered_map<int, std::size_t> index_of_;
    std::mt19937 generator_{std::random_device{}()};
};

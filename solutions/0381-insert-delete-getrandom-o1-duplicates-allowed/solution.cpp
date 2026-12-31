#include <cstddef>
#include <random>
#include <unordered_map>
#include <unordered_set>
#include <vector>

class RandomizedCollection {
public:
    RandomizedCollection() = default;

    auto insert(int val) -> bool {
        const bool is_new_value = !index_of_.contains(val);
        index_of_[val].insert(values_.size());
        values_.push_back(val);
        return is_new_value;
    }

    auto remove(int val) -> bool {
        const auto found = index_of_.find(val);
        if (found == index_of_.end()) {
            return false;
        }

        auto& value_indices = found->second;
        const std::size_t removed_index = *value_indices.begin();
        const std::size_t last_index = values_.size() - 1;
        const int last_value = values_.back();

        value_indices.erase(removed_index);
        if (value_indices.empty()) {
            index_of_.erase(found);
        }

        if (removed_index != last_index) {
            values_[removed_index] = last_value;
            auto& last_value_indices = index_of_[last_value];
            last_value_indices.erase(last_index);
            last_value_indices.insert(removed_index);
        }

        values_.pop_back();
        return true;
    }

    auto getRandom() -> int {
        std::uniform_int_distribution<std::size_t> distribution(0, values_.size() - 1);
        return values_[distribution(generator_)];
    }

private:
    std::vector<int> values_;
    std::unordered_map<int, std::unordered_set<std::size_t>> index_of_;
    std::mt19937 generator_{std::random_device{}()};
};

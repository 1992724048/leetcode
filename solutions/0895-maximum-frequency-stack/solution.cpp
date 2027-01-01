#include <algorithm>
#include <unordered_map>
#include <vector>

class FreqStack {
public:
    FreqStack() = default;

    auto push(int val) -> void {
        const int frequency = ++frequency_of_[val];
        stacks_by_frequency_[frequency].push_back(val);
        max_frequency_ = std::max(max_frequency_, frequency);
    }

    auto pop() -> int {
        const int val = stacks_by_frequency_[max_frequency_].back();
        stacks_by_frequency_[max_frequency_].pop_back();
        --frequency_of_[val];
        if (stacks_by_frequency_[max_frequency_].empty()) {
            --max_frequency_;
        }
        return val;
    }

private:
    std::unordered_map<int, int> frequency_of_;
    std::unordered_map<int, std::vector<int>> stacks_by_frequency_;
    int max_frequency_ = 0;
};

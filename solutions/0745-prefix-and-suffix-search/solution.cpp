#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace {

constexpr std::size_t lookup_reserve_multiplier = 16;

}  // namespace

class WordFilter {
public:
    explicit WordFilter(std::vector<std::string>& words) {
        lookup_.reserve(words.size() * lookup_reserve_multiplier);
        for (std::size_t index = 0; index < words.size(); ++index) {
            const std::string& word = words[index];
            for (std::size_t suffix_length = 1; suffix_length <= word.size(); ++suffix_length) {
                const std::string suffix = word.substr(word.size() - suffix_length);
                for (std::size_t prefix_length = 1; prefix_length <= word.size(); ++prefix_length) {
                    lookup_[suffix + '#' + word.substr(0, prefix_length)] = static_cast<int>(index);
                }
            }
        }
    }

    auto f(std::string pref, std::string suff) -> int {  // NOLINT(readability-identifier-length,performance-unnecessary-value-param,bugprone-easily-swappable-parameters): LeetCode template fixes the method name, by-value parameters and their order
        const auto found = lookup_.find(suff + '#' + pref);
        if (found == lookup_.end()) {
            return -1;
        }

        return found->second;
    }

private:
    std::unordered_map<std::string, int> lookup_;
};

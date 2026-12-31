#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class MagicDictionary {
public:
    MagicDictionary() = default;

    auto buildDict(const std::vector<std::string>& dictionary) -> void {
        for (const std::string& word : dictionary) {
            words_by_length_[word.size()].push_back(word);
        }
    }

    auto search(const std::string& searchWord) -> bool {
        const auto found = words_by_length_.find(searchWord.size());
        if (found == words_by_length_.end()) {
            return false;
        }

        return std::ranges::any_of(found->second, [&searchWord](const std::string& word) -> bool {
            return differs_by_one(word, searchWord);
        });
    }

private:
    static auto differs_by_one(const std::string& first, const std::string& second) -> bool {  // NOLINT(bugprone-easily-swappable-parameters): comparison is symmetric, arguments are the two candidate words
        std::size_t differences = 0;
        for (std::size_t index = 0; index < first.size(); ++index) {
            if (first[index] != second[index]) {
                ++differences;
                if (differences > 1) {
                    return false;
                }
            }
        }

        return differences == 1;
    }

    std::unordered_map<std::size_t, std::vector<std::string>> words_by_length_;
};

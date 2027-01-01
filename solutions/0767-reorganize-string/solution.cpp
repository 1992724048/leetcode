#include <array>
#include <cstddef>
#include <optional>
#include <queue>
#include <string>
#include <utility>

class Solution {
public:
    auto reorganizeString(std::string text) -> std::string {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with a by-value parameter
        constexpr std::size_t alphabet_size = 26;
        std::array<int, alphabet_size> counts{};
        for (const char letter : text) {
            ++counts.at(static_cast<std::size_t>(letter - 'a'));
        }

        using HeapEntry = std::pair<int, char>;
        std::priority_queue<HeapEntry> heap;
        for (std::size_t letter = 0; letter < alphabet_size; ++letter) {
            const int count = counts.at(letter);
            if (count > 0) {
                heap.emplace(count, static_cast<char>('a' + static_cast<int>(letter)));
            }
        }

        std::string result;
        result.reserve(text.size());
        std::optional<HeapEntry> pending;
        while (!heap.empty()) {
            const auto [remaining, letter] = heap.top();
            heap.pop();
            result.push_back(letter);
            if (pending.has_value()) {
                heap.push(pending.value());
            }
            if (remaining > 1) {
                pending.emplace(remaining - 1, letter);
            } else {
                pending.reset();
            }
        }

        if (result.size() != text.size()) {
            return {};
        }
        return result;
    }
};

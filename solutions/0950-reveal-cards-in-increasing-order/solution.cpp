#include <algorithm>
#include <cstddef>
#include <deque>
#include <vector>

class Solution {
public:
    auto deckRevealedIncreasing(std::vector<int>& deck) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t card_count = deck.size();
        std::ranges::sort(deck);

        std::deque<std::size_t> slot_order;
        for (std::size_t slot = 0; slot < card_count; ++slot) {
            slot_order.push_back(slot);
        }

        std::vector<int> arranged(card_count);
        for (const int card : deck) {
            arranged[slot_order.front()] = card;
            slot_order.pop_front();
            if (!slot_order.empty()) {
                slot_order.push_back(slot_order.front());
                slot_order.pop_front();
            }
        }

        return arranged;
    }
};

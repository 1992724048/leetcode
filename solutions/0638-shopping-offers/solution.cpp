#include <algorithm>
#include <array>
#include <cstddef>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {
constexpr std::size_t max_item_kinds = 6;
constexpr int state_base = 11;

using Needs = std::array<int, max_item_kinds>;

class OfferSolver {
public:
    OfferSolver(std::vector<int> price, std::vector<std::vector<int>> offers, std::size_t item_count)
        : price_(std::move(price)), offers_(std::move(offers)), item_count_(item_count) {}

    auto min_cost(const Needs& remaining) -> int {
        const int key = encode(remaining);
        if (const auto found = memo_.find(key); found != memo_.end()) {
            return found->second;
        }

        int best = 0;
        for (std::size_t i = 0; i < item_count_; ++i) {
            best += remaining.at(i) * price_.at(i);
        }

        for (const std::vector<int>& offer : offers_) {
            bool applicable = true;
            for (std::size_t i = 0; i < item_count_; ++i) {
                if (offer.at(i) > remaining.at(i)) {
                    applicable = false;
                    break;
                }
            }
            if (!applicable) {
                continue;
            }

            Needs next = remaining;
            for (std::size_t i = 0; i < item_count_; ++i) {
                next.at(i) -= offer.at(i);
            }
            best = std::min(best, offer.at(item_count_) + min_cost(next));
        }

        memo_.emplace(key, best);
        return best;
    }

private:
    [[nodiscard]] auto encode(const Needs& needs) const -> int {
        int key = 0;
        for (std::size_t i = 0; i < item_count_; ++i) {
            key = (key * state_base) + needs.at(i);
        }
        return key;
    }

    std::vector<int> price_;
    std::vector<std::vector<int>> offers_;
    std::size_t item_count_;
    std::unordered_map<int, int> memo_;
};
}  // namespace

class Solution {
public:
    auto shoppingOffers(std::vector<int>& price, std::vector<std::vector<int>>& special, std::vector<int>& needs) -> int {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        const std::size_t item_count = price.size();

        std::vector<std::vector<int>> useful_offers;
        for (const std::vector<int>& offer : special) {
            int regular_cost = 0;
            for (std::size_t i = 0; i < item_count; ++i) {
                regular_cost += offer.at(i) * price.at(i);
            }
            if (offer.at(item_count) < regular_cost) {
                useful_offers.push_back(offer);
            }
        }

        Needs initial{};
        for (std::size_t i = 0; i < item_count; ++i) {
            initial.at(i) = needs.at(i);
        }

        OfferSolver solver(price, std::move(useful_offers), item_count);
        return solver.min_cost(initial);
    }
};

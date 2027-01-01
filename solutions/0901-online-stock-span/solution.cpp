#include <vector>

class StockSpanner {
public:
    StockSpanner() = default;

    auto next(int price) -> int {
        int span = 1;
        while (!entries_.empty() && entries_.back().price <= price) {
            span += entries_.back().span;
            entries_.pop_back();
        }

        entries_.push_back(Entry{.price = price, .span = span});
        return span;
    }

private:
    struct Entry {
        int price;
        int span;
    };

    std::vector<Entry> entries_;
};

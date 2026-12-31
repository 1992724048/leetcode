#include <cstddef>
#include <string>
#include <utility>
#include <vector>

/**
 * // This is the interface that allows for creating nested lists.
 * // You should not implement it, or speculate about its implementation
 * class NestedInteger {
 *   public:
 *     // Constructor initializes an empty nested list.
 *     NestedInteger();
 *
 *     // Constructor initializes a single integer.
 *     NestedInteger(int value);
 *
 *     // Return true if this NestedInteger holds a single integer, rather than a nested list.
 *     bool isInteger() const;
 *
 *     // Return the single integer that this NestedInteger holds, if it holds a single integer
 *     // The result is undefined if this NestedInteger holds a nested list
 *     int getInteger() const;
 *
 *     // Set this NestedInteger to hold a single integer.
 *     void setInteger(int value);
 *
 *     // Set this NestedInteger to hold a nested list and adds a nested integer to it.
 *     void add(const NestedInteger &ni);
 *
 *     // Return the nested list that this NestedInteger holds, if it holds a nested list
 *     // The result is undefined if this NestedInteger holds a single integer
 *     const vector<NestedInteger> &getList() const;
 * };
 */

namespace {

constexpr int decimal_base = 10;

auto parse_integer(const std::string& text, std::size_t& position) -> int {
    const bool is_negative = text[position] == '-';
    if (is_negative) {
        ++position;
    }

    int value = 0;
    while (position < text.size() && text[position] >= '0' && text[position] <= '9') {
        value = (value * decimal_base) + (text[position] - '0');
        ++position;
    }

    return is_negative ? -value : value;
}

}  // namespace

class Solution {
public:
    auto deserialize(std::string s) -> NestedInteger {  // NOLINT(performance-unnecessary-value-param, readability-convert-member-functions-to-static, readability-identifier-length): LeetCode template fixes the by-value parameter, non-static member signature and parameter name
        std::vector<NestedInteger> open_lists;
        NestedInteger root;

        std::size_t position = 0;
        while (position < s.size()) {
            const char current = s[position];
            if (current == '[') {
                open_lists.emplace_back();
                ++position;
            } else if (current == ']') {
                NestedInteger completed = std::move(open_lists.back());
                open_lists.pop_back();
                if (open_lists.empty()) {
                    root = std::move(completed);
                } else {
                    open_lists.back().add(completed);
                }

                ++position;
            } else if (current == ',') {
                ++position;
            } else {
                NestedInteger number(parse_integer(s, position));
                if (open_lists.empty()) {
                    root = std::move(number);
                } else {
                    open_lists.back().add(number);
                }
            }
        }

        return root;
    }
};

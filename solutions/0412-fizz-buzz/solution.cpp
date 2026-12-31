#include <cstddef>
#include <string>
#include <vector>

class Solution {
public:
    auto fizzBuzz(int limit) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template fixes the non-static member signature
        std::vector<std::string> answer;
        answer.reserve(static_cast<std::size_t>(limit));

        for (int value = 1; value <= limit; ++value) {
            const bool divisible_by_three = value % 3 == 0;
            const bool divisible_by_five = value % 5 == 0;
            if (divisible_by_three && divisible_by_five) {
                answer.emplace_back("FizzBuzz");
            } else if (divisible_by_three) {
                answer.emplace_back("Fizz");
            } else if (divisible_by_five) {
                answer.emplace_back("Buzz");
            } else {
                answer.emplace_back(std::to_string(value));
            }
        }

        return answer;
    }
};

namespace {

constexpr long long subtract_threshold = 3;
constexpr long long decrement_modulus = 4;

auto replacement_steps(long long number) -> int {
    int steps = 0;

    while (number > 1) {
        if (number % 2 == 0) {
            number /= 2;
        } else if (number == subtract_threshold || number % decrement_modulus == 1) {
            number -= 1;
        } else {
            number += 1;
        }
        ++steps;
    }

    return steps;
}

}  // namespace

class Solution {
public:
    auto integerReplacement(int n) -> int {  // NOLINT(readability-convert-member-functions-to-static,readability-identifier-length): LeetCode template requires a non-static member function with parameter named n
        return replacement_steps(static_cast<long long>(n));
    }
};

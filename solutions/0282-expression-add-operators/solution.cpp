#include <cstddef>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr long long decimal_base = 10;

class ExpressionBuilder {
public:
    ExpressionBuilder(std::string digits, const long long target) : digits_(std::move(digits)), target_(target) {}

    auto build() -> std::vector<std::string> {
        search(0, 0, 0, true);
        return results_;
    }

private:
    auto search(const std::size_t index, const long long total, const long long last_term, const bool is_first) -> void {  // NOLINT(bugprone-easily-swappable-parameters): total and last_term carry different semantics
        if (index == digits_.size()) {
            if (total == target_) {
                results_.push_back(path_);
            }
            return;
        }

        long long operand = 0;
        for (std::size_t end = index; end < digits_.size(); ++end) {
            if (end > index && digits_[index] == '0') {
                break;
            }

            operand = (operand * decimal_base) + (digits_[end] - '0');
            append_operand(end, total, last_term, is_first, operand);
        }
    }

    auto append_operand(const std::size_t end, const long long total, const long long last_term, const bool is_first, const long long operand) -> void {  // NOLINT(bugprone-easily-swappable-parameters): parameters carry distinct roles
        const std::size_t saved_length = path_.size();
        const std::string operand_text = std::to_string(operand);

        if (is_first) {
            path_ += operand_text;
            search(end + 1, operand, operand, false);
            path_.resize(saved_length);
            return;
        }

        path_ += '+';
        path_ += operand_text;
        search(end + 1, total + operand, operand, false);

        path_.resize(saved_length);
        path_ += '-';
        path_ += operand_text;
        search(end + 1, total - operand, -operand, false);

        path_.resize(saved_length);
        path_ += '*';
        path_ += operand_text;
        const long long extended_term = last_term * operand;
        search(end + 1, (total - last_term) + extended_term, extended_term, false);

        path_.resize(saved_length);
    }

    std::string digits_;
    long long target_;
    std::vector<std::string> results_;
    std::string path_;
};

}  // namespace

class Solution {
public:
    auto addOperators(std::string num, int target) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        return ExpressionBuilder(std::move(num), target).build();
    }
};

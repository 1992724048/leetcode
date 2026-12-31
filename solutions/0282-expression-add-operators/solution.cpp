#include <cstddef>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace {

constexpr long long decimal_base = 10;
constexpr std::size_t result_reserve_hint = 64;

class ExpressionBuilder {
public:
    ExpressionBuilder(std::string digits, const long long target)
        : digits_(std::move(digits)), target_(target), buffer_(digits_.size() * 2) {}

    auto build() -> std::vector<std::string> {
        results_.reserve(result_reserve_hint);

        const std::size_t length = digits_.size();
        const char first_digit = digits_[0];
        long long first_operand = 0;

        for (std::size_t end = 0; end < length; ++end) {
            if (end > 0 && first_digit == '0') {
                break;
            }

            first_operand = (first_operand * decimal_base) + (digits_[end] - '0');
            if (end + 1 == length) {
                if (first_operand == target_) {
                    results_.emplace_back(digits_.data(), length);
                }
                break;
            }

            std::memcpy(buffer_.data(), digits_.data(), end + 1);
            path_length_ = end + 1;
            search(end + 1, first_operand, first_operand);
        }

        return std::move(results_);
    }

private:
    auto search(const std::size_t index, const long long total, const long long last_term) -> void {  // NOLINT(bugprone-easily-swappable-parameters): total and last_term carry different semantics
        const std::size_t length = digits_.size();
        const char first_digit = digits_[index];
        const std::size_t base_length = path_length_;
        const char* const digits_data = digits_.data();
        long long operand = 0;

        for (std::size_t end = index; end < length; ++end) {
            if (end > index && first_digit == '0') {
                break;
            }

            operand = (operand * decimal_base) + (digits_[end] - '0');

            const std::size_t operand_length = end - index + 1;
            const char* const operand_data = digits_data + index;

            if (end + 1 == length) {
                const long long extended_term = last_term * operand;
                record_match(total + operand == target_, '+', operand_data, length - index);
                record_match(total - operand == target_, '-', operand_data, length - index);
                record_match((total - last_term) + extended_term == target_, '*', operand_data, length - index);
                break;
            }

            if (end + 2 == length) {
                path_length_ = base_length;
                apply_operation('+', operand_data, operand_length);
                complete_with_last_digit(total + operand, operand);

                path_length_ = base_length;
                apply_operation('-', operand_data, operand_length);
                complete_with_last_digit(total - operand, -operand);

                path_length_ = base_length;
                apply_operation('*', operand_data, operand_length);
                const long long extended_term = last_term * operand;
                complete_with_last_digit((total - last_term) + extended_term, extended_term);
                path_length_ = base_length;
                continue;
            }

            path_length_ = base_length;
            apply_operation('+', operand_data, operand_length);
            search(end + 1, total + operand, operand);

            path_length_ = base_length;
            apply_operation('-', operand_data, operand_length);
            search(end + 1, total - operand, -operand);

            path_length_ = base_length;
            apply_operation('*', operand_data, operand_length);
            const long long extended_term = last_term * operand;
            search(end + 1, (total - last_term) + extended_term, extended_term);
            path_length_ = base_length;
        }

        path_length_ = base_length;
    }

    auto complete_with_last_digit(const long long total, const long long last_term) -> void {  // NOLINT(bugprone-easily-swappable-parameters): total and last_term carry different semantics
        const char digit_char = digits_.back();
        const long long digit = digit_char - '0';
        const char* const operand = &digit_char;
        const long long extended_term = last_term * digit;

        record_match(total + digit == target_, '+', operand, 1);
        record_match(total - digit == target_, '-', operand, 1);
        record_match((total - last_term) + extended_term == target_, '*', operand, 1);
    }

    auto apply_operation(const char op_char, const char* const operand, const std::size_t operand_length) -> void {
        char* const target = buffer_.data() + path_length_;
        target[0] = op_char;
        if (operand_length == 1) {
            target[1] = operand[0];
        } else {
            std::memcpy(target + 1, operand, operand_length);
        }
        path_length_ += operand_length + 1;
    }

    auto record_match(const bool matched, const char op_char, const char* const operand, const std::size_t operand_length) -> void {
        if (!matched) {
            return;
        }

        buffer_[path_length_] = op_char;
        std::memcpy(buffer_.data() + path_length_ + 1, operand, operand_length);
        results_.emplace_back(buffer_.data(), path_length_ + operand_length + 1);
    }

    std::string digits_;
    long long target_;
    std::vector<std::string> results_;
    std::vector<char> buffer_;
    std::size_t path_length_ = 0;
};

}  // namespace

class Solution {
public:
    auto addOperators(std::string num, int target) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static,performance-unnecessary-value-param): LeetCode template requires a non-static member function with by-value parameters
        return ExpressionBuilder(std::move(num), target).build();
    }
};

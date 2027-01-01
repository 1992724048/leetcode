#include <array>
#include <cstddef>
#include <cstdlib>
#include <string>
#include <vector>

namespace {

constexpr int max_valid_amount = 1000;
constexpr int max_minutes_apart = 60;
constexpr std::size_t field_count = 4;

struct Transaction {
    std::string name;
    int time;
    int amount;
    std::string city;
};

auto split_fields(const std::string& raw) -> std::array<std::string, field_count> {
    std::array<std::string, field_count> fields;
    std::size_t begin = 0;
    for (std::size_t index = 0; index < field_count; ++index) {
        if (index + 1 == field_count) {
            fields.at(index) = raw.substr(begin);
        } else {
            const std::size_t comma = raw.find(',', begin);
            fields.at(index) = raw.substr(begin, comma - begin);
            begin = comma + 1;
        }
    }
    return fields;
}

auto is_conflicting(const Transaction& first, const Transaction& second) -> bool {
    return first.name == second.name && first.city != second.city
        && std::abs(first.time - second.time) <= max_minutes_apart;
}

}  // namespace

class Solution {
public:
    auto invalidTransactions(std::vector<std::string>& transactions) -> std::vector<std::string> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<Transaction> parsed;
        parsed.reserve(transactions.size());
        for (const std::string& raw : transactions) {
            const auto fields = split_fields(raw);
            parsed.push_back(Transaction{
                .name = fields.at(0),
                .time = std::stoi(fields.at(1)),
                .amount = std::stoi(fields.at(2)),
                .city = fields.at(3),
            });
        }

        std::vector<std::string> invalid_records;
        for (std::size_t index = 0; index < parsed.size(); ++index) {
            const Transaction& current = parsed[index];
            bool invalid = current.amount > max_valid_amount;
            for (std::size_t other_index = 0; other_index < parsed.size() && !invalid; ++other_index) {
                if (index != other_index && is_conflicting(current, parsed[other_index])) {
                    invalid = true;
                }
            }
            if (invalid) {
                invalid_records.push_back(transactions[index]);
            }
        }

        return invalid_records;
    }
};

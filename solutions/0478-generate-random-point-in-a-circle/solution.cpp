#include <cmath>
#include <numbers>
#include <random>
#include <vector>

class Solution {
public:
    Solution(double radius, double x_center, double y_center)  // NOLINT(bugprone-easily-swappable-parameters): LeetCode template fixes the parameter order
        : radius_(radius), x_center_(x_center), y_center_(y_center), rng_(std::random_device{}()) {}

    auto randPoint() -> std::vector<double> {
        constexpr double full_turn = 2.0 * std::numbers::pi;
        std::uniform_real_distribution<double> unit(0.0, 1.0);
        std::uniform_real_distribution<double> turn(0.0, full_turn);
        const double distance = radius_ * std::sqrt(unit(rng_));
        const double angle = turn(rng_);

        return {x_center_ + (distance * std::cos(angle)), y_center_ + (distance * std::sin(angle))};
    }

private:
    double radius_;
    double x_center_;
    double y_center_;
    std::mt19937 rng_;
};

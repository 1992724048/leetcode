#include <cstddef>
#include <vector>

class Solution {
public:
    auto asteroidCollision(std::vector<int>& asteroids) -> std::vector<int> {  // NOLINT(readability-convert-member-functions-to-static): LeetCode template requires a non-static member function
        std::vector<int> survivors;
        survivors.reserve(asteroids.size());

        for (const int asteroid : asteroids) {
            bool alive = true;
            while (alive && asteroid < 0 && !survivors.empty() && survivors.back() > 0) {
                const int right_moving = survivors.back();
                if (right_moving < -asteroid) {
                    survivors.pop_back();
                } else if (right_moving == -asteroid) {
                    survivors.pop_back();
                    alive = false;
                } else {
                    alive = false;
                }
            }

            if (alive) {
                survivors.push_back(asteroid);
            }
        }

        return survivors;
    }
};

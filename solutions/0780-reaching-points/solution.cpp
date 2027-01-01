class Solution {
public:
    auto reachingPoints(int sx, int sy, int tx, int ty) -> bool {  // NOLINT(readability-convert-member-functions-to-static,bugprone-easily-swappable-parameters,readability-identifier-length): LeetCode template fixes the non-static member signature, parameter order and short parameter names
        while (tx >= sx && ty >= sy) {
            if (tx == sx && ty == sy) {
                return true;
            }
            if (tx == sx) {
                return (ty - sy) % sx == 0;
            }
            if (ty == sy) {
                return (tx - sx) % sy == 0;
            }

            if (tx > ty) {
                tx %= ty;
            } else {
                ty %= tx;
            }
        }

        return false;
    }
};

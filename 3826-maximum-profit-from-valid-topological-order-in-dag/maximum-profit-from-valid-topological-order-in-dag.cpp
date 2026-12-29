#include <vector>
#include <algorithm>
#include <bit>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& e : edges) {
            int u = e[0], v = e[1];
            prereq[v] |= (1 << u);
        }

        int full_mask = 1 << n;
        vector<int> dp(full_mask, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full_mask; ++mask) {
            if (dp[mask] == -1) continue;
            int pos = popcount(static_cast<unsigned int>(mask)) + 1;

            for (int i = 0; i < n; ++i) {
                if ((mask >> i) & 1) continue;
                if ((mask & prereq[i]) == prereq[i]) {
                    int next_mask = mask | (1 << i);
                    dp[next_mask] = max(dp[next_mask], dp[mask] + score[i] * pos);
                }
            }
        }

        return dp[full_mask - 1];
    }
};

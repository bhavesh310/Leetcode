
class Solution {
public:
    int m, n;

    void dfs(vector<vector<int>>& land, int r, int c,
             int& maxR, int& maxC) {

        if (r < 0 || c < 0 || r >= m || c >= n ||
            land[r][c] == 0) {
            return;
        }

        land[r][c] = 0; // Mark visited

        maxR = max(maxR, r);
        maxC = max(maxC, c);

        dfs(land, r + 1, c, maxR, maxC);
        dfs(land, r - 1, c, maxR, maxC);
        dfs(land, r, c + 1, maxR, maxC);
        dfs(land, r, c - 1, maxR, maxC);
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        m = land.size();
        n = land[0].size();

        vector<vector<int>> ans;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (land[i][j] == 1) {

                    int maxR = i;
                    int maxC = j;

                    dfs(land, i, j, maxR, maxC);

                    ans.push_back({i, j, maxR, maxC});
                }
            }
        }

        return ans;
    }
};

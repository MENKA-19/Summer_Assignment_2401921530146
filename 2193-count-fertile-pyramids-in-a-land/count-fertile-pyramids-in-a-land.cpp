class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size(), ans = 0;

        for (int pass = 0; pass < 2; ++pass) {
            vector<vector<int>> dp = grid;
            for (int i = m - 2; i >= 0; --i) {
                for (int j = 1; j < n - 1; ++j) {
                    if (dp[i][j] == 1) {
                        dp[i][j] = min({dp[i + 1][j - 1], dp[i + 1][j], dp[i + 1][j + 1]}) + 1;
                        ans += dp[i][j] - 1;
                    }
                }
            }
            reverse(grid.begin(), grid.end());
        }

        return ans;
    }
};
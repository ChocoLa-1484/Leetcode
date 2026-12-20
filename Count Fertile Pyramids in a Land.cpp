class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int n = grid[0].size();
        auto count = [&](auto&& rows) {
            vector<int> dp(n + 2);
            int ans = 0;
            for (const auto& row : rows) {
                int left = 0;
                for (int c = 0; c < n; ++c) {
                    int above = min(left, min(dp[c + 1], dp[c + 2]));
                    left = exchange(dp[c + 1], row[c] * (above + 1));
                    ans += row[c] * above;
                }
            }
            return ans;
        };
        return count(grid) + count(grid | views::reverse);
    }
};
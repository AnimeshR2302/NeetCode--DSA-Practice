class Solution {
public:
    int uniquePaths(int m, int n) {
        vector<vector<int>> dp(m, vector<int>(n));
        dp[0] = vector<int>(n,1);
        for(int i=0;i<m;i++) dp[i][0] = 1;

        auto paths = [&](auto&& self, int x, int y) -> int {
            if(!dp[x][y]) dp[x][y] = self(self, x-1,y) + self(self,x,y-1);
            return dp[x][y];
        };

        return paths(paths, m-1, n-1);
    }
};
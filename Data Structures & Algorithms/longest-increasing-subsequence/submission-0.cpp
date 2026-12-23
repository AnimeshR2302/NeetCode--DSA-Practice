class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        int ans = 1;
        int n = nums.size();

        // vector<vector<int>> pos(n);
        unordered_map<int,int> dp;
        dp[0] = 1;

        auto check = [&](auto&& self, int pos) -> int {
            dp[pos] = 1;
            for(int i=0;i<pos;i++) if(nums[pos] > nums[i])
                dp[pos] = max(dp[pos], 1+dp[i]);

            return dp[pos];
        };

        for(int i=1;i<n;i++) ans = max(ans, check(check, i));

        return ans;
    }
};
class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int ans, xmax, xmin;
        ans = xmin = xmax = nums[0];

        for(int i=1;i<nums.size();i++) {
            tie(xmin,xmax) = minmax({nums[i],nums[i]*xmin,nums[i]*xmax});
            ans = max(ans,xmax);
        }

        return ans;
    }
};
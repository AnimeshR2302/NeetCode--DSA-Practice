class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int i=0;
        set<pair<int,int>,greater<pair<int,int>>> s;
        vector<int> ans;

        while(i!=k) s.insert({nums[i],i++});
        ans.emplace_back(s.begin()->first);

        while(i!=nums.size()) {
            auto itr = s.find({nums[i-k], i-k});
            if(itr!=s.end()) s.erase(itr);
            s.insert({nums[i], i++});
            ans.emplace_back(s.begin()->first);
        }

        return ans;
    }
};

class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        unordered_map<string, priority_queue<string, vector<string>, greater<string>>> mp;
        for(const auto& v: tickets) mp[v.front()].push(v.back());

        vector<string> ans;
        auto trav = [&](auto&& self, string str) -> void {
            auto& pq = mp[str];

            while (!pq.empty()) {
                string next = pq.top();
                pq.pop();

                self(self,next);
            }

            ans.push_back(str);
        };

        trav(trav, "JFK");
        reverse(ans.begin(),ans.end());
        return ans;
    }
};
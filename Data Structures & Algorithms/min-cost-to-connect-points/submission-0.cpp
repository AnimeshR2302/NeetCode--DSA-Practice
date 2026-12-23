class Solution {
public:
    int minCostConnectPoints(vector<vector<int>>& points) {
        if(points.size() == 1) return 0;

        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        pq.push({0,0});

        int ans = 0, n = points.size();
        vector<bool> vis(points.size(),false);
        
        while(!pq.empty()) {
            auto [d, idx] = pq.top(); pq.pop();
            if(vis[idx]) continue;

            vis[idx] = true;
            ans += d;

            int &x = points[idx].front(), &y = points[idx].back();
            for(int i=0;i<points.size();i++) if(i != idx && !vis[i])
                pq.push({abs(points[i].front() - x) + abs(points[i].back() - y), i});
        }

        return ans;
    }
};
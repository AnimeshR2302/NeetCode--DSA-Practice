class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int ans = 0, n = grid.size(), m=grid[0].size(), dir[4] = {-1,0,1,0};
        auto cmp = [](const tuple<int,int,int>&t1, const tuple<int,int,int>& t2) {
            auto& [l1,x1,y1] = t1;
            auto& [l2,x2,y2] = t2;

            if(l1==l2 && x1==x2) return y1<y2;
            else if(l1==l2) return x1<x2;
            return l1>l2; 
        };

        priority_queue<tuple<int,int,int>,vector<tuple<int,int,int>>,decltype(cmp)> pq(cmp);
        pq.emplace(grid[0][0],0,0);
        vector<vector<bool>> vis(n,vector<bool>(m,false));

        while(!pq.empty()) {
            auto [l,x,y] = pq.top(); pq.pop();
            if(vis[x][y]) continue;

            vis[x][y] = true;
            ans = max(ans,l);
            if(x==n-1 &&y==m-1) break;

            for(int d=0;d<4;d++) {
                int a = x+dir[d], b = y+dir[3-d];
                if(a<0 || b<0 || a>=n || b>=m || vis[a][b]) continue;
                pq.emplace(grid[a][b],a,b);
            }
        }

        return ans;
    }
};

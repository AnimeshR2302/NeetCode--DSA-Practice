class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<bool> cols(n,false), ltr(2*n-1, false), rtl(2*n-1, false);
        vector<vector<string>> ans;
        vector<int> pos;

        auto trav = [&](auto&& self, int row) {
            if(row == n) {
                ans.emplace_back(vector<string>{});
                for(int i=0;i<n;i++) {
                    ans.back().emplace_back(string(n,'.'));
                    ans.back().back()[pos[i]] = 'Q';
                }
                return;
            }

            for(int col=0;col<n;col++) {
                int d1 = row - col + n - 1;
                int d2 = row + col;

                if(cols[col] || ltr[d1] || rtl[d2]) continue;

                cols[col] = ltr[d1] = rtl[d2] = true;
                pos.push_back(col);

                self(self, row + 1);

                pos.pop_back();
                cols[col] = ltr[d1] = rtl[d2] = false;
            }
        };

        trav(trav, 0);

        return ans;
    }
};
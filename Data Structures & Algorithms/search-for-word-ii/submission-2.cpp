class Solution {
private:
    static inline constexpr array<int,4> DIR = {-1,0,1,0};

    struct Trie {
        int end = -1;
        array<Trie*, 26> vec;
    };

public:
    vector<string> findWords(vector<vector<char>>& board, vector<string>& words) {
        unordered_set<string> ans;
        Trie* root = new Trie();

        for(int i=0;i<words.size();i++) {
            Trie* cur = root;

            for(const char& c:words[i]) {
                if(!cur->vec[c-'a']) 
                    cur->vec[c-'a'] = new Trie();
                cur = cur->vec[c-'a'];
            }

            cur->end = i;
        }

        int n = board.size(), m = board[0].size();
        vector<vector<bool>> vis(n, vector<bool>(m, false));

        auto dfs = [&](auto&& self, int i, int j, Trie* cur) -> void {
            if(i<0 || i>=n|| j<0 || j>=m || vis[i][j] || !cur->vec[board[i][j] - 'a']) return;

            int cpos = board[i][j] - 'a';
            vis[i][j] = true;

            cur = cur->vec[cpos];
            if(cur->end != -1) ans.insert(words[cur->end]);

            for(int d=0;d<4;d++) self(self, i+DIR[d],j+DIR[3-d],cur);

            vis[i][j] = false;
        };

        for(int i=0;i<n;i++) for(int j=0;j<m;j++) dfs(dfs,i,j,root);

        return vector<string>(ans.begin(),ans.end());
    }
};
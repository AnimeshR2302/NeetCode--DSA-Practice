class Solution {
public:
    string foreignDictionary(vector<string>& words) {
        vector<unordered_set<int>> adj(26);
        vector<int> indegree(26, 0);
        vector<bool> present(26, false);
        int n = words.size();

        for (auto& word : words) for (char c : word) present[c - 'a'] = true;

        for (int i = 0; i < n - 1; i++) {
            string& a = words[i];
            string& b = words[i + 1];

            int len = min(a.size(), b.size());
            int j = 0;

            while (j < len && a[j] == b[j]) j++;

            if (j == len) {
                if (a.size() > b.size()) return "";
                continue;
            }

            int u = a[j] - 'a';
            int v = b[j] - 'a';

            if (adj[u].insert(v).second) indegree[v]++;
        }

        queue<int> q;
        int total = 0;

        for (int i = 0; i < 26; i++) if (present[i]) {
            total++;
            if (indegree[i] == 0) q.push(i);
        }
        

        string ans;
        while (!q.empty()) {
            int u = q.front(); q.pop();

            ans.push_back('a' + u);

            for (int v : adj[u]) {
                indegree[v]--;
                if (indegree[v] == 0) q.push(v);
            }
        }

        if (ans.size() != total) return "";
        return ans;
    }
};
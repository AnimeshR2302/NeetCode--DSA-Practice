class Solution {
private:
    struct Data {
        int start, end, len;
        Data(int s, int e, int l) : start(s), end(e), len(l) {}
    };

public:
    vector<int> minInterval(vector<vector<int>>& intervals,vector<int>& queries) {
        map<int, vector<pair<int, int>>> events;
        set<int> points;

        for (const auto& v : intervals) {
            int l = v[0], r = v[1];
            int len = r - l + 1;

            events[l].push_back({len, r});

            points.insert(l);
            points.insert(r + 1);
        }

        priority_queue<pair<int, int>,vector<pair<int, int>>,greater<pair<int, int>>> pq;
        vector<Data> nrange;
        vector<int> p(points.begin(), points.end());

        for (int i = 0; i + 1 < p.size(); i++) {
            int x = p[i];

            for (auto [len, r] : events[x]) pq.push({len, r});

            while (!pq.empty() && pq.top().second < x) pq.pop();

            if (pq.empty()) continue;

            int next = p[i + 1];

            nrange.emplace_back(x, next - 1, pq.top().first);
        }

        vector<int> ans;

        for (int q : queries) {

            int l = 0, r = nrange.size() - 1;
            int res = -1;

            while (l <= r) {
                int mid = l + (r - l) / 2;

                if (nrange[mid].start <= q) {
                    res = mid;
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            }

            if (res != -1 && nrange[res].end >= q)
                ans.push_back(nrange[res].len);
            else
                ans.push_back(-1);
        }

        return ans;
    }
};
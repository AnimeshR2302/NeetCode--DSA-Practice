class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        auto itt = find(wordList.begin(), wordList.end(), endWord);
        if(itt== wordList.end()) return 0;
        int endpos = distance(wordList.begin(), itt);
 
        int l = beginWord.length();
        int n = wordList.size();

        unordered_map<string,vector<int>> stop;
        unordered_map<int,vector<string>> ptos;

        for(int i=0;i<n;i++) {
            ptos[i] = vector<string>{};
            string str = wordList[i];

            for(int j=0;j<l;j++) {
                char temp = str[j];
                str[j] = '*';
                
                if(stop.find(str) == stop.end()) stop[str] = vector<int>{};
                stop[str].emplace_back(i);
                ptos[i].emplace_back(str);

                str[j]=temp;
            }
        }

        queue<pair<string,int>>q;
        for(int i=0;i<l;i++) {
            char temp = beginWord[i];
            beginWord[i] = '*';

            q.push({beginWord, 2});
            beginWord[i] = temp;
        }

        vector<bool> vis(n,false);
        while(!q.empty()) {
            auto [w,num] = q.front();q.pop();
            cout<<"word:"<<w<<" num:"<<num<<endl;
            auto itr = stop.find(w);

            if(itr == stop.end()) continue;

            for(const int& x: itr->second) {
                if(vis[x]) continue;
                if(x == endpos) return num;
                vis[x] = true;

                for(const string& ss: ptos[x]) q.push({ss,num+1});
            }
        }

        return 0;
    }
};
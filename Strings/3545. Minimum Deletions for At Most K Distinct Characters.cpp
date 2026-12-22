class Solution {
public:
    int minDeletion(string s, int k) {
        unordered_map <char,int> m;
        for(auto i:s){
            m[i]++;
        }
        vector<pair<char,int>> temp(m.begin(),m.end());
        sort(temp.begin(),temp.end(),[](auto &a,auto &b){
            return a.second<b.second;
        });
        if(temp.size()<=k)return 0;
        int sum=0;
        for(int i=0;i<(temp.size()-k);i++){
            sum+=temp[i].second;
        }
        return sum;
    }
};


class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> cnt(26, 0);

        for(auto& c : s) {
            cnt[c-'a']++;
        }

        sort(begin(cnt), end(cnt));
        int total = 0;

        for(int i=0; i<26; i++) {
            total += (cnt[i] > 0);
        }

        int K = k;
        int i=0;
        int ans = 0;
        while(total > K) {
            if(cnt[i] > 0) {
                total--;
                ans += cnt[i];
            }
            i++;
        }
        return ans;
    }
}; 
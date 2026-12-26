class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int n = bulbs.size();

        auto mx = *max_element(begin(bulbs), end(bulbs));

        vector<int> cnt(mx+1, 0);
        for(int& x : bulbs) {
            cnt[x]++;
        }

        vector<int> ans;
        for(int i=0; i<=mx; i++) {
            int x = cnt[i];

            if(x != 0 and (cnt[i]&1)) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};


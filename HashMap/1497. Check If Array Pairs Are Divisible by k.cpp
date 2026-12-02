
class Solution {
public:
    bool canArrange(vector<int>& arr, int k) {

        unordered_map<int, int> mp;

        if(arr.size() % 2 != 0)
            return false;

        for(int x : arr) {
            int rem = ((x % k) + k) % k;
            mp[rem]++;
        }

        while(!mp.empty()) {

            int x = mp.begin()->first;

            int complement = (k - x) % k;

            if(mp.find(complement) == mp.end())
                return false;

            if(x == complement) {

                if(mp[x] % 2 != 0)
                    return false;

                mp.erase(x);
            }
            else {

                if(mp[x] != mp[complement])
                    return false;

                mp.erase(x);
                mp.erase(complement);
            }
        }

        return true;
    }
};


//Approach-(simple remainder maths)
//T.C : O(n)
//S.C : O(k)
class Solution {
public:
    bool canArrange(vector<int>& arr, int k) {
        vector<int> mp(k, 0); //O(K)
        //mp[r] = x
        //remainder r has frequency x

        for(int &num : arr) {
            int rem = (num%k + k) % k; //handling negative remainders
            mp[rem]++;
        }

        if(mp[0] % 2 != 0) {
            return false;
        }

        for(int rem = 1; rem <= k/2; rem++) {
            int counterHalf = k - rem;
            if(mp[counterHalf] != mp[rem]) {
                return false;
            }
        }

        return true;
    }
};

/**************************************************************** C++ ****************************************************************/
//Approach (check each character contribution to number of substrings) - Key Concept Similar to : https://www.youtube.com/watch?v=2uePsQzMDnA (Sum of Subarray Ranges | Leetcode 2104)
//T.C : O(n)
//S.C : O(1)
class Solution {
public:
    typedef long long ll;

    ll appealSum(string s) {
        int n = s.length();
        vector<int> last(26, -1);
        
        ll result = 0;

        for (int i = 0; i < n; i++) {
            int ch = s[i] - 'a';

            int leftStart = i - last[ch];
            int rightEnd  = n-i;

            result += 1LL * leftStart * rightEnd;

            last[ch] = i;
        }

        return result;
    }
};

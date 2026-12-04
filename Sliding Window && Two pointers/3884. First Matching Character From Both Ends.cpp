// TC  O(n/2)  SC O(1)
class Solution {
public:
    int firstMatchingIndex(string s) {
        
        int n = s.length();

        int i=0, j=n-1;

        for(int i=0; i<=n/2; i++) {
            if(s[i] == s[n-i-1]) {
                return i;
            }
        }

        return -1;
    }
};
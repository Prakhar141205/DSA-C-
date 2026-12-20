class Solution {
public:
    int t[50];
    Solution() {
        memset(t, -1, sizeof(t));
    }
    int climbStairs(int n) {
        if(t[n] != -1) {
            return t[n];
        }
        if(n == 0) return 1;
        if(n == 1 or n == 2) return n;
        return t[n] = climbStairs(n-1) + climbStairs(n-2);
    }
};
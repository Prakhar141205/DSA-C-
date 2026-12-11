//Approach (Trying each index as replacement and greedily picking left and right free index)
//T.C : O(m+n)
//S.C : O(n)
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        vector<int> leftFirstFreeIdx(n, 100001);
        int j = 0;
        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i])
                j++;

            if (j == m)
                break;

            leftFirstFreeIdx[i] = j + 1;
            j++;
        }

        vector<int> rightFirstFreeIdx(n, -1);
        j = m - 1;
        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i])
                j--;

            if (j < 0)
                break;

            rightFirstFreeIdx[i] = j - 1;
            j--;
        }


        for(int i = 0; i < n; i++) {
            int leftFree  = (i - 1 >= 0) ? leftFirstFreeIdx[i-1] : 0;
            int rightFree = (i + 1  < n) ? rightFirstFreeIdx[i+1] : m-1;

            if(leftFree <= rightFree)
                return true;
        }

        return false;
    }
};


class Solution {
public:
    int solve(int i, int j, int used,
              string &s, string &t,
              vector<vector<vector<int>>> &dp) {

        int n = s.size();
        int m = t.size();

        // All characters of s have been matched.
        if (i == n) {
            return 1;
        }

        // t is exhausted before matching all of s.
        if (j == m) {
            return 0;
        }

        // Memoization.
        if (dp[i][j][used] != -1) {
            return dp[i][j][used];
        }

        // Choice 1: Not take current character of t.
        int notTake = solve(i, j + 1, used, s, t, dp);

        int take = 0;

        // Choice 2: Take if characters are already equal.
        if (s[i] == t[j]) {
            take = solve(i + 1, j + 1, used, s, t, dp);
        }

        // Choice 3: Use our replacement.
        else if (used == 0) {
            take = solve(i + 1, j + 1, 1, s, t, dp);
        }

        return dp[i][j][used] = (take || notTake);
    }

    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();

        vector<vector<vector<int>>> dp(
            n, vector<vector<int>>(m, vector<int>(2, -1))
        );

        return solve(0, 0, 0, s, t, dp);
    }
};



class Solution {
public:
    bool canMakeSubsequence(string s, string t) {

        int n = s.size();
        int m = t.size();

        // left[i] = first free position in t after
        // matching s[0...i].
        vector<int> left(n, m + 1);

        int j = 0;

        // Match s from left to right.
        for (int i = 0; i < n; i++) {

            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) {
                break;
            }

            left[i] = j + 1;
            j++;
        }

        // right[i] = last free position in t before
        // matching s[i...n-1].
        vector<int> right(n, -1);

        j = m - 1;

        // Match s from right to left.
        for (int i = n - 1; i >= 0; i--) {

            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) {
                break;
            }

            right[i] = j - 1;
            j--;
        }

        // Try every index of s as the replacement position.
        for (int i = 0; i < n; i++) {

            int leftFree = (i == 0) ? 0 : left[i - 1];

            int rightFree = (i == n - 1) ? m - 1 : right[i + 1];

            // At least one position must be available
            // between the matched prefix and suffix.
            if (leftFree <= rightFree) {
                return true;
            }
        }

        return false;
    }
};

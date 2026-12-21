
class Solution {
public:
    // memo[i][j][diff + 999] stores whether the remaining
    // portions of s1 and s2 can be matched.
    //
    // Offset of 999 allows us to store negative diff values.
    int memo[41][41][1999];

    bool solve(int i, int j, int diff,
               string &s1, string &s2) {

        // Base case:
        // Both strings have been completely processed.
        // A valid match is possible only when diff == 0.
        if (i == s1.length() && j == s2.length()) {
            return diff == 0;
        }

        // Convert diff into a valid array index.
        int idx = diff + 999;

        // If this state has already been calculated,
        // return its stored result.
        if (memo[i][j][idx] != -1) {
            return memo[i][j][idx];
        }

        // Case 1: Current character in s1 is a digit.
        if (i < s1.length() && isdigit(s1[i])) {

            int num = 0;

            // Try interpreting 1, 2, or 3 consecutive digits
            // as a single number.
            for (int k = i;
                 k < s1.length() && k < i + 3 && isdigit(s1[k]);
                 k++) {

                num = num * 10 + (s1[k] - '0');

                // Digits in s1 contribute unmatched characters.
                // Therefore, increase diff by num.
                if (solve(k + 1, j, diff + num, s1, s2)) {
                    return memo[i][j][idx] = true;
                }
            }
        }

        // Case 2: Current character in s2 is a digit.
        if (j < s2.length() && isdigit(s2[j])) {

            int num = 0;

            // Try interpreting 1, 2, or 3 consecutive digits
            // as a single number.
            for (int k = j;
                 k < s2.length() && k < j + 3 && isdigit(s2[k]);
                 k++) {

                num = num * 10 + (s2[k] - '0');

                // Digits in s2 contribute unmatched characters.
                // Therefore, decrease diff by num.
                if (solve(i, k + 1, diff - num, s1, s2)) {
                    return memo[i][j][idx] = true;
                }
            }
        }

        // Case 3: s1 has extra unmatched characters.
        // Consume one character from s2 to balance the difference.
        if (diff > 0 && j < s2.length() && isalpha(s2[j])) {

            if (solve(i, j + 1, diff - 1, s1, s2)) {
                return memo[i][j][idx] = true;
            }
        }

        // Case 4: s2 has extra unmatched characters.
        // Consume one character from s1 to balance the difference.
        if (diff < 0 && i < s1.length() && isalpha(s1[i])) {

            if (solve(i + 1, j, diff + 1, s1, s2)) {
                return memo[i][j][idx] = true;
            }
        }

        // Case 5: Both sides are balanced.
        // Current characters must match.
        if (diff == 0 &&
            i < s1.length() &&
            j < s2.length() &&
            s1[i] == s2[j]) {

            if (solve(i + 1, j + 1, diff, s1, s2)) {
                return memo[i][j][idx] = true;
            }
        }

        // None of the possible transitions produced a match.
        return memo[i][j][idx] = false;
    }

    bool possiblyEquals(string s1, string s2) {

        // Initially, all memoization states are uncomputed.
        memset(memo, -1, sizeof(memo));

        // Start from both strings' first indices
        // with no unmatched characters.
        return solve(0, 0, 0, s1, s2);
    }
};

/*
TIME COMPLEXITY:

Let:
n = length of s1
m = length of s2
D = number of possible diff values (1999)

1. Number of possible DP states:
   i has at most n + 1 values.
   j has at most m + 1 values.
   diff has at most D values.

   Total states = O(n * m * D).

2. Work performed per state:
   - At most 3 digit interpretations from s1.
   - At most 3 digit interpretations from s2.
   - At most 3 additional character transitions.

   This is constant work: O(1).

3. Total Time Complexity:
   O(n * m * D).

   Since D = 1999 is bounded by the problem constraints:
   O(n * m) for the fixed diff range.

SPACE COMPLEXITY:

1. Memoization array:
   O(n * m * D).

2. Recursion stack:
   O(n + m) maximum depth.

Total Auxiliary Space:
   O(n * m * D).

Note:
   diff + 999 is used as an offset to handle negative
   diff values in the memoization array.
*/

class Solution {
public:
    bool dp[41][41][1999];

    bool possiblyEquals(string s1, string s2) {

        int n = s1.length();
        int m = s2.length();

        // Initially, mark every state as false.
        memset(dp, false, sizeof(dp));

        // Process both strings from right to left.
        for (int i = n; i >= 0; i--) {

            for (int j = m; j >= 0; j--) {

                // Try every possible diff value.
                for (int diff = -999; diff <= 999; diff++) {

                    // Convert diff into a valid array index.
                    int idx = diff + 999;

                    // Base case:
                    // Both strings are completely processed.
                    if (i == n && j == m) {
                        dp[i][j][idx] = (diff == 0);
                        continue;
                    }

                    // Case 1: Current character in s1 is a digit.
                    if (i < n && isdigit(s1[i])) {

                        int num = 0;

                        // Try 1, 2, or 3 consecutive digits.
                        for (int k = i;
                             k < n && k < i + 3 && isdigit(s1[k]);
                             k++) {

                            num = num * 10 + (s1[k] - '0');

                            // Digits in s1 increase diff.
                            int newDiff = diff + num;

                            // Check the diff boundary before accessing dp.
                            if (newDiff <= 999) {

                                if (dp[k + 1][j][newDiff + 999]) {
                                    dp[i][j][idx] = true;
                                }
                            }
                        }
                    }

                    // Case 2: Current character in s2 is a digit.
                    if (j < m && isdigit(s2[j])) {

                        int num = 0;

                        // Try 1, 2, or 3 consecutive digits.
                        for (int k = j;
                             k < m && k < j + 3 && isdigit(s2[k]);
                             k++) {

                            num = num * 10 + (s2[k] - '0');

                            // Digits in s2 decrease diff.
                            int newDiff = diff - num;

                            // Check the diff boundary before accessing dp.
                            if (newDiff >= -999) {

                                if (dp[i][k + 1][newDiff + 999]) {
                                    dp[i][j][idx] = true;
                                }
                            }
                        }
                    }

                    // Case 3: s1 has extra unmatched characters.
                    // Consume one character from s2.
                    if (diff > 0 && j < m && isalpha(s2[j])) {

                        if (dp[i][j + 1][diff - 1 + 999]) {
                            dp[i][j][idx] = true;
                        }
                    }

                    // Case 4: s2 has extra unmatched characters.
                    // Consume one character from s1.
                    if (diff < 0 && i < n && isalpha(s1[i])) {

                        if (dp[i + 1][j][diff + 1 + 999]) {
                            dp[i][j][idx] = true;
                        }
                    }

                    // Case 5: Both sides are balanced.
                    // Current characters must match.
                    if (diff == 0 &&
                        i < n &&
                        j < m &&
                        s1[i] == s2[j]) {

                        if (dp[i + 1][j + 1][idx]) {
                            dp[i][j][idx] = true;
                        }
                    }
                }
            }
        }

        // Starting state: i = 0, j = 0, diff = 0.
        return dp[0][0][999];
    }
};

/*
TIME COMPLEXITY:

Let:
n = length of s1
m = length of s2
D = 1999 possible diff values.

1. Three nested loops:
   - i runs n + 1 times.
   - j runs m + 1 times.
   - diff runs D times.

2. Work inside each state:
   - At most 3 digit interpretations for s1.
   - At most 3 digit interpretations for s2.
   - Constant-time character transitions.

   Therefore, work per state = O(1).

Total Time Complexity:
   O(n * m * D).

SPACE COMPLEXITY:

The 3D DP array stores all possible states.

Total Auxiliary Space:
   O(n * m * D).

There is no recursion stack in this approach.

IMPORTANT:
Bottom-up DP calculates every possible diff state,
even if many states are unreachable.

Top-down memoization calculates only states reached
through recursion. This is why tabulation may be slower
in practice despite having the same worst-case complexity.
*/

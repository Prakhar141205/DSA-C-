
/************************************************************ C++ ************************************************/
// Approach 1: Recursion + Memoization
// T.C: O(L * N * L) approximately, where L = number of digits in N^2
// S.C: O(N * L) for DP table + O(L) recursion stack
// Here, N represents the current number being checked.

class Solution {
public:

    // Checks whether the remaining string can be partitioned
    // such that the total sum becomes equal to target.
    bool check(int i, int currsum, string s, int target,
               vector<vector<int>>& t) {

        // Base case: All characters have been processed.
        // Check whether the accumulated sum equals the target.
        if (i == s.length()) {
            return currsum == target;
        }

        // Pruning: If the sum exceeds the target,
        // there is no need to explore further.
        if (currsum > target) {
            return false;
        }

        // If this state has already been calculated,
        // return the previously stored result.
        if (t[i][currsum] != -1) {
            return t[i][currsum];
        }

        bool possible = false;

        // Try every possible substring starting from index i.
        for (int j = i; j < s.length(); j++) {

            // Extract substring from index i to j.
            string currentString = s.substr(i, j - i + 1);

            // Convert the substring into an integer.
            int addend = stoi(currentString);

            // Add the selected substring to currsum
            // and recursively process the remaining string.
            possible = possible ||
                       check(j + 1, currsum + addend,
                             s, target, t);

            // If any partition gives the required sum,
            // there is no need to check other partitions.
            if (possible) {
                return t[i][currsum] = true;
            }
        }

        // Store and return the result of the current state.
        return t[i][currsum] = possible;
    }

    int punishmentNumber(int n) {

        int punishmentNum = 0;

        // Check every number from 1 to n.
        for (int num = 1; num <= n; num++) {

            // Calculate the square of the current number.
            int squareNum = num * num;

            // Convert the square into a string.
            string s = to_string(squareNum);

            // DP table:
            // Rows represent string indices.
            // Columns represent possible accumulated sums.
            // -1 means the state has not been calculated.
            vector<vector<int>> t(
                s.size(), vector<int>(num + 1, -1)
            );

            // Check whether a valid partition exists.
            if (check(0, 0, s, num, t)) {

                // If valid, add the square to the answer.
                punishmentNum += squareNum;
            }
        }

        return punishmentNum;
    }
};



/************************************************************ C++ ************************************************/
// Approach 2: Recursion using Integer Manipulation
// T.C: O(2^L) per number, where L = number of digits in N^2
// S.C: O(L) recursion stack
// No memoization is used.

class Solution {
public:

    // Checks whether the digits of num can be divided into
    // groups whose sum equals the target.
    bool check(int num, int currnum, int target) {

        // Base case: All digits have been processed.
        // Check whether the accumulated sum equals target.
        if (num == 0) {
            return currnum == target;
        }

        // Pruning: If the accumulated sum exceeds target,
        // this partition cannot produce a valid answer.
        if (currnum > target) {
            return false;
        }

        // Try taking the last 1 digit.
        bool oneDigit = check(
            num / 10,
            currnum + num % 10,
            target
        );

        // Try taking the last 2 digits.
        bool twoDigits = check(
            num / 100,
            currnum + num % 100,
            target
        );

        // Try taking the last 3 digits.
        bool threeDigits = check(
            num / 1000,
            currnum + num % 1000,
            target
        );

        // Try taking the last 4 digits.
        bool fourDigits = check(
            num / 10000,
            currnum + num % 10000,
            target
        );

        // If any partition produces the target sum,
        // return true.
        return oneDigit || twoDigits || threeDigits || fourDigits;
    }

    int punishmentNumber(int n) {

        int punishmentNum = 0;

        // Check every number from 1 to n.
        for (int currentNum = 1; currentNum <= n; currentNum++) {

            // Calculate its square.
            int squareNum = currentNum * currentNum;

            // Check whether the square can be partitioned
            // into groups whose sum equals currentNum.
            if (check(squareNum, 0, currentNum)) {

                // Add the square if a valid partition exists.
                punishmentNum += squareNum;
            }
        }

        return punishmentNum;
    }
};

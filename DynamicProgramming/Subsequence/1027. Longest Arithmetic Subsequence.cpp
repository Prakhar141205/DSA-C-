
class Solution {
public:
    int longestArithSeqLength(vector<int>& nums) {

        int n = nums.size();

        // Any two elements form an arithmetic subsequence
        if(n <= 2) {
            return n;
        }

        // t[i][diff] = length of the longest arithmetic
        // subsequence ending at index i with common difference diff.
        //
        // Difference ranges from -500 to 500.
        // Adding 500 shifts it into the range [0, 1000].
        vector<vector<int>> t(n, vector<int>(1001, 0));

        int result = 0;

        // Select the ending index of the subsequence
        for(int i = 1; i < n; i++) {

            // Select the previous index
            for(int j = 0; j < i; j++) {

                // Calculate common difference
                // Add 500 to handle negative differences
                int diff = nums[i] - nums[j] + 500;

                // If a subsequence ending at j with this difference
                // already exists, extend it by nums[i].
                //
                // Otherwise, start a new subsequence of length 2.
                t[i][diff] = (t[j][diff] > 0)
                              ? t[j][diff] + 1
                              : 2;

                // Update the maximum length found so far
                result = max(result, t[i][diff]);
            }
        }

        return result;
    }
};

/*
TIME COMPLEXITY DERIVATION:

Let:
n = number of elements
D = number of possible common differences

1. DP initialization:
   We create an n * 1001 table.
   Complexity = O(n * D)

2. Nested loops:
   Outer loop runs n times.
   Inner loop runs at most n times.

   For every pair (j, i):
   - Calculate the difference: O(1)
   - Access previous DP state: O(1)
   - Update current DP state: O(1)

   Total = O(n^2)

3. Overall Time Complexity:
   O(n * D + n^2)

   Since D = 1001 is constant:
   O(n^2)

SPACE COMPLEXITY:

DP table:
O(n * D)

Since D = 1001 is constant:
O(n)
*/


class Solution {
public:
    int n;

    // t[i][diff + 501] stores the maximum number of
    // additional elements that can be selected before index i
    // with the required common difference.
    int t[1001][1003];

    int solve(vector<int>& nums, int i, int diff) {

        // No elements are available before index 0
        if(i < 0) {
            return 0;
        }

        // Shift diff by 501 because differences can be negative.
        // If this state is already calculated, return its answer.
        if(t[i][diff + 501] != -1) {
            return t[i][diff + 501];
        }

        int ans = 0;

        // Search for a previous element having the required difference
        for(int k = i - 1; k >= 0; k--) {

            // Check whether nums[k] can be the previous element
            if(nums[i] - nums[k] == diff) {

                // Include nums[k] and recursively search further
                ans = max(ans, 1 + solve(nums, k, diff));
            }
        }

        // Store and return the maximum additional elements
        return t[i][diff + 501] = ans;
    }

    int longestArithSeqLength(vector<int>& nums) {

        n = nums.size();

        // Any two elements can form an arithmetic subsequence
        if(n <= 2) {
            return n;
        }

        // Initialize all memoization states as uncomputed
        memset(t, -1, sizeof(t));

        int result = 0;

        // Fix the last two elements of the arithmetic subsequence
        for(int i = 0; i < n; i++) {

            for(int j = i + 1; j < n; j++) {

                // Their difference becomes the common difference
                int diff = nums[j] - nums[i];

                // Two elements are already selected: nums[i], nums[j].
                // Find how many more elements can be added before i.
                result = max(result, 2 + solve(nums, i, diff));
            }
        }

        return result;
    }
};

/*
TIME COMPLEXITY DERIVATION:

Let:
n = number of elements
D = number of possible common differences

1. Initialization:
   memset(t, -1, sizeof(t))
   O(n * D) for a dynamically sized table.
   Here the fixed table has dimensions 1001 * 1003.

2. Outer two loops:
   We select every possible pair (i, j).
   Number of pairs = n * (n - 1) / 2
   Complexity = O(n^2)

3. Recursive solve():
   There are O(n * D) possible states:
   (index, common difference).

   Each state scans all previous indices.
   Each scan takes O(n).

   Therefore:
   O(n * D * n) = O(n^2 * D)

4. Overall Time Complexity:
   O(n^2 * D)

   Since nums[i] <= 500 and nums[i] >= 0,
   the common difference ranges from -500 to 500.
   D = 1001, which is constant.

   Therefore, the theoretical complexity is O(n^2).

SPACE COMPLEXITY:

1. Memoization table:
   O(n * D)

2. Recursive call stack:
   O(n)

Overall auxiliary space:
O(n * D + n) = O(n * D)

Since D is bounded by 1001, this is O(n).
*/

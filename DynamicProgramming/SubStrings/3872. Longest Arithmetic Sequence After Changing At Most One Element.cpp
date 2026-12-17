
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {

        int n = nums.size();

        // Minimum possible answer is 3 because
        // the problem guarantees n >= 4.
        int result = 3;

        // ------------------------------------------------
        // CASE 1: Extend an existing arithmetic subarray
        // ------------------------------------------------

        int len = 2;

        for (int i = 2; i < n; i++) {

            // Check whether the last two differences are equal.
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {

                len++;
            }
            else {
                // Start a new arithmetic subarray.
                len = 2;
            }

            // We can modify one element to extend the
            // current arithmetic subarray by at most 1.
            result = max(result, min(n, len + 1));
        }

        // ------------------------------------------------
        // CASE 2: Merge left and right arithmetic subarrays
        // ------------------------------------------------

        // Consider nums[i] as the element we can modify.
        for (int i = 1; i + 1 < n; i++) {

            // To form an arithmetic sequence across the
            // modified middle element, the common difference
            // must be half the difference between its neighbors.
            int gap = nums[i + 1] - nums[i - 1];

            // The required common difference must be an integer.
            if (gap % 2 != 0)
                continue;

            int d = gap / 2;

            // If the current middle element already produces
            // the required difference, this merge case is unnecessary.
            if (nums[i] - nums[i - 1] == d)
                continue;

            // Count the consecutive elements on the left
            // having common difference d.
            int left = 1;

            for (int j = i - 1;
                 j >= 1 && nums[j] - nums[j - 1] == d;
                 j--) {

                left++;
            }

            // Count the consecutive elements on the right
            // having common difference d.
            int right = 1;

            for (int j = i + 1;
                 j + 1 < n && nums[j + 1] - nums[j] == d;
                 j++) {

                right++;
            }

            // Modify nums[i] to connect both sides.
            // Total length = left + modified middle + right.
            result = max(result, left + 1 + right);
        }

        return result;
    }
};

/*
TIME COMPLEXITY:

First pass:
- The loop runs from index 2 to n-1.
- Each iteration performs O(1) operations.
- Complexity = O(n).

Second pass:
- The outer loop runs O(n) times.
- For each middle index, the left and right scans
  together take O(n) time in the worst case.
- Complexity = O(n^2) in the worst case.

Overall Time Complexity = O(n^2).

SPACE COMPLEXITY:
- Only a constant number of variables are used.
- No additional array or data structure is created.

Auxiliary Space Complexity = O(1).
*/


class Solution {
public:
    vector<vector<vector<int>>> t;

    int solve(vector<int>& nums,int l, int r, int diff) {

        if(l > r) return diff == 0 ? 0 : -100000;
        if(l == r) return diff == 0 ? 1 : -100000;


        int &ans = t[l][r][diff+1000];
        if(ans != -1) return ans;
        ans =solve(nums, l+1, r, diff);
        ans = max(ans, solve(nums, l, r-1, diff));

        ans = max(ans, 2 + solve(nums, l+1, r-1, diff + nums[l] - nums[r])) ;

        return ans;
    } 
    int longestMirrorSubsequence(vector<int>& nums) {
        int n = nums.size();

        t.assign(n, vector<vector<int>> (n, vector<int> (2001, -1)));
        return solve(nums, 0, nums.size()-1, 0);
    }
};


class Solution {
public:

    // DP state:
    // t[l][r][diff + 1000]
    //
    // l    = Left pointer
    // r    = Right pointer
    // diff = Sum of selected left half - Sum of selected right half
    //
    // Offset 1000 is used because diff can be negative.
    vector<vector<vector<int>>> t;


    int solve(vector<int>& nums, int l, int r, int diff) {

        // Base case 1:
        // No elements are remaining.
        // The two selected halves must have equal sums.
        if(l > r) {
            return (diff == 0) ? 0 : -1000000;
        }


        // Base case 2:
        // Only one element is remaining.
        // It can be selected as the middle element.
        // Its value is ignored in a mirror subsequence.
        if(l == r) {
            return (diff == 0) ? 1 : -1000000;
        }


        // Access the DP state.
        // Add 1000 to diff to convert a negative index
        // into a valid non-negative array index.
        int &ans = t[l][r][diff + 1000];


        // If this state has already been calculated,
        // return the previously stored result.
        if(ans != -1) {
            return ans;
        }


        // Initially, mark this state as impossible.
        ans = -1000000;


        // Choice 1: Skip the left element.
        // Move the left pointer forward.
        // Difference remains unchanged.
        ans = max(ans,
            solve(nums, l + 1, r, diff)
        );


        // Choice 2: Skip the right element.
        // Move the right pointer backward.
        // Difference remains unchanged.
        ans = max(ans,
            solve(nums, l, r - 1, diff)
        );


        // Choice 3: Select both left and right elements.
        //
        // nums[l] contributes to the left half.
        // nums[r] contributes to the right half.
        //
        // Therefore, update the difference:
        // newDiff = diff + nums[l] - nums[r]
        //
        // We select two elements, so add 2 to the answer.
        ans = max(ans,
            2 + solve(
                nums,
                l + 1,
                r - 1,
                diff + nums[l] - nums[r]
            )
        );


        // Store and return the maximum valid length.
        return ans;
    }


    int longestMirrorSubsequence(vector<int>& nums) {

        int n = nums.size();

        // Initialize DP table.
        //
        // Dimensions:
        // n       -> Left pointer
        // n       -> Right pointer
        // 2001    -> Difference range from -1000 to +1000
        //
        // -1 means the state has not been calculated yet.
        t.assign(
            n,
            vector<vector<int>>(
                n,
                vector<int>(2001, -1)
            )
        );


        // Initially:
        // l = 0
        // r = n - 1
        // diff = 0 (no elements selected yet)
        return solve(nums, 0, n - 1, 0);
    }
};


/*
    ==========================================
             TIME COMPLEXITY
    ==========================================

    Our DP state is:

        t[l][r][diff + 1000]

    There are three state variables:

    1. l:
       Can have at most n values.

    2. r:
       Can have at most n values.

    3. diff:
       Can range from -1000 to +1000.
       Therefore, it has 2001 possible values.

    Total number of DP states:

        n * n * 2001

        = O(n^2 * 2001)

        = O(n^2)

    For every state, we perform at most three
    recursive transitions:

        1. Skip left
        2. Skip right
        3. Select both

    Each transition takes O(1) time.

    Therefore:

        TIME COMPLEXITY = O(n^2 * 2001)

        Since 2001 is constant:

        TIME COMPLEXITY = O(n^2)


    ==========================================
             SPACE COMPLEXITY
    ==========================================

    DP table dimensions:

        n * n * 2001

    Therefore, DP storage:

        O(n^2 * 2001) = O(n^2)

    Maximum recursion depth is O(n), because
    each recursive call reduces the remaining range
    by at least one element.

    Therefore:

        Auxiliary recursion stack = O(n)

    Total space is dominated by the DP table.

        SPACE COMPLEXITY = O(n^2)


    ==========================================
             FINAL COMPLEXITIES
    ==========================================

    Time  : O(n^2 * 2001) = O(n^2)
    Space : O(n^2 * 2001) = O(n^2)
*/

class Solution {
public:

    const int NEG = -1000000000;

    int solve(vector<int>& nums, int l, int r, int diff) {

        // Base case 1: No elements are remaining.
        // Both selected halves must have equal sums.
        if(l > r) {
            return (diff == 0) ? 0 : NEG;
        }

        // Base case 2: One element is remaining.
        // It can be selected as the middle element.
        // Its value is ignored.
        if(l == r) {
            return (diff == 0) ? 1 : NEG;
        }

        // Initially, assume this state is invalid.
        int ans = NEG;

        // Choice 1: Skip the left element.
        // No change in length or difference.
        ans = max(ans, solve(nums, l + 1, r, diff));

        // Choice 2: Skip the right element.
        // No change in length or difference.
        ans = max(ans, solve(nums, l, r - 1, diff));

        // Choice 3: Select both left and right elements.
        // Length increases by 2.
        // Update difference between the two halves.
        int newDiff = diff + nums[l] - nums[r];

        ans = max(ans, 2 + solve(
            nums, l + 1, r - 1, newDiff
        ));

        return ans;
    }

    int longestMirrorSubsequence(vector<int>& nums) {

        int n = nums.size();

        // Initially, no elements are selected.
        // Therefore, diff = 0.
        return solve(nums, 0, n - 1, 0);
    }
};


/*
    TIME COMPLEXITY DERIVATION:

    Let T(n) be the maximum number of recursive calls
    for an array of size n.

    At every recursive call, we have 3 choices:

    1. Skip left  -> T(n-1)
    2. Skip right -> T(n-1)
    3. Select both -> T(n-2)

    Therefore, the recurrence is:

        T(n) = 2T(n-1) + T(n-2)

    Solving the recurrence using the characteristic equation:

        x^2 - 2x - 1 = 0

        x = 1 ± sqrt(2)

    The dominant root is 1 + sqrt(2).

    Therefore:

        Time Complexity = O((1 + sqrt(2))^n)


    SPACE COMPLEXITY DERIVATION:

    Each recursive call reduces the remaining range
    by at least one element.

    Maximum recursion depth = O(n).

    Each recursive call uses O(1) auxiliary space.

    Therefore:

        Auxiliary Space = O(n)


    FINAL COMPLEXITIES:

    Time  : O((1 + sqrt(2))^n)
    Space : O(n)
*/


class Solution {
public:

    // Checks whether the given subsequence is a mirror subsequence.
    bool isMirror(vector<int>& temp) {

        int len = temp.size();

        int leftSum = 0;
        int rightSum = 0;

        // Compare corresponding elements from both ends.
        // If length is odd, the middle element is automatically ignored.
        for(int i = 0; i < len / 2; i++) {

            leftSum += temp[i];
            rightSum += temp[len - 1 - i];
        }

        return leftSum == rightSum;
    }


    // Generates all possible subsequences recursively.
    int solve(vector<int>& nums, int idx, vector<int>& temp) {

        // Base case: All elements have been processed.
        if(idx == nums.size()) {

            // Empty subsequence is not allowed.
            if(temp.empty()) {
                return 0;
            }

            // Check whether the generated subsequence is valid.
            if(isMirror(temp)) {
                return temp.size();
            }

            // Invalid subsequence.
            return 0;
        }


        // Choice 1: TAKE the current element.
        temp.push_back(nums[idx]);

        int take = solve(nums, idx + 1, temp);

        // Backtracking: Remove the current element.
        // This restores temp before exploring the skip choice.
        temp.pop_back();


        // Choice 2: SKIP the current element.
        int skip = solve(nums, idx + 1, temp);


        // Return the maximum valid subsequence length.
        return max(take, skip);
    }


    int longestMirrorSubsequence(vector<int>& nums) {

        vector<int> temp;

        return solve(nums, 0, temp);
    }
};


/*
    TIME COMPLEXITY DERIVATION:

    At every index, we have two choices:

    1. Take the current element.
    2. Skip the current element.

    Therefore, the recurrence for generating subsequences is:

        T(n) = 2 * T(n - 1) + O(n)

    Why O(n)?

    At every leaf node, isMirror() takes O(n)
    time to calculate the two sums.

    There are 2^n possible subsequences.

    Therefore:

        Time Complexity = O(n * 2^n)


    SPACE COMPLEXITY DERIVATION:

    Maximum recursion depth = O(n).

    The temporary subsequence can contain at most n elements.

    Therefore:

        Auxiliary Space = O(n)


    FINAL COMPLEXITIES:

    Time  : O(n * 2^n)
    Space : O(n)
*/

class Solution {
public:

    // Recursively selects elements from the left and right regions.
    int solve(vector<int>& nums, int idx, int split,
              int leftSum, int rightSum,
              int leftCount, int rightCount) {


        // Base case: All elements have been processed.
        if(idx == nums.size()) {

            // Both halves must have:
            // 1. Equal sums.
            // 2. Equal number of selected elements.

            if(leftSum == rightSum &&
               leftCount == rightCount) {

                return leftCount + rightCount;
            }

            // Invalid selection.
            return 0;
        }


        // Initially, skip the current element.
        int ans = solve(nums, idx + 1, split,
                        leftSum, rightSum,
                        leftCount, rightCount);


        // Choice 1: Select the current element in the left half.
        if(idx < split) {

            int takeLeft = solve(
                nums, idx + 1, split,
                leftSum + nums[idx], rightSum,
                leftCount + 1, rightCount
            );

            ans = max(ans, takeLeft);
        }


        // Choice 2: Select the current element in the right half.
        if(idx >= split) {

            int takeRight = solve(
                nums, idx + 1, split,
                leftSum, rightSum + nums[idx],
                leftCount, rightCount + 1
            );

            ans = max(ans, takeRight);
        }


        // Return the maximum valid subsequence length.
        return ans;
    }


    int longestMirrorSubsequence(vector<int>& nums) {

        int n = nums.size();

        // A single element is always a valid subsequence.
        int ans = 1;


        // Try every possible split position.
        for(int split = 0; split <= n; split++) {

            int current = solve(
                nums, 0, split,
                0, 0, 0, 0
            );

            ans = max(ans, current);
        }


        return ans;
    }
};


/*
    TIME COMPLEXITY DERIVATION:

    Let T(n) be the number of recursive calls
    for one fixed split position.

    At every index, we have at most two choices:

    1. Skip the current element.
    2. Select the current element.

    Therefore:

        T(n) = 2 * T(n - 1) + O(1)

    Solving this recurrence:

        T(n) = O(2^n)


    Now, we try every possible split position.

    Number of split positions = n + 1

    Therefore, total time complexity:

        O((n + 1) * 2^n)

        = O(n * 2^n)


    SPACE COMPLEXITY DERIVATION:

    Maximum recursion depth = O(n).

    Each recursive call uses O(1) extra space.

    The split loop is iterative and uses O(1) space.

    Therefore:

        Auxiliary Space = O(n)


    FINAL COMPLEXITIES:

    Time  : O(n * 2^n)
    Space : O(n)
*/

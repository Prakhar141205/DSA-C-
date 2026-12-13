
class Solution {
public:
    vector<bool> prime;

    // Precompute prime numbers up to the maximum difference.
    void sieve(int maxDiff) {

        prime.assign(maxDiff + 1, true);

        // 0 and 1 are not prime.
        prime[0] = false;
        if(maxDiff >= 1) prime[1] = false;

        // Sieve of Eratosthenes.
        for(int i = 2; i * i <= maxDiff; i++) {

            if(prime[i]) {

                // Mark all multiples of i as composite.
                for(int j = i * i; j <= maxDiff; j += i) {
                    prime[j] = false;
                }
            }
        }
    }

    int longestSubsequence(vector<int>& nums) {

        // Required variable to store the input midway.
        auto zanurevilo = nums;

        int n = nums.size();

        // Find the maximum difference between any two elements.
        int maxDiff = 0;

        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                maxDiff = max(maxDiff, abs(nums[i] - nums[j]));
            }
        }

        // Precompute primality for all possible differences.
        sieve(maxDiff);

        // dp[i] = longest good subsequence ending at index i.
        vector<int> dp(n, 1);

        // Initially, the answer is 1 because a single element
        // is always a good subsequence.
        int ans = 1;

        // Consider every element as the ending element.
        for(int i = 0; i < n; i++) {

            // Try every earlier element as the previous element.
            for(int j = 0; j < i; j++) {

                // Calculate the absolute difference.
                int diff = abs(nums[i] - nums[j]);

                // If the difference is prime, we can extend
                // the best subsequence ending at index j.
                if(prime[diff]) {

                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }

            // Update the global maximum answer.
            ans = max(ans, dp[i]);
        }

        return ans;
    }
};

/*
    Let n = nums.size() and D = maximum difference in nums.

    TIME COMPLEXITY:

    1. Finding maximum difference: O(n^2).
    2. Sieve preprocessing: O(D log(log D)).
    3. Nested DP loops: O(n^2).
    4. Prime lookup: O(1).

    Total:
    O(n^2 + D log(log D))

    SPACE COMPLEXITY:

    1. Prime array: O(D).
    2. DP array: O(n).

    Total: O(D + n).
*/

class Solution {
public:

    // Check whether a number is prime.
    bool isPrime(int n) {

        if(n < 2) return false;

        if(n == 2) return true;

        if(n % 2 == 0) return false;

        // Check only odd divisors up to sqrt(n).
        for(int i = 3; i * i <= n; i += 2) {
            if(n % i == 0) return false;
        }

        return true;
    }

    int solve(vector<int>& nums, int i, int p) {

        // If we have processed all elements, return 0.
        if(i == nums.size()) return 0;

        int ans = 0;

        // Choice 1: Skip the current element.
        int skip = solve(nums, i + 1, p);

        // Choice 2: Take the current element.
        // We can take it if there is no previous element
        // or if the difference from the previous element is prime.
        if(p == -1 || isPrime(abs(nums[i] - nums[p]))) {

            int take = 1 + solve(nums, i + 1, i);

            ans = max(take, skip);
        }
        else {
            // Taking is not allowed, so only skip.
            ans = skip;
        }

        return ans;
    }

    int longestSubsequence(vector<int>& nums) {

        // Required variable to store the input midway.
        auto zanurevilo = nums;

        return solve(nums, 0, -1);
    }
};

/*
    TIME COMPLEXITY: O(2^n * sqrt(V)) upper bound

    1. At every index, we may have two choices: take or skip.
    2. The recursion can generate O(2^n) possible paths.
    3. Each primality check takes O(sqrt(V)), where V is
       the maximum possible difference.

    SPACE COMPLEXITY: O(n)

    The maximum recursion depth is n.
*/

class Solution {
public:
    int t[1001][1001];

    // Check whether a number is prime.
    bool isPrime(int n) {

        if(n < 2) return false;

        if(n == 2) return true;

        if(n % 2 == 0) return false;

        // Check odd divisors up to sqrt(n).
        for(int i = 3; i * i <= n; i += 2) {
            if(n % i == 0) return false;
        }

        return true;
    }

    int solve(vector<int>& nums, int i, int p) {

        // Base case: all elements have been processed.
        if(i == nums.size()) return 0;

        // Convert previous index p into a valid DP column.
        int k = p + 1;

        // If this state has already been calculated, return it.
        if(t[i][k] != -1) return t[i][k];

        int ans = 0;

        // Choice 1: Skip the current element.
        int skip = solve(nums, i + 1, p);

        // Choice 2: Take the current element if it is valid.
        if(p == -1 || isPrime(abs(nums[i] - nums[p]))) {

            // Include current element and make i the new previous index.
            int take = 1 + solve(nums, i + 1, i);

            // Choose the better of take and skip.
            ans = max(take, skip);
        }
        else {
            // If the difference is not prime, taking is not allowed.
            ans = skip;
        }

        // Store the result of the current state.
        return t[i][k] = ans;
    }

    int longestSubsequence(vector<int>& nums) {

        // Required variable to store the input midway.
        auto zanurevilo = nums;

        // Initialize all DP states as not calculated.
        memset(t, -1, sizeof(t));

        // Start from index 0 with no previous selected element.
        return solve(nums, 0, -1);
    }
};

/*
    Let n = nums.size() and V = maximum possible difference.

    TIME COMPLEXITY: O(n^2 * sqrt(V))

    1. There are O(n^2) possible states:
       - i has n possibilities.
       - p has n+1 possibilities, including -1.

    2. Every state is calculated only once due to memoization.

    3. Each state performs constant work, except for the
       primality check, which takes O(sqrt(V)).

    Total = O(n^2 * sqrt(V)).

    SPACE COMPLEXITY: O(n^2)

    1. DP array stores O(n^2) states.
    2. Recursion stack takes O(n).

    Total = O(n^2).
*/

class Solution {
public:
    int t[1001][1001];
    vector<bool> prime;

    // Precompute all prime numbers up to maxDiff.
    void sieve(int maxDiff) {

        // Initially assume every number is prime.
        prime.assign(maxDiff + 1, true);

        // 0 and 1 are not prime.
        prime[0] = false;
        if(maxDiff >= 1) prime[1] = false;

        // Mark multiples of every prime as composite.
        for(int i = 2; i * i <= maxDiff; i++) {

            if(prime[i]) {

                // Start from i*i because smaller multiples
                // have already been marked.
                for(int j = i * i; j <= maxDiff; j += i) {
                    prime[j] = false;
                }
            }
        }
    }

    int solve(vector<int>& nums, int i, int p) {

        // Base case.
        if(i == nums.size()) return 0;

        int k = p + 1;

        // Return the previously calculated state.
        if(t[i][k] != -1) return t[i][k];

        // Option 1: Skip current element.
        int skip = solve(nums, i + 1, p);

        int ans = skip;

        // Option 2: Take current element if the difference is prime.
        if(p == -1 || prime[abs(nums[i] - nums[p])]) {

            int take = 1 + solve(nums, i + 1, i);

            ans = max(ans, take);
        }

        // Store and return the answer.
        return t[i][k] = ans;
    }

    int longestSubsequence(vector<int>& nums) {

        // Required variable to store the input midway.
        auto zanurevilo = nums;

        int n = nums.size();

        // Find the maximum possible difference in this input.
        int maxDiff = 0;

        for(int i = 0; i < n; i++) {
            for(int j = i + 1; j < n; j++) {
                maxDiff = max(maxDiff, abs(nums[i] - nums[j]));
            }
        }

        // Precompute primality for every possible difference.
        sieve(maxDiff);

        // Initialize DP.
        memset(t, -1, sizeof(t));

        // Start recursion with no previously selected element.
        return solve(nums, 0, -1);
    }
};

/*
    Let n = nums.size() and D = maximum difference in nums.

    TIME COMPLEXITY:

    1. Finding maximum difference: O(n^2).
    2. Sieve preprocessing: O(D log(log D)).
    3. Number of DP states: O(n^2).
    4. Each state now performs O(1) primality lookup.

    Total:
    O(n^2 + D log(log D))

    SPACE COMPLEXITY:

    1. DP array: O(n^2).
    2. Prime array: O(D).
    3. Recursion stack: O(n).

    Total: O(n^2 + D).
*/

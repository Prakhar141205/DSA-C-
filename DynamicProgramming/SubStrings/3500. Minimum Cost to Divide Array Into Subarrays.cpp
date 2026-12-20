
class Solution {
public:
    typedef long long ll;

    vector<ll> prefixSum;
    vector<ll> costPrefixSum;
    vector<ll> dp;

    ll totalCost;
    int k;

    ll solve(int i) {

        // Base case: no elements remaining.
        if (i == 0)
            return 0;

        // Return the already calculated answer.
        if (dp[i] != -1)
            return dp[i];

        ll ans = LLONG_MAX;

        // Try every possible starting index of the last subarray.
        for (int j = 0; j < i; j++) {

            // Cost of the last subarray [j ... i-1].
            ll segmentCost =
                prefixSum[i] *
                (costPrefixSum[i] - costPrefixSum[j]);

            // Additional contribution due to the cut before j.
            ll cutCost = 0;

            if (j > 0) {
                cutCost =
                    1LL * k * (totalCost - costPrefixSum[j]);
            }

            // Recursively calculate the minimum cost
            // for the first j elements.
            ll currCost =
                solve(j) + segmentCost + cutCost;

            ans = min(ans, currCost);
        }

        // Store and return the result.
        return dp[i] = ans;
    }

    long long minimumCost(vector<int>& nums,
                          vector<int>& cost,
                          int k) {

        int n = nums.size();

        this->k = k;

        prefixSum.assign(n + 1, 0);
        costPrefixSum.assign(n + 1, 0);

        dp.assign(n + 1, -1);

        // Build prefix sums.
        for (int i = 0; i < n; i++) {

            prefixSum[i + 1] =
                prefixSum[i] + nums[i];

            costPrefixSum[i + 1] =
                costPrefixSum[i] + cost[i];
        }

        // Total sum of the cost array.
        totalCost = costPrefixSum[n];

        // Calculate adjusted minimum cost.
        ll ans = solve(n);

        // Add the constant contribution.
        return ans + 1LL * k * totalCost;
    }
};

/*
TIME COMPLEXITY:

1. Prefix sum construction:
   O(n)

2. Memoization:
   There are n+1 possible states: solve(0) ... solve(n).

3. Each state solve(i) iterates over i possible
   starting positions.

   Total transitions:
   1 + 2 + 3 + ... + n
   = n(n+1)/2
   = O(n^2)

Overall TC = O(n^2).

SPACE COMPLEXITY:

1. prefixSum = O(n)
2. costPrefixSum = O(n)
3. dp array = O(n)
4. Recursion stack = O(n)

Overall Auxiliary SC = O(n).
*/

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {

        int n = nums.size();

        // Prefix sums:
        // prefixNums[i] = sum of nums[0 ... i-1]
        // prefixCost[i] = sum of cost[0 ... i-1]
        vector<long long> prefixNums(n + 1, 0);
        vector<long long> prefixCost(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefixNums[i + 1] = prefixNums[i] + nums[i];
            prefixCost[i + 1] = prefixCost[i] + cost[i];
        }

        // Total sum of the cost array.
        long long totalCost = prefixCost[n];

        // dp[i] = minimum adjusted cost to divide
        // the first i elements.
        vector<long long> dp(n + 1, LLONG_MAX);

        // Base case: no elements means zero cost.
        dp[0] = 0;

        // Calculate minimum cost for every prefix.
        for (int i = 1; i <= n; i++) {

            // j represents the starting index of the
            // last subarray: nums[j ... i-1].
            for (int j = 0; j < i; j++) {

                // Cost contribution of the last subarray.
                long long segmentCost =
                    prefixNums[i] * (prefixCost[i] - prefixCost[j]);

                // Additional contribution when we create
                // a cut before index j.
                long long cutCost = 0;

                if (j > 0) {
                    cutCost = 1LL * k * (totalCost - prefixCost[j]);
                }

                // Previous optimal cost + current segment cost
                // + cost of the new cut.
                long long currentCost =
                    dp[j] + segmentCost + cutCost;

                dp[i] = min(dp[i], currentCost);
            }
        }

        // Add the constant contribution k * totalCost.
        return dp[n] + 1LL * k * totalCost;
    }
};

/*
TIME COMPLEXITY:

1. Building prefixNums and prefixCost:
   O(n)

2. Initializing the DP array:
   O(n)

3. DP transitions:
   Outer loop runs n times.
   Inner loop runs i times for each i.

   Total iterations:
   1 + 2 + 3 + ... + n
   = n * (n + 1) / 2
   = O(n^2)

4. Every transition takes O(1) time.

Overall Time Complexity = O(n^2).

SPACE COMPLEXITY:

1. prefixNums = O(n)
2. prefixCost = O(n)
3. dp = O(n)

Overall Auxiliary Space Complexity = O(n).
*/

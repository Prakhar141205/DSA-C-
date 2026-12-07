
class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, long long k) {

        int n = nums.size();

        // Sort the array so that the median can be used
        // as the optimal target for every subarray.
        sort(nums.begin(), nums.end());

        // Build prefix sum array.
        // prefix[i] = sum of nums[0 ... i].
        vector<long long> prefix(n, 0);

        prefix[0] = nums[0];

        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }

        int ans = 1;

        // Try every possible subarray [i ... j].
        for (int i = 0; i < n; i++) {

            for (int j = i; j < n; j++) {

                // Middle index gives the median.
                int mid = (i + j) / 2;

                long long target = nums[mid];

                // Calculate operations required for left half.
                long long leftSum =
                    prefix[mid] -
                    (i > 0 ? prefix[i - 1] : 0);

                long long leftOperations =
                    target * (mid - i + 1) - leftSum;

                // Calculate operations required for right half.
                long long rightSum =
                    prefix[j] - prefix[mid];

                long long rightOperations =
                    rightSum - target * (j - mid);

                // Total operations needed to make the
                // complete subarray equal to its median.
                long long operations =
                    leftOperations + rightOperations;

                // Update answer if we can afford the operations.
                if (operations <= k) {
                    ans = max(ans, j - i + 1);
                }
            }
        }

        return ans;
    }
};


class Solution {
    typedef long long ll;

    // Checks whether we can make at least 'len' elements equal
    // using at most K operations.
    bool IsPossible(
        int len,
        const vector<int>& nums,
        const vector<ll>& prefix,
        const ll K,
        int n
    ) {

        // No valid window of length zero.
        if (len == 0) {
            return false;
        }

        // Initialize the first window [i ... j].
        int i = 0;
        int j = len - 1;

        // Check every window of the given length.
        while (j < n) {

            // Find the median index of the current window.
            int target_idx = (i + j) / 2;

            // The median is the optimal target value.
            ll target = nums[target_idx];

            // Operations needed to make the left half
            // equal to the median.
            ll operations_left = 0;

            // Operations needed to make the right half
            // equal to the median.
            ll operations_right = 0;

            // Calculate operations for the left half.
            if (target_idx == 0) {
                operations_left = 0;
            }
            else {
                // Sum of elements in the left portion.
                ll leftSum =
                    prefix[target_idx - 1] -
                    (i > 0 ? prefix[i - 1] : 0);

                // Every element on the left must be increased
                // to become equal to the median.
                operations_left =
                    (target_idx - i) * target - leftSum;
            }

            // Sum of elements in the right portion.
            ll rightSum =
                prefix[j] - prefix[target_idx];

            // Every element on the right must be decreased
            // to become equal to the median.
            operations_right =
                rightSum - (j - target_idx) * target;

            // Check whether the current window can be
            // converted into equal elements within budget K.
            if (operations_left + operations_right <= K) {
                return true;
            }

            // Move the window one position to the right.
            i++;
            j++;
        }

        // No window of this length is feasible.
        return false;
    }

public:
    int maxFrequencyScore(vector<int>& nums, long long k) {

        int n = nums.size();

        // Sort the array to make median-based calculations possible.
        sort(nums.begin(), nums.end());

        // Build prefix sums.
        // prefix[i] = sum of nums[0 ... i].
        vector<ll> prefix(n, 0);

        prefix[0] = nums[0];

        for (int i = 1; i < n; i++) {
            prefix[i] = prefix[i - 1] + nums[i];
        }

        // Binary search for the maximum feasible window length.
        int min_score = 1;
        int max_score = n;

        // At least one element can always remain unchanged.
        int result_score = 1;

        while (min_score <= max_score) {

            // Try the middle window length.
            int mid = min_score + (max_score - min_score) / 2;

            // Check whether a window of length mid is possible.
            if (IsPossible(mid, nums, prefix, k, n)) {

                // This length is possible.
                // Try to find a larger length.
                result_score = mid;
                min_score = mid + 1;
            }
            else {

                // This length is not possible.
                // Try smaller window lengths.
                max_score = mid - 1;
            }
        }

        return result_score;
    }
};

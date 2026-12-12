
class Solution {
public:
    long long maxProduct(vector<int>& nums) {

        int n = nums.size();

        // Step 1: Convert every element into its absolute value.
        for (int i = 0; i < n; i++) {
            if (nums[i] < 0) {
                nums[i] = -nums[i];
            }
        }

        // Step 2: Sort the array in ascending order.
        // The two largest elements will be at the last two positions.
        sort(nums.begin(), nums.end());

        // Step 3: Multiply the two largest absolute values
        // and multiply the result by 10^5.
        long long ans = 1LL * nums[n - 1] * nums[n - 2] * 100000;

        return ans;
    }
};


class Solution {
public:
    long long maxProduct(vector<int>& nums) {

        // Stores the largest and second-largest absolute values.
        long long firstMax = 0;
        long long secondMax = 0;

        // Traverse the array only once.
        for (int i = 0; i < nums.size(); i++) {

            // Convert the current element into its absolute value.
            long long val = abs((long long)nums[i]);

            // Case 1: Current value is greater than the largest value.
            if (val > firstMax) {

                // Previous largest becomes the second largest.
                secondMax = firstMax;

                // Update the largest value.
                firstMax = val;
            }

            // Case 2: Current value is not the largest,
            // but it can be the second largest.
            else if (val > secondMax) {

                // Update the second-largest value.
                secondMax = val;
            }
        }

        // Multiply the two largest absolute values by 10^5.
        return firstMax * secondMax * 100000;
    }
};

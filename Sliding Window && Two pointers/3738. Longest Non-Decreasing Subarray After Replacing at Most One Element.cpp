
class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        int prevSubarrayLen = 0;
        int i = 0;

        int result = 1;

        while(i < n) {

            // OPERATION 1: Find the current non-decreasing subarray.
            //
            // Example:
            // nums = [1, 2, 5, 3, 4, 7]
            //
            // Starting from i = 0:
            // j moves from index 0 -> 1 -> 2
            //
            // Current subarray = [1, 2, 5]
            // It stops because 5 > 3.

            int j = i;

            while(j+1 < n && nums[j] <= nums[j+1]) {
                j++;
            }

            // Calculate the length of the current subarray.
            //
            // Example:
            // [1, 2, 5]
            // i = 0, j = 2
            // len = 2 - 0 + 1 = 3

            int len = j-i+1;


            // CASE 1: Increase the current subarray length by 1.
            //
            // We can delete one element from the array.
            //
            // Example:
            // [1, 2, 5, 3, 4, 7]
            //
            // Delete 3:
            // [1, 2, 5, 4, 7]  (not valid)
            //
            // Instead, consider extending the current segment
            // by one position as an upper bound.
            //
            // Maximum possible length = len + 1.
            // But the answer cannot exceed n.

            result = max(result, min(len+1, n));


            // CASE 2: Try merging the previous and current subarrays.
            //
            // Example:
            // [1, 2, 5] [3, 4, 7]
            //
            // Previous subarray = [1, 2, 5]
            // Current subarray  = [3, 4, 7]
            //
            // We check whether deleting one element
            // can connect these two subarrays.

            if(i >= 2) {

                // CONDITION 1: Delete the last element
                // of the previous subarray.
                //
                // Example:
                // [1, 2, 5] [3, 4, 7]
                //
                // Delete 5:
                // [1, 2] [3, 4, 7]
                //
                // Check:
                // nums[i-2] <= nums[i]
                //
                // 2 <= 3 -> TRUE
                //
                // Therefore, both subarrays can be merged.

                bool changeLeft = (nums[i-2] <= nums[i]);


                // CONDITION 2: Delete the first element
                // of the current subarray.
                //
                // Example:
                // [1, 2, 5] [3, 4, 7]
                //
                // Delete 3:
                // [1, 2, 5] [4, 7]
                //
                // Check:
                // nums[i-1] <= nums[i+1]
                //
                // 5 <= 4 -> FALSE
                //
                // Therefore, this deletion cannot connect
                // the two subarrays.

                bool changeCurr = (i+1 < n) &&
                                  (nums[i-1] <= nums[i+1]);


                // If either deletion makes the connection valid,
                // combine the lengths of both subarrays.
                //
                // Example:
                // Previous = [1, 2, 5], length = 3
                // Current  = [3, 4, 7], length = 3
                //
                // If a valid deletion connects them:
                // Resulting length = 3 + 3 = 6

                if(changeLeft || changeCurr) {

                    result = max(result,
                                 prevSubarrayLen + len);
                }
            }


            // OPERATION 3: Update the previous subarray length.
            //
            // Current subarray becomes the previous subarray
            // for the next iteration.
            //
            // Example:
            // After processing [1, 2, 5]:
            // prevSubarrayLen = 3

            prevSubarrayLen = len;


            // OPERATION 4: Move to the next subarray.
            //
            // j is currently at the last index of the
            // current non-decreasing subarray.
            //
            // Next subarray starts at j+1.

            i = j+1;
        }

        return result;

        /*
            TIME COMPLEXITY: O(n)

            - Each element is visited by the j pointer once.
            - The i pointer jumps directly to the next segment.
            - All other operations take O(1).

            SPACE COMPLEXITY: O(1)

            - Only a constant number of variables are used.
        */
    }
};

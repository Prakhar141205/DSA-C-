
class Solution {
public:
    int longestSubarray(vector<int>& nums) {

        int n = nums.size();

        // Length of the previous non-decreasing segment
        int prevSubarrayLen = 0;

        // Starting index of the current segment
        int i = 0;

        // At least one element can always be selected
        int result = 1;

        while(i < n) {

            // Start finding the current non-decreasing segment
            int j = i;

            // Extend j while the non-decreasing condition holds
            while(j + 1 < n && nums[j] <= nums[j + 1]) {
                j++;
            }

            // Length of the current non-decreasing segment
            int len = j - i + 1;

            // CASE 1: Increase the current segment by changing
            // at most one element.
            //
            // We can extend its length by 1, but the answer
            // cannot exceed the total array length.
            result = max(result, min(len + 1, n));


            // CASE 2: Try to merge the previous and current segments.
            //
            // We need at least one element before the previous
            // segment's last element to connect the two segments.
            if(i >= 2) {

                // Check whether changing nums[i-1] can connect
                // the previous segment to the current segment.
                //
                // nums[i-2] <= nums[i] ensures that the element
                // at i-1 can be replaced by a suitable value.
                bool changeLeft = (nums[i - 2] <= nums[i]);

                // Check whether changing nums[i] can connect
                // the previous segment to the current segment.
                //
                // nums[i-1] <= nums[i+1] ensures that the element
                // at i can be replaced by a suitable value.
                bool changeCurr = (i + 1 < n) &&
                                  (nums[i - 1] <= nums[i + 1]);

                // If either condition is satisfied, both segments
                // can be merged using one modification.
                if(changeLeft || changeCurr) {
                    result = max(result, prevSubarrayLen + len);
                }
            }

            // Save the current segment length for the next iteration
            prevSubarrayLen = len;

            // Move to the beginning of the next segment
            i = j + 1;
        }

        return result;
    }
};

/*
TIME COMPLEXITY DERIVATION:

Let n = number of elements in nums.

1. Outer while loop:
   The variable i jumps to j + 1 after every segment.
   Therefore, each segment is processed once.

2. Inner while loop:
   The variable j moves forward through the array.
   Across all iterations, j traverses each array position
   at most once.

3. Other operations:
   - Calculating segment length: O(1)
   - Checking changeLeft and changeCurr: O(1)
   - Updating result: O(1)

4. Overall Time Complexity:
   O(n) + O(n) = O(n)

SPACE COMPLEXITY:

Only a constant number of variables are used:
i, j, len, prevSubarrayLen, result, changeLeft, changeCurr.

No additional data structure is created.

Auxiliary Space Complexity: O(1)
*/

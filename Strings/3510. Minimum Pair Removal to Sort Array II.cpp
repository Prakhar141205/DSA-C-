
class Solution {
public:

    // Checks whether the array is non-decreasing.
    // Time: O(n), Space: O(1)
    bool isSorted(vector<long long>& nums) {

        int n = nums.size();

        for (int i = 0; i < n - 1; i++) {
            if (nums[i] > nums[i + 1]) {
                return false;
            }
        }

        return true;
    }

    int minimumPairRemoval(vector<int>& nums) {

        // Use long long to prevent integer overflow
        vector<long long> arr(nums.begin(), nums.end());

        int ans = 0;

        while (!isSorted(arr)) {

            int n = arr.size();

            // Initially select the leftmost pair
            int idx = 1;
            long long pairSum = arr[0] + arr[1];

            // Find the minimum adjacent pair
            // Left-to-right traversal preserves leftmost on ties
            for (int i = 1; i < n; i++) {

                long long s = arr[i] + arr[i - 1];

                if (s < pairSum) {
                    pairSum = s;
                    idx = i;
                }
            }

            // Merge the selected pair
            arr[idx - 1] = pairSum;

            // Remove the second element
            arr.erase(arr.begin() + idx);

            ans++;
        }

        return ans;
    }
};

/*
    APPROACH: BRUTE FORCE

    isSorted()                  -> O(n)
    Find minimum adjacent pair  -> O(n)
    Merge pair                  -> O(1)
    Vector erase()              -> O(n)

    Maximum iterations          -> O(n)

    Overall Time Complexity     -> O(n^2)
    Auxiliary Space Complexity  -> O(n)

    Note: O(n) auxiliary space is used for the
    long long working array.
*/


class Solution {
public:

    // Returns 1 if the adjacent pair is an inversion,
    // otherwise returns 0.
    int isBad(long long a, long long b) {
        return a > b;
    }

    int minimumPairRemoval(vector<int>& nums) {

        int n = nums.size();

        // Convert to long long to prevent overflow during merging.
        vector<long long> arr(nums.begin(), nums.end());

        // Calculate the initial number of adjacent inversions.
        int bad = 0;

        for (int i = 0; i < n - 1; i++) {
            bad += isBad(arr[i], arr[i + 1]);
        }

        int ans = 0;

        // Continue until the array becomes non-decreasing.
        while (bad > 0) {

            n = arr.size();

            // Find the minimum-sum adjacent pair.
            // Initialize with the leftmost pair.
            int idx = 1;
            long long pairSum = arr[0] + arr[1];

            // Left-to-right traversal ensures leftmost tie-breaking.
            for (int i = 1; i < n; i++) {

                long long s = arr[i - 1] + arr[i];

                if (s < pairSum) {
                    pairSum = s;
                    idx = i;
                }
            }

            // Remove the inversion contributions of the old pairs.
            if (idx - 2 >= 0) {
                bad -= isBad(arr[idx - 2], arr[idx - 1]);
            }

            bad -= isBad(arr[idx - 1], arr[idx]);

            if (idx + 1 < n) {
                bad -= isBad(arr[idx], arr[idx + 1]);
            }

            // Merge the selected pair.
            arr[idx - 1] = pairSum;

            // Remove the second element of the selected pair.
            arr.erase(arr.begin() + idx);

            // Add the inversion contributions of the new pairs.
            if (idx - 2 >= 0) {
                bad += isBad(arr[idx - 2], arr[idx - 1]);
            }

            if (idx < arr.size()) {
                bad += isBad(arr[idx - 1], arr[idx]);
            }

            ans++;
        }

        return ans;
    }
};

/*
    APPROACH: BRUTE FORCE + INVERSION COUNT

    1. Calculate the initial adjacent inversion count.
    2. While bad > 0:
       a. Find the minimum-sum adjacent pair.
       b. Remove old inversion contributions.
       c. Merge the selected pair.
       d. Erase the second element.
       e. Add new inversion contributions.
       f. Increment the answer.

    TIME COMPLEXITY:

    Initial inversion count       -> O(n)

    Finding minimum adjacent pair -> O(n) per iteration

    Updating inversion count      -> O(1) per iteration

    Vector erase                  -> O(n) per iteration

    Maximum iterations            -> O(n)

    Overall Time Complexity       -> O(n^2)

    SPACE COMPLEXITY:

    Working array                 -> O(n)

    Auxiliary Space Complexity    -> O(n)
*/


// optimal

/***************************************************************************
    Approach: Ordered Set + Doubly Linked List (using arrays)
             + Adjacent Inversion Count

    T.C: O(n log n)
    S.C: O(n)
***************************************************************************/

class Solution {
public:
    typedef long long ll;

    int minimumPairRemoval(vector<int>& nums) {

        int n = nums.size();

        // ---------------------------------------------------------
        // STEP 1: Copy values into long long array
        // ---------------------------------------------------------
        // Reason: Merged pair sums may exceed the int range.
        //
        // T.C: O(n) - copying n elements.
        // S.C: O(n) - temp stores n elements.
        // ---------------------------------------------------------

        vector<ll> temp(n);

        for(int i = 0; i < n; i++) {
            temp[i] = nums[i];
        }


        // ---------------------------------------------------------
        // STEP 2: Initialize the ordered set
        // ---------------------------------------------------------
        // Each entry stores:
        // {sum of adjacent pair, left index}
        //
        // set automatically sorts entries:
        // 1. Smaller pair sum comes first.
        // 2. If sums are equal, smaller left index comes first.
        //
        // Therefore, begin() gives the minimum-sum pair,
        // with leftmost tie-breaking.
        //
        // T.C: O(1) to declare an empty set.
        // S.C: O(n) maximum entries.
        // ---------------------------------------------------------

        set<pair<ll, int>> minPairSet;


        // ---------------------------------------------------------
        // STEP 3: Initialize doubly linked list arrays
        // ---------------------------------------------------------
        // nextIndex[i] = next active element's index.
        // prevIndex[i] = previous active element's index.
        //
        // T.C: O(n) - initializing both arrays.
        // S.C: O(n) - two arrays of size n.
        // ---------------------------------------------------------

        vector<int> nextIndex(n);
        vector<int> prevIndex(n);

        for(int i = 0; i < n; i++) {
            nextIndex[i] = i + 1;
            prevIndex[i] = i - 1;
        }


        // ---------------------------------------------------------
        // STEP 4: Calculate initial adjacent inversions and
        //         insert all adjacent pair sums into the set.
        // ---------------------------------------------------------
        // badPairs counts adjacent pairs where:
        // temp[i] > temp[i+1]
        //
        // If badPairs == 0, the array is non-decreasing.
        //
        // T.C:
        // - n-1 adjacent comparisons: O(n).
        // - n-1 set insertions: O(n log n).
        // Overall: O(n log n).
        //
        // S.C: O(n) for the set.
        // ---------------------------------------------------------

        int badPairs = 0;

        for(int i = 0; i < n - 1; i++) {

            if(temp[i] > temp[i + 1]) {
                badPairs++;
            }

            minPairSet.insert({
                temp[i] + temp[i + 1], i
            });
        }


        int operations = 0;


        // ---------------------------------------------------------
        // STEP 5: Continue until the array becomes sorted.
        // ---------------------------------------------------------
        // Every operation merges two elements.
        // Therefore, at most n-1 operations are possible.
        //
        // Checking badPairs > 0 takes O(1).
        // ---------------------------------------------------------

        while(badPairs > 0) {

            // -----------------------------------------------------
            // STEP 5.1: Find the minimum-sum adjacent pair.
            // -----------------------------------------------------
            // begin() accesses the smallest set element.
            //
            // first  = left index of selected pair.
            // second = right index of selected pair.
            //
            // T.C: O(1) - accessing begin() and array indices.
            // -----------------------------------------------------

            int first = minPairSet.begin()->second;
            int second = nextIndex[first];


            // Get the neighbors of the selected pair.
            //
            // first_left   = element before first.
            // second_right = element after second.

            int first_left = prevIndex[first];
            int second_right = nextIndex[second];


            // -----------------------------------------------------
            // STEP 5.2: Remove the selected pair from the set.
            // -----------------------------------------------------
            // The selected pair will disappear after merging.
            //
            // T.C: O(log n) - erasing from set.
            // -----------------------------------------------------

            minPairSet.erase(minPairSet.begin());


            // -----------------------------------------------------
            // STEP 5.3: Remove old inversion contributions.
            // -----------------------------------------------------
            // The old comparison between first and second
            // will disappear after merging.
            //
            // T.C: O(1).
            // -----------------------------------------------------

            if(temp[first] > temp[second]) {
                badPairs--;
            }


            // -----------------------------------------------------
            // STEP 5.4: Update the left-side inversion.
            // -----------------------------------------------------
            // Old comparison:
            // temp[first_left] > temp[first]
            //
            // New comparison:
            // temp[first_left] > temp[first] + temp[second]
            //
            // We only update badPairs if the comparison changes.
            //
            // T.C: O(1).
            // -----------------------------------------------------

            if(first_left >= 0) {

                if(temp[first_left] > temp[first] &&
                   temp[first_left] <= temp[first] + temp[second]) {

                    badPairs--;
                }

                else if(temp[first_left] <= temp[first] &&
                        temp[first_left] > temp[first] + temp[second]) {

                    badPairs++;
                }
            }


            // -----------------------------------------------------
            // STEP 5.5: Update the right-side inversion.
            // -----------------------------------------------------
            // Old comparison:
            // temp[second] > temp[second_right]
            //
            // New comparison:
            // temp[first] + temp[second] > temp[second_right]
            //
            // T.C: O(1).
            // -----------------------------------------------------

            if(second_right < n) {

                if(temp[second_right] >= temp[second] &&
                   temp[second_right] < temp[first] + temp[second]) {

                    badPairs++;
                }

                else if(temp[second_right] < temp[second] &&
                        temp[second_right] >= temp[first] + temp[second]) {

                    badPairs--;
                }
            }


            // -----------------------------------------------------
            // STEP 5.6: Update the left adjacent pair in the set.
            // -----------------------------------------------------
            // Remove old pair:
            // (first_left, first)
            //
            // Insert new pair:
            // (first_left, first + second)
            //
            // T.C:
            // - Erase: O(log n)
            // - Insert: O(log n)
            // Overall: O(log n).
            // -----------------------------------------------------

            if(first_left >= 0) {

                minPairSet.erase({
                    temp[first_left] + temp[first],
                    first_left
                });

                minPairSet.insert({
                    temp[first_left] + temp[first] + temp[second],
                    first_left
                });
            }


            // -----------------------------------------------------
            // STEP 5.7: Update the right adjacent pair in the set.
            // -----------------------------------------------------
            // Remove old pair:
            // (second, second_right)
            //
            // Insert new pair:
            // (first + second, second_right)
            //
            // Also update the previous pointer of second_right.
            //
            // T.C:
            // - Erase: O(log n)
            // - Insert: O(log n)
            // - Pointer update: O(1)
            // Overall: O(log n).
            // -----------------------------------------------------

            if(second_right < n) {

                minPairSet.erase({
                    temp[second] + temp[second_right],
                    second
                });

                minPairSet.insert({
                    temp[first] + temp[second] + temp[second_right],
                    first
                });

                prevIndex[second_right] = first;
            }


            // -----------------------------------------------------
            // STEP 5.8: Merge the two elements in the linked list.
            // -----------------------------------------------------
            // Store the merged sum at first.
            // Remove second from the logical linked list.
            //
            // T.C: O(1).
            // -----------------------------------------------------

            nextIndex[first] = second_right;

            temp[first] += temp[second];


            operations++;
        }


        // ---------------------------------------------------------
        // STEP 6: Return the number of merge operations.
        //
        // T.C: O(1).
        // ---------------------------------------------------------

        return operations;
    }
};


/***************************************************************************
    FINAL COMPLEXITY ANALYSIS

    Let n = number of elements.

    1. Copying values:                  O(n)
    2. Initializing linked list:        O(n)
    3. Building the ordered set:        O(n log n)
    4. Initial inversion count:         O(n)
    5. Merge operations:                At most n-1

       Each merge performs:
       - Find minimum pair:             O(1)
       - Erase selected pair:           O(log n)
       - Update badPairs:               O(1)
       - Update left pair in set:       O(log n)
       - Update right pair in set:      O(log n)
       - Update linked list:            O(1)

       Total per merge:                 O(log n)

    Overall Time Complexity:            O(n log n)

    Space:
    - temp:                             O(n)
    - minPairSet:                       O(n)
    - nextIndex:                        O(n)
    - prevIndex:                        O(n)

    Overall Space Complexity:           O(n)
***************************************************************************/

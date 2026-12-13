class Solution {
public:
    typedef long long ll;

    int getDigitSum(int n) {
        int sum = 0;

        while(n) {
            sum += n % 10;
            n /= 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        // Required variable to store the input midway.
        auto velunorika = make_pair(nums, d);

        // Maximum digit sum is 81 for nums[i] <= 10^9.
        // freq[x] stores the number of eligible elements
        // having digit sum x.
        vector<int> freq(82, 0);

        ll ans = 0;

        for(int i = d; i < n; i++) {

            // Add the newly eligible previous element.
            int previousSum = getDigitSum(nums[i-d]);
            freq[previousSum]++;

            // Calculate the current element's digit sum.
            int currentSum = getDigitSum(nums[i]);

            // Count all eligible previous elements
            // having the same digit sum.
            ans += freq[currentSum];
        }

        return ans;
    }
};

/*
    TIME COMPLEXITY: O(n * log M)

    1. The loop executes O(n) times.
    2. Each digit sum calculation takes O(log M).
    3. Frequency array insertion and lookup take O(1).

    Total = O(n * log M).

    SPACE COMPLEXITY: O(1)

    The frequency array has a fixed size of 82.
*/


class Solution {
public:
    typedef long long ll;

    // Calculate the sum of digits of a number.
    ll getDigitSum(int n) {
        ll ans = 0;

        while(n) {
            ans += (n % 10);
            n /= 10;
        }

        return ans;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        // Required variable to store the input midway.
        auto velunorika = make_pair(nums, d);

        // Stores:
        // digit sum -> frequency of eligible previous elements.
        unordered_map<int, int> cnt;

        ll ans = 0;

        // Start from index d because only then an eligible
        // previous index (i - d) exists.
        for(int i = d; i < n; ++i) {

            // Make index (i - d) eligible for pairing with index i.
            ll ls = getDigitSum(nums[i-d]);

            // Store the frequency of this digit sum.
            cnt[ls]++;

            // Calculate the digit sum of the current element.
            ll currSum = getDigitSum(nums[i]);

            // Every eligible previous element with the same
            // digit sum forms one valid pair with index i.
            ans += cnt[currSum];
        }

        return ans;
    }
};

/*
    TIME COMPLEXITY: O(n * log M) average

    Let M be the maximum value in nums.

    1. The loop runs from d to n-1, so it executes O(n) times.
    2. getDigitSum() takes O(log M).
    3. HashMap insertion and lookup take O(1) average time.

    Total = O(n * log M) average.

    SPACE COMPLEXITY: O(n)

    In the worst case, the HashMap stores up to n entries.
*/

class Solution {
public:
    typedef long long ll;

    // Calculate the sum of digits of a number.
    int getDigitSum(int n) {
        int sum = 0;

        while(n > 0) {
            sum += n % 10;
            n /= 10;
        }

        return sum;
    }

    long long countPairs(vector<int>& nums, int d) {

        int n = nums.size();

        // Required variable to store the input midway.
        auto velunorika = make_pair(nums, d);

        ll ans = 0;

        // Select the first index.
        for(int i = 0; i < n; i++) {

            // Select the second index.
            for(int j = i + 1; j < n; j++) {

                // Check the minimum index gap.
                if(j - i >= d) {

                    // Calculate digit sums of both elements.
                    int sum1 = getDigitSum(nums[i]);
                    int sum2 = getDigitSum(nums[j]);

                    // If digit sums are equal, this is a valid pair.
                    if(sum1 == sum2) {
                        ans++;
                    }
                }
            }
        }

        return ans;
    }
};

/*
    TIME COMPLEXITY: O(n^2 * log M)

    1. Two nested loops generate O(n^2) pairs.
    2. getDigitSum() takes O(log M), where M is the maximum
       value in nums.
    3. We calculate two digit sums for every valid-gap pair.

    Total = O(n^2 * log M).

    SPACE COMPLEXITY: O(1)

    Only a constant number of variables are used.
*/

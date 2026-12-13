
class Solution {
public:
    int longestGoodSubsequence(vector<int>& nums) {

        // Get the total number of elements.
        int n = nums.size();

        // The smallest prime gap is 2.
        // Therefore, we can select indices 0, 2, 4, 6, ...
        // The number of such indices is (n + 1) / 2.
        return (n + 1) / 2;
    }
};

/*
    TIME COMPLEXITY: O(1)

    - We only calculate the size of the array.
    - We perform one arithmetic operation.
    - No loops, recursion, or traversal are required.

    SPACE COMPLEXITY: O(1)

    - Only one integer variable is used.
    - No additional data structure is required.
*/



class Solution {
public:

    // Function to check whether a number is prime.
    bool isPrime(int n) {

        // Numbers less than 2 are not prime.
        if(n < 2) return false;

        // 2 is the smallest prime number.
        if(n == 2) return true;

        // Check whether any number from 2 to sqrt(n)
        // divides n completely.
        for(int i = 2; i * i <= n; i++) {

            // If divisible, n is not prime.
            if(n % i == 0) return false;
        }

        // No divisor found, so n is prime.
        return true;
    }

    int longestGoodSubsequence(vector<int>& nums) {

        // Get the size of the array.
        int n = nums.size();

        // A single element is always a good subsequence.
        int ans = 1;

        // Initially, select the element at index 0.
        int currIdx = 0;

        // Check every next index.
        for(int i = 1; i < n; i++) {

            // Check whether the difference between
            // the current index and last selected index is prime.
            if(isPrime(i - currIdx)) {

                // If the difference is prime,
                // include this element in the subsequence.
                ans++;

                // Update the last selected index.
                currIdx = i;
            }
        }

        // Return the length of the greedy subsequence.
        return ans;
    }
};

/*
    TIME COMPLEXITY:

    Let n = nums.size().

    1. The for loop runs O(n) times.

    2. In every iteration, isPrime() checks divisibility
       up to sqrt(n) in the worst case.

    Therefore:
       O(n * sqrt(n))

    SPACE COMPLEXITY: O(1)

    Only a constant number of variables are used.
    No extra data structures are created.
*/


class Solution {
public:
    int bulbSwitch(int n) {

        // Initially, all bulbs are OFF.
        // O(n) time and O(n) space.
        vector<bool> bulbs(n, false);

        // Perform all n rounds.
        // Outer loop: O(n)
        for (int i = 1; i <= n; i++) {

            // Toggle every i-th bulb.
            // Inner loop: O(n/i)
            for (int j = i; j <= n; j += i) {

                // Toggle the bulb.
                // true becomes false, false becomes true.
                bulbs[j - 1] = !bulbs[j - 1];
            }
        }

        int count = 0;

        // Count bulbs that are ON.
        // O(n) time.
        for (int i = 0; i < n; i++) {
            if (bulbs[i]) {
                count++;
            }
        }

        return count;
    }
};



class Solution {
public:
    int bulbSwitch(int n) {

        int ans = 0;

        // Check every bulb from 1 to n.
        // Outer loop: O(n)
        for (int i = 1; i <= n; i++) {

            int divisors = 0;

            // Count divisors of i.
            // Only check up to sqrt(i).
            // Inner loop: O(sqrt(i))
            for (int j = 1; j * j <= i; j++) {

                // If j divides i, we found a divisor.
                if (i % j == 0) {

                    // j is one divisor.
                    divisors++;

                    // i/j is its paired divisor.
                    // Avoid counting the square root twice.
                    if (j != i / j) {
                        divisors++;
                    }
                }
            }

            // Odd number of divisors means
            // this bulb will be ON.
            if (divisors % 2 == 1) {
                ans++;
            }
        }

        return ans;
    }
};


class Solution {
public:
    int bulbSwitch(int n) {

        // A bulb remains ON only if its position
        // is a perfect square.

        // Calculate the square root of n.
        // sqrt() takes O(1) time.
        int ans = sqrt(n);

        // Return the number of perfect squares
        // between 1 and n.
        return ans;
    }
};



class Solution {
public:
    int bulbSwitch(int n) {

        // Get an initial square-root estimate.
        long long ans = sqrtl(n);

        // Correct the estimate if necessary.
        while ((ans + 1) * (ans + 1) <= n) {
            ans++;
        }

        while (ans * ans > n) {
            ans--;
        }

        return (int)ans;
    }
};

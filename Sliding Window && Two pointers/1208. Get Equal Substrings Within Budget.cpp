class Solution {
public:
    int equalSubstring(string s, string t, int maxCost) {
        int n = s.length();

        // Left pointer of the sliding window.
        int l = 0;

        // Stores the maximum valid substring length found so far.
        int ans = 0;

        // Stores the total conversion cost of the current window.
        int cost = 0;

        // Expand the sliding window by moving the right pointer.
        for (int r = 0; r < n; r++) {

            // Add the cost of converting s[r] into t[r].
            // The cost is the absolute difference between their ASCII values.
            cost += abs(t[r] - s[r]);

            // If the current window exceeds the allowed cost,
            // shrink it from the left until it becomes valid.
            while (l < r && cost > maxCost) {

                // Remove the conversion cost of the character
                // at the left pointer from the current window.
                cost -= abs(s[l] - t[l]);

                // Move the left pointer forward to reduce window cost.
                l++;
            }

            // If the current window is within the allowed cost,
            // update the maximum valid substring length.
            if (cost <= maxCost) {
                ans = max(ans, r - l + 1);
            }
        }

        // Return the maximum substring length that can be converted
        // within the given maximum cost.
        return ans;
    }
};
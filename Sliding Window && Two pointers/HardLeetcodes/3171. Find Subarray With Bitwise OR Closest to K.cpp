
class Solution {
public:
    int minimumDifference(vector<int>& nums, int k) {
        int n = nums.size();

        // Stores the minimum difference found so far.
        int ans = INT_MAX;

        // Consider every possible starting index.
        for (int i = 0; i < n; i++) {

            // Initialize AND with the first element.
            int currAnd = nums[i];

            // Extend the subarray from index i to j.
            for (int j = i; j < n; j++) {

                // Update the bitwise AND of the current subarray.
                currAnd &= nums[j];

                // Calculate the absolute difference from k.
                ans = min(ans, abs(currAnd - k));

                // If exact match is found, the minimum is 0.
                if (ans == 0) {
                    return 0;
                }
            }
        }

        return ans;
    }
};


class Solution {
public:
    int minimumDifference(vector<int>& nums, int k) {

        // Stores distinct AND values of subarrays
        // ending at the previous index.
        unordered_set<int> prev;

        int ans = INT_MAX;

        for (int x : nums) {

            // Stores AND values of subarrays
            // ending at the current index.
            unordered_set<int> curr;

            // A subarray containing only the current element.
            curr.insert(x);

            // Extend every previous subarray by the current element.
            for (int val : prev) {
                curr.insert(val & x);
            }

            // Check the difference for every distinct AND value.
            for (int val : curr) {
                ans = min(ans, abs(val - k));

                if (ans == 0) {
                    return 0;
                }
            }

            // Current subarrays become previous subarrays
            // for the next iteration.
            prev = curr;
        }

        return ans;
    }
};


class Solution {
public:
    vector<vector<int>> st;
    vector<int> lg;

    // Builds a Sparse Table for range bitwise AND queries.
    void build(vector<int>& nums) {
        int n = nums.size();

        lg.resize(n + 1, 0);

        // Precompute logarithms.
        for (int i = 2; i <= n; i++) {
            lg[i] = lg[i / 2] + 1;
        }

        int LOG = lg[n] + 1;

        st.assign(LOG, vector<int>(n));

        // Level 0 contains the original array.
        for (int i = 0; i < n; i++) {
            st[0][i] = nums[i];
        }

        // Build higher levels of the Sparse Table.
        for (int j = 1; j < LOG; j++) {
            for (int i = 0; i + (1 << j) <= n; i++) {
                st[j][i] = st[j - 1][i] &
                           st[j - 1][i + (1 << (j - 1))];
            }
        }
    }

    // Returns bitwise AND of nums[l...r].
    int query(int l, int r) {
        int len = r - l + 1;
        int j = lg[len];

        return st[j][l] & st[j][r - (1 << j) + 1];
    }

    int minimumDifference(vector<int>& nums, int k) {
        int n = nums.size();

        build(nums);

        int ans = INT_MAX;

        // Fix the starting index.
        for (int i = 0; i < n; i++) {

            // Find the first ending index where AND <= k.
            int l = i, r = n - 1;
            int pos = n;

            while (l <= r) {
                int mid = l + (r - l) / 2;

                if (query(i, mid) <= k) {
                    pos = mid;
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }

            // Check the first position where AND <= k.
            if (pos < n) {
                ans = min(ans, abs(query(i, pos) - k));
            }

            // Check the position immediately before the crossing.
            if (pos > i) {
                ans = min(ans, abs(query(i, pos - 1) - k));
            }

            if (ans == 0) {
                return 0;
            }
        }

        return ans;
    }
};
class Solution {
public:
    void updateFreq(int ops, int val, vector<int>& freqBits) {
        int i = 0;

        while (val > 0) {
            if (val & 1) {
                freqBits[i] += ops;
            }

            val >>= 1;
            i++;
        }
    }

    int minimumDifference(vector<int>& nums, int k) {
        vector<int> freqBits(32, 0);

        int n = nums.size();
        int i = 0, j = 0;

        int result = INT_MAX;

        while (j < n) {

            updateFreq(1, nums[j], freqBits);

            int windowOR = 0;

            for (int b = 0; b < 32; b++) {
                if (freqBits[b] > 0) {
                    windowOR |= (1 << b);
                }
            }

            result = min(result, abs(k - windowOR));

            while (i <= j && windowOR > k) {

                updateFreq(-1, nums[i], freqBits);
                i++;

                windowOR = 0;

                for (int b = 0; b < 32; b++) {
                    if (freqBits[b] > 0) {
                        windowOR |= (1 << b);
                    }
                }

                // Do not consider an empty window
                if (i <= j) {
                    result = min(result, abs(k - windowOR));
                }
            }

            j++;
        }

        return result;
    }
};


class Solution {
public:
    int ans = INT_MAX;

    // Check whether every hamster has at least one adjacent bucket.
    bool isValid(string &s) {
        int n = s.size();

        for (int i = 0; i < n; i++) {
            if (s[i] == 'H') {
                bool left = (i > 0 && s[i - 1] == 'B');
                bool right = (i + 1 < n && s[i + 1] == 'B');

                // This hamster is not fed.
                if (!left && !right) return false;
            }
        }

        return true;
    }

    void solve(string &s, int idx, int buckets) {
        // Pruning: we cannot improve the current answer.
        if (buckets >= ans) return;

        // All positions have been considered.
        if (idx == s.size()) {
            if (isValid(s)) {
                ans = min(ans, buckets);
            }
            return;
        }

        // We can only place a bucket at an empty position.
        if (s[idx] == '.') {

            // Choice 1: Place a bucket.
            s[idx] = 'B';
            solve(s, idx + 1, buckets + 1);

            // Backtrack: restore the original position.
            s[idx] = '.';

            // Choice 2: Do not place a bucket.
            solve(s, idx + 1, buckets);
        }
        else {
            // Current position contains a hamster.
            solve(s, idx + 1, buckets);
        }
    }

    int minimumBuckets(string hamsters) {
        ans = INT_MAX;

        solve(hamsters, 0, 0);

        return ans == INT_MAX ? -1 : ans;
    }
};

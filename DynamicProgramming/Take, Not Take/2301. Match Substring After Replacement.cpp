
class Solution {
public:

    // Checks whether sub[j...] can match s[i...]
    bool solve(
        unordered_map<char, unordered_set<char>>& mp,
        string& s,
        string& sub,
        int i,
        int j
    ) {

        // All characters of sub have been matched
        if (j == sub.length()) {
            return true;
        }

        // Reached the end of s before matching sub
        if (i == s.length()) {
            return false;
        }

        // Direct match or an allowed replacement
        if (s[i] == sub[j] || mp[sub[j]].count(s[i])) {
            return solve(mp, s, sub, i + 1, j + 1);
        }

        // Neither direct match nor replacement is possible
        return false;
    }

    bool matchReplacement(
        string s,
        string sub,
        vector<vector<char>>& mappings
    ) {

        int n = s.length();
        int k = sub.length();

        // If sub is longer than s, matching is impossible
        if (k > n) {
            return false;
        }

        // Store all allowed replacements
        unordered_map<char, unordered_set<char>> mp;

        for (auto& v : mappings) {
            mp[v[0]].insert(v[1]);
        }

        // Try every possible starting position in s
        for (int i = 0; i <= n - k; i++) {

            if (solve(mp, s, sub, i, 0)) {
                return true;
            }
        }

        return false;
    }
};

/*
Time Complexity:
O(m + (n - k + 1) * k) average

Space Complexity:
O(m + k)

n = length of s
k = length of sub
m = number of mappings

m: Replacement mapping storage
k: Recursion stack
*/

// iterativce 
class Solution {
public:

    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {

        int n = s.length();
        int k = sub.length();

        // If sub is longer than s, matching is impossible
        if (k > n) {
            return false;
        }

        // Store all allowed character replacements
        // mp[x] contains all characters that x can be replaced with
        unordered_map<char, unordered_set<char>> mp;

        for (auto v : mappings) {
            mp[v[0]].insert(v[1]);
        }

        // Try every possible starting position in s
        for (int i = 0; i <= n - k; i++) {

            bool found = true;

            // Check whether sub matches the substring of s
            // starting at index i
            for (int j = 0; j < k; j++) {

                char c1 = sub[j];   // Character from sub
                char c2 = s[i + j]; // Corresponding character from s

                // Characters must either:
                // 1. Be equal, OR
                // 2. Have an allowed replacement mapping
                if (c1 != c2 && !mp[c1].count(c2)) {
                    found = false;
                    break;
                }
            }

            // If every character matched, return true
            if (found) {
                return true;
            }
        }

        // No matching substring was found
        return false;
    }
};

/*
Time Complexity:
O(m + (n - k + 1) * k) average

Space Complexity:
O(m)

where:
n = length of s
k = length of sub
m = number of mappings

m: Stores the replacement mappings.
*/

class Solution {
public:

    bool solve(string& s, unordered_set<string>& st) {

        int n = s.length();

        // Try every possible prefix.
        // Number of iterations: O(K)

        for (int i = 0; i < n; i++) {

            // Extract prefix and suffix.
            // substr() takes O(K) time in the worst case.
            string prefix = s.substr(0, i + 1);
            string suffix = s.substr(i + 1);

            // Average-case hash lookup: O(K)
            if (st.count(prefix)) {

                // Check whether suffix itself is a dictionary word.
                // Average-case hash lookup: O(K)
                if (!suffix.empty() && st.count(suffix)) {
                    return true;
                }

                // Recursively check the remaining suffix.
                // In the worst case, this explores
                // all possible partitions of the string.
                if (!suffix.empty() && solve(suffix, st)) {
                    return true;
                }
            }
        }

        return false;
    }

    vector<string> findAllConcatenatedWordsInADict(
        vector<string>& words
    ) {

        int n = words.size();

        // Insert all words into the hash set.
        // Total insertion and hashing cost: O(S)
        unordered_set<string> st(begin(words), end(words));

        vector<string> ans;

        // Check each word independently.
        // Number of iterations: O(W)
        for (int i = 0; i < n; i++) {

            // Recursion can take exponential time.
            if (solve(words[i], st)) {
                ans.push_back(words[i]);
            }
        }

        return ans;
    }
};

class Solution {
public:

    // Stores whether a particular suffix can be formed.
    unordered_map<string, bool> mp;

    bool solve(string& s, unordered_set<string>& st) {

        int n = s.length();

        // If the suffix was already calculated,
        // return the stored result.
        // Average-case lookup and hashing: O(K)
        if (mp.find(s) != mp.end()) {
            return mp[s];
        }

        // Try every possible prefix.
        // Number of iterations: O(K)
        for (int i = 0; i < n; i++) {

            // Extract prefix and suffix.
            // Substring creation: O(K) worst case.
            string prefix = s.substr(0, i + 1);
            string suffix = s.substr(i + 1);

            // Check whether prefix exists in dictionary.
            // Average-case hash lookup: O(K)
            if (st.count(prefix)) {

                // If suffix itself is a dictionary word,
                // we have at least two dictionary words.
                // Average-case hash lookup: O(K)
                if (!suffix.empty() && st.count(suffix)) {
                    return mp[s] = true;
                }

                // Otherwise, recursively check suffix.
                // Each distinct suffix is fully processed once.
                if (!suffix.empty() && solve(suffix, st)) {
                    return mp[s] = true;
                }
            }
        }

        // Store false because no valid combination was found.
        // Average-case insertion and hashing: O(K)
        return mp[s] = false;
    }

    vector<string> findAllConcatenatedWordsInADict(
        vector<string>& words
    ) {

        int n = words.size();

        // Clear previous memoized results.
        // O(1) average bookkeeping; destruction can take
        // time proportional to the stored entries.
        mp.clear();

        vector<string> ans;

        // Build dictionary.
        // Total expected insertion and hashing: O(S)
        unordered_set<string> st(begin(words), end(words));

        // Process every word.
        // Number of iterations: O(W)
        for (int i = 0; i < n; i++) {

            // Check whether the word can be formed
            // using at least two dictionary words.
            if (solve(words[i], st)) {
                ans.push_back(words[i]);
            }
        }

        return ans;
    }
};

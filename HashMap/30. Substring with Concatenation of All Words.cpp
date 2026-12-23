class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {

        int n = s.size();
        int m = words.size();
        int len = words[0].size();

        int totalLen = m * len;

        // Store the required frequency of every word.
        unordered_map<string, int> wordmp;

        for (string word : words) {
            wordmp[word]++;
        }

        vector<int> ans;

        // Try every possible alignment.
        for (int offset = 0; offset < len; offset++) {

            // Frequency of words in the current window.
            unordered_map<string, int> currmp;

            int left = offset;
            int right = offset;

            // Number of words currently present in the window.
            int count = 0;

            // Move right in chunks of word length.
            while (right + len <= n) {

                // Extract the next word.
                string word = s.substr(right, len);

                // Move right pointer forward by one word.
                right += len;

                // Case 1: Word is not present in the required map.
                // Reset the current window.
                if (wordmp.find(word) == wordmp.end()) {

                    currmp.clear();
                    count = 0;
                    left = right;

                    continue;
                }

                // Add this word to the current window.
                currmp[word]++;
                count++;

                // Case 2: This word occurs more times
                // than its required frequency.
                while (currmp[word] > wordmp[word]) {

                    // Remove the leftmost word.
                    string leftWord = s.substr(left, len);

                    currmp[leftWord]--;
                    count--;

                    // Move left pointer by one word.
                    left += len;
                }

                // Case 3: We have exactly m valid words.
                if (count == m) {

                    // Store the starting index.
                    ans.push_back(left);

                    // Remove one word from the left
                    // to continue searching for overlapping windows.
                    string leftWord = s.substr(left, len);

                    currmp[leftWord]--;
                    count--;

                    left += len;
                }
            }
        }

        return ans;
    }
};

class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {

        int n = s.size();
        int m = words.size();
        int len = words[0].size();

        int totalLen = m * len;

        // Required frequency of each word.
        unordered_map<string, int> wordmp;

        for (const string& word : words) {
            wordmp[word]++;
        }

        vector<int> ans;

        // Try every possible starting position.
        for (int start = 0; start + totalLen <= n; start++) {

            unordered_map<string, int> currmp;

            // Extract exactly M words from this window.
            for (int k = 0; k < m; k++) {

                // Starting index of the current word.
                int pos = start + k * len;

                // Extract one word of length len.
                string word = s.substr(pos, len);

                // Count its frequency.
                currmp[word]++;
            }

            // Check whether all required words are present
            // with exactly the required frequencies.
            if (currmp == wordmp) {
                ans.push_back(start);
            }
        }

        return ans;
    }
};


class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {

        int n = s.length();
        int m = words.size();
        int len = words[0].length();

        // STEP 1: Store the frequency of every word.
        // Example: words = {"foo", "bar", "foo"}
        // wordmp = {"foo": 2, "bar": 1}

        unordered_map<string, int> wordmp;

        for (auto& word : words) {
            wordmp[word]++;
        }

        // TC: O(M * L) expected
        // M = number of words, L = length of each word.
        // SC: O(M) map entries (O(M * L) character storage).

        vector<int> ans;

        // Total length required for a valid substring.
        int totalLen = m * len;

        // STEP 2: Try every possible starting index.
        for (int j = 0; j <= n - totalLen; j++) {

            // Extract a window of exactly totalLen characters.
            string t = s.substr(j, totalLen);

            // Store the frequency of words in this window.
            unordered_map<string, int> currmp;

            // STEP 3: Divide the window into chunks of length len.
            for (int z = 0; z < totalLen; z += len) {

                string temp = "";

                // Extract one complete word.
                for (int q = 0; q < len; q++) {
                    temp += t[z + q];
                }

                // Count the frequency of this extracted word.
                currmp[temp]++;
            }

            // TC of chunk extraction and map construction:
            // O(M * L) expected, including string hashing.
            // SC: O(M) map entries, with O(M * L) character storage.

            // STEP 4: Compare the two frequency maps.
            if (wordmp == currmp) {
                ans.push_back(j);
            }

            // TC: O(M) expected for map comparison.
        }

        // Overall TC: O((N - M*L + 1) * M * L) expected.
        // Simplified: O(N * M * L).
        //
        // Auxiliary SC: O(M * L) for the window and maps.
        // Output space is excluded.

        return ans;
    }
};

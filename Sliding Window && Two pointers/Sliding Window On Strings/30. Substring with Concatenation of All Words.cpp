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

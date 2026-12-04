
class Solution {
public:

    // Function to count the number of positions
    // where two words have different characters.
    int getEdits(const string& query, const string& word) {

        int ans = 0;

        // Compare characters at corresponding positions.
        for (int i = 0; i < query.length(); i++) {

            // Increment count if characters are different.
            if (query[i] != word[i]) {
                ans++;
            }
        }

        return ans;
    }

    vector<string> twoEditWords(vector<string>& queries,
                                vector<string>& dictionary) {

        vector<string> ans;

        // Check every query word.
        for (const string& query : queries) {

            // Compare the current query with every dictionary word.
            for (const string& word : dictionary) {

                // Count the number of character differences.
                int edits = getEdits(query, word);

                // If at most two characters are different,
                // this query satisfies the condition.
                if (edits <= 2) {

                    // Add the query to the answer.
                    ans.push_back(query);

                    // No need to check other dictionary words
                    // for this query.
                    break;
                }
            }
        }

        return ans;
    }
};

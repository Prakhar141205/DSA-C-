
class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {

        unordered_set<string> wordSet(wordList.begin(), wordList.end());

        // If destination is not present, transformation is impossible.
        if (!wordSet.count(endWord)) {
            return 0;
        }

        // Two BFS frontiers.
        unordered_set<string> beginSet = {beginWord};
        unordered_set<string> endSet = {endWord};

        // Number of words in the transformation sequence.
        int steps = 1;

        while (!beginSet.empty() && !endSet.empty()) {

            // Always expand the smaller frontier.
            if (beginSet.size() > endSet.size()) {
                swap(beginSet, endSet);
            }

            unordered_set<string> nextSet;

            // Expand every word in the current frontier.
            for (string word : beginSet) {

                for (int i = 0; i < word.length(); i++) {

                    char original = word[i];

                    // Try replacing the current character.
                    for (char c = 'a'; c <= 'z'; c++) {

                        if (c == original) {
                            continue;
                        }

                        word[i] = c;

                        // The two BFS frontiers have met.
                        if (endSet.count(word)) {
                            return steps + 1;
                        }

                        // Check whether the generated word
                        // belongs to the dictionary.
                        if (wordSet.count(word)) {

                            nextSet.insert(word);

                            // Remove it to avoid revisiting.
                            wordSet.erase(word);
                        }
                    }

                    // Restore the original character.
                    word[i] = original;
                }
            }

            // Move to the next BFS level.
            beginSet = nextSet;

            steps++;
        }

        return 0;
    }
};



class Solution {
public:
    int ladderLength(string beginWord, string endWord,
                     vector<string>& wordList) {

        // Store all dictionary words in an unordered_set
        // for O(1) average lookup.
        unordered_set<string> wordSet(wordList.begin(), wordList.end());

        // If endWord is not in the dictionary,
        // transformation is impossible.
        if (!wordSet.count(endWord)) {
            return 0;
        }

        // Queue stores words that we need to explore.
        queue<string> que;

        // Initially, start BFS from beginWord.
        que.push(beginWord);

        // Mark beginWord as visited.
        unordered_set<string> vis;
        vis.insert(beginWord);

        // Number of words in the transformation sequence.
        int steps = 1;

        // Standard BFS traversal.
        while (!que.empty()) {

            // Number of words at the current BFS level.
            int sz = que.size();

            // Process all words at the current level.
            for (int j = 0; j < sz; j++) {

                string word = que.front();
                que.pop();

                // If we have reached the destination,
                // return the current transformation length.
                if (word == endWord) {
                    return steps;
                }

                // Try changing every character position.
                for (int i = 0; i < word.length(); i++) {

                    // Store the original character.
                    char original = word[i];

                    // Try all lowercase English letters.
                    for (char c = 'a'; c <= 'z'; c++) {

                        // No need to replace a character with itself.
                        if (c == original) {
                            continue;
                        }

                        // Change only the current character.
                        word[i] = c;

                        // Check whether the generated word:
                        // 1. Exists in the dictionary.
                        // 2. Has not been visited before.
                        if (wordSet.count(word) && !vis.count(word)) {

                            // Mark it visited.
                            vis.insert(word);

                            // Add it to the BFS queue.
                            que.push(word);
                        }
                    }

                    // Restore the original character
                    // before moving to the next position.
                    word[i] = original;
                }
            }

            // Move to the next BFS level.
            steps++;
        }

        // Destination was never reached.
        return 0;
    }
};


class TrieNode {
public:
    TrieNode* children[26];
    bool isEnd;

    TrieNode() {
        isEnd = false;

        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
    }
};


class Trie {
private:
    TrieNode* root;

    // DFS to find a dictionary word with at most 2 edits.
    bool dfs(TrieNode* node, const string& word,
             int pos, int edits) {

        // More than 2 edits are not allowed.
        if (edits > 2) {
            return false;
        }

        // All characters have been processed.
        // Check whether we reached a complete dictionary word.
        if (pos == word.size()) {
            return node->isEnd;
        }

        // Explore all possible character branches.
        for (int i = 0; i < 26; i++) {

            // Skip non-existent Trie branches.
            if (node->children[i] == nullptr) {
                continue;
            }

            // Increase edits if the Trie character
            // differs from the query character.
            int newEdits = edits + (i != word[pos] - 'a');

            // Explore this branch.
            if (dfs(node->children[i], word,
                    pos + 1, newEdits)) {
                return true;
            }
        }

        return false;
    }

public:

    Trie() {
        root = new TrieNode();
    }

    // Insert a dictionary word into the Trie.
    void insert(const string& word) {

        TrieNode* node = root;

        for (char ch : word) {

            int idx = ch - 'a';

            // Create a new node if the path doesn't exist.
            if (node->children[idx] == nullptr) {
                node->children[idx] = new TrieNode();
            }

            // Move to the next node.
            node = node->children[idx];
        }

        // Mark the end of the dictionary word.
        node->isEnd = true;
    }

    // Check whether a query has a dictionary match
    // with at most 2 character differences.
    bool searchWithTwoEdits(const string& word) {
        return dfs(root, word, 0, 0);
    }
};


class Solution {
public:
    vector<string> twoEditWords(vector<string>& queries,
                                vector<string>& dictionary) {

        Trie trie;

        // Step 1: Build the Trie using dictionary words.
        for (const string& word : dictionary) {
            trie.insert(word);
        }

        vector<string> ans;

        // Step 2: Search each query in the Trie.
        for (const string& query : queries) {

            if (trie.searchWithTwoEdits(query)) {
                ans.push_back(query);
            }
        }

        return ans;
    }
};


#include <bits/stdc++.h>
using namespace std;

// ==========================================
// 1. TRIE NODE
// ==========================================

class TrieNode {
public:
    TrieNode* children[26];

    // Number of times this complete word is inserted.
    int endCount;

    // Number of inserted words passing through this node.
    int prefixCount;

    TrieNode() {
        endCount = 0;
        prefixCount = 0;

        for (int i = 0; i < 26; i++) {
            children[i] = nullptr;
        }
    }
};


// ==========================================
// 2. TRIE CLASS
// ==========================================

class Trie {
private:
    TrieNode* root;

    // --------------------------------------
    // Helper: Delete all nodes recursively
    // --------------------------------------
    void deleteTrie(TrieNode* node) {
        if (node == nullptr) return;

        for (int i = 0; i < 26; i++) {
            deleteTrie(node->children[i]);
        }

        delete node;
    }

    // --------------------------------------
    // Helper: DFS for Two Edit Words
    // --------------------------------------
    bool dfs(TrieNode* node, const string& word,
             int pos, int edits) {

        if (edits > 2) return false;

        // All characters of query are processed.
        if (pos == word.size()) {
            return node->endCount > 0;
        }

        // Explore available Trie children.
        for (int i = 0; i < 26; i++) {

            if (node->children[i] == nullptr) {
                continue;
            }

            // Count mismatch if characters differ.
            int newEdits = edits + (i != word[pos] - 'a');

            if (dfs(node->children[i], word,
                    pos + 1, newEdits)) {
                return true;
            }
        }

        return false;
    }

    // --------------------------------------
    // Helper: Erase a word recursively
    // --------------------------------------
    bool eraseHelper(TrieNode* node,
                     const string& word, int pos) {

        // Complete word reached.
        if (pos == word.size()) {

            if (node->endCount == 0) {
                return false;
            }

            node->endCount--;
            node->prefixCount--;

            return true;
        }

        int idx = word[pos] - 'a';

        TrieNode* child = node->children[idx];

        if (child == nullptr) {
            return false;
        }

        bool deleted = eraseHelper(child, word, pos + 1);

        if (!deleted) {
            return false;
        }

        // Update the number of words passing through this node.
        node->prefixCount--;

        // Delete unnecessary Trie nodes.
        if (child->prefixCount == 0) {
            delete child;
            node->children[idx] = nullptr;
        }

        return true;
    }

    // --------------------------------------
    // Helper: Print all words
    // --------------------------------------
    void printHelper(TrieNode* node, string& current) {

        if (node == nullptr) return;

        if (node->endCount > 0) {
            cout << current << " (count: "
                 << node->endCount << ")" << endl;
        }

        for (int i = 0; i < 26; i++) {

            if (node->children[i] != nullptr) {

                current.push_back('a' + i);

                printHelper(node->children[i], current);

                // Backtrack.
                current.pop_back();
            }
        }
    }

public:

    // ======================================
    // CONSTRUCTOR AND DESTRUCTOR
    // ======================================

    Trie() {
        root = new TrieNode();
    }

    ~Trie() {
        deleteTrie(root);
    }

    // Avoid accidental shallow copying of raw pointers.
    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;


    // ======================================
    // 3. INSERT
    // ======================================

    void insert(const string& word) {

        TrieNode* crawl = root;

        // Root also counts as a prefix of every word.
        crawl->prefixCount++;

        for (char ch : word) {

            int idx = ch - 'a';

            if (crawl->children[idx] == nullptr) {
                crawl->children[idx] = new TrieNode();
            }

            crawl = crawl->children[idx];

            crawl->prefixCount++;
        }

        crawl->endCount++;
    }


    // ======================================
    // 4. SEARCH COMPLETE WORD
    // ======================================

    bool search(const string& word) const {

        TrieNode* crawl = root;

        for (char ch : word) {

            int idx = ch - 'a';

            if (crawl->children[idx] == nullptr) {
                return false;
            }

            crawl = crawl->children[idx];
        }

        return crawl->endCount > 0;
    }


    // ======================================
    // 5. SEARCH PREFIX
    // ======================================

    bool startsWith(const string& prefix) const {

        TrieNode* crawl = root;

        for (char ch : prefix) {

            int idx = ch - 'a';

            if (crawl->children[idx] == nullptr) {
                return false;
            }

            crawl = crawl->children[idx];
        }

        return true;
    }


    // ======================================
    // 6. COUNT EXACT WORD OCCURRENCES
    // ======================================

    int countWordsEqualTo(const string& word) const {

        TrieNode* crawl = root;

        for (char ch : word) {

            int idx = ch - 'a';

            if (crawl->children[idx] == nullptr) {
                return 0;
            }

            crawl = crawl->children[idx];
        }

        return crawl->endCount;
    }


    // ======================================
    // 7. COUNT WORDS WITH GIVEN PREFIX
    // ======================================

    int countWordsStartingWith(const string& prefix) const {

        TrieNode* crawl = root;

        for (char ch : prefix) {

            int idx = ch - 'a';

            if (crawl->children[idx] == nullptr) {
                return 0;
            }

            crawl = crawl->children[idx];
        }

        return crawl->prefixCount;
    }


    // ======================================
    // 8. ERASE ONE OCCURRENCE OF A WORD
    // ======================================

    bool erase(const string& word) {

        return eraseHelper(root, word, 0);
    }


    // ======================================
    // 9. TWO EDIT WORDS (LEETCODE 2452)
    // ======================================

    bool searchWithTwoEdits(const string& word) const {

        return dfs(root, word, 0, 0);
    }


    // ======================================
    // 10. PRINT ALL STORED WORDS
    // ======================================

    void printAllWords() {

        string current = "";

        printHelper(root, current);
    }
};


// ==========================================
// 3. EXAMPLE USAGE
// ==========================================

int main() {

    Trie trie;

    trie.insert("apple");
    trie.insert("app");
    trie.insert("apple");
    trie.insert("bat");
    trie.insert("ball");

    cout << boolalpha;

    // Search
    cout << trie.search("apple") << endl;  // true
    cout << trie.search("appl") << endl;   // false

    // Prefix
    cout << trie.startsWith("app") << endl; // true

    // Count
    cout << trie.countWordsEqualTo("apple") << endl;
    // 2

    cout << trie.countWordsStartingWith("app") << endl;
    // 3

    // Two Edit Words
    cout << trie.searchWithTwoEdits("apply") << endl;
    // true: apple differs at one position

    // Erase one occurrence
    trie.erase("apple");

    cout << trie.countWordsEqualTo("apple") << endl;
    // 1

    // Print
    trie.printAllWords();

    return 0;
}

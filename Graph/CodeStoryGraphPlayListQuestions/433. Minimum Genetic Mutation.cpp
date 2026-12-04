
class Solution {
public:
    int minMutation(string startGene, string endGene,
                    vector<string>& bank) {

        // Step 1: Store all valid genes in a hash set
        // for O(1) average-time existence checking.
        unordered_set<string> st(bank.begin(), bank.end());

        // If destination is not in the bank,
        // reaching it through valid mutations is impossible.
        if (st.find(endGene) == st.end()) {
            return -1;
        }

        // Step 2: Initialize BFS.
        queue<string> q;
        q.push(startGene);

        // Visited set prevents revisiting genes and cycles.
        unordered_set<string> visited;
        visited.insert(startGene);

        // These are the only allowed characters.
        string chars = "ACGT";

        // Counts the number of mutations (BFS levels).
        int steps = 0;

        // Step 3: Start BFS.
        while (!q.empty()) {

            // Number of genes at the current BFS level.
            int sz = q.size();

            // Process every gene at this level.
            while (sz--) {

                string gene = q.front();
                q.pop();

                // If destination is reached,
                // current BFS level gives the minimum mutations.
                if (gene == endGene) {
                    return steps;
                }

                // Step 4: Try changing every character.
                for (int i = 0; i < 8; i++) {

                    // Save the original character.
                    char original = gene[i];

                    // Try all four possible characters.
                    for (char c : chars) {

                        gene[i] = c;

                        // Check whether this mutation:
                        // 1. Exists in the valid bank.
                        // 2. Has not been visited before.
                        if (st.find(gene) != st.end() &&
                            visited.find(gene) == visited.end()) {

                            // Mark visited before pushing
                            // to prevent duplicate queue entries.
                            visited.insert(gene);

                            // This mutation belongs to the next level.
                            q.push(gene);
                        }
                    }

                    // Restore the original character
                    // before moving to the next position.
                    gene[i] = original;
                }
            }

            // All genes at the current level are processed.
            // Move to the next mutation level.
            steps++;
        }

        // Destination could not be reached.
        return -1;
    }
};

// Using bidirectional BFS can further optimize the search by simultaneously exploring from both the start and end genes, potentially reducing the number of levels explored.


class Solution {
public:
    int minMutation(string startGene, string endGene,
                    vector<string>& bank) {

        // Step 1: Store valid genes in a hash set.
        unordered_set<string> st(bank.begin(), bank.end());

        // Destination must be present in the bank.
        if (st.find(endGene) == st.end()) {
            return -1;
        }

        // Step 2: Initialize two BFS frontiers.
        unordered_set<string> beginSet, endSet;

        beginSet.insert(startGene);
        endSet.insert(endGene);

        // Track visited genes from both directions.
        unordered_set<string> visited;
        visited.insert(startGene);
        visited.insert(endGene);

        string chars = "ACGT";

        int steps = 0;

        // Step 3: Expand until one frontier becomes empty.
        while (!beginSet.empty() && !endSet.empty()) {

            // Always expand the smaller frontier.
            if (beginSet.size() > endSet.size()) {
                swap(beginSet, endSet);
            }

            // Store the next BFS level.
            unordered_set<string> nextSet;

            // Explore every gene in the current frontier.
            for (string gene : beginSet) {

                // Try changing each character.
                for (int i = 0; i < 8; i++) {

                    char original = gene[i];

                    for (char c : chars) {

                        gene[i] = c;

                        // Check whether the two searches meet.
                        if (endSet.find(gene) != endSet.end()) {
                            return steps + 1;
                        }

                        // Check whether this is a valid,
                        // previously unvisited mutation.
                        if (st.find(gene) != st.end() &&
                            visited.find(gene) == visited.end()) {

                            visited.insert(gene);
                            nextSet.insert(gene);
                        }
                    }

                    // Restore the original character.
                    gene[i] = original;
                }
            }

            // Move to the next BFS level.
            beginSet = nextSet;

            steps++;
        }

        // No connection was found.
        return -1;
    }
};

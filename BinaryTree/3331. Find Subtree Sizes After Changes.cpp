
class Solution {
public:
    vector<vector<int>> adj;
    vector<int> resultSize;
    vector<int> last;
    vector<int> parent;
    string s;

    void dfs(int node) {

        // Current node's character (0 to 25).
        int c = s[node] - 'a';

        // Find the nearest matching-character ancestor.
        int nearestAncestor = last[c];

        // Current node becomes the nearest occurrence
        // of this character for its descendants.
        last[c] = node;

        // Traverse the ORIGINAL tree.
        for (int child : adj[node]) {
            dfs(child);
        }

        // Backtrack: restore the previous occurrence.
        // This prevents one sibling's information from
        // affecting another sibling.
        last[c] = nearestAncestor;

        // Root has no parent, so nothing to aggregate.
        if (node == 0) return;

        // If no matching ancestor exists, retain the
        // original parent. Otherwise, use the nearest match.
        int newParent = parent[node];

        if (nearestAncestor != -1) {
            newParent = nearestAncestor;
        }

        // Add this node's complete subtree size
        // to its final parent.
        resultSize[newParent] += resultSize[node];
    }

    vector<int> findSubtreeSizes(vector<int>& p, string str) {

        int n = p.size();

        parent = p;
        s = str;

        // Build the ORIGINAL tree.
        adj.assign(n, {});

        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        // Every node initially contributes 1 (itself).
        resultSize.assign(n, 1);

        // Stores the latest node for each character.
        // Initially, no character has appeared.
        last.assign(26, -1);

        // Start DFS from root.
        dfs(0);

        return resultSize;
    }
};

class Solution {
public:
    vector<vector<int>> adj;
    vector<int> resultSize;
    vector<int> last;
    vector<int> parent;
    string s;

    void dfs(int node) {

        // Current node's character (0 to 25).
        int c = s[node] - 'a';

        // Find the nearest matching-character ancestor.
        int nearestAncestor = last[c];

        // Current node becomes the nearest occurrence
        // of this character for its descendants.
        last[c] = node;

        // Traverse the ORIGINAL tree.
        for (int child : adj[node]) {
            dfs(child);
        }

        // Backtrack: restore the previous occurrence.
        // This prevents one sibling's information from
        // affecting another sibling.
        last[c] = nearestAncestor;

        // Root has no parent, so nothing to aggregate.
        if (node == 0) return;

        // If no matching ancestor exists, retain the
        // original parent. Otherwise, use the nearest match.
        int newParent = parent[node];

        if (nearestAncestor != -1) {
            newParent = nearestAncestor;
        }

        // Add this node's complete subtree size
        // to its final parent.
        resultSize[newParent] += resultSize[node];
    }

    vector<int> findSubtreeSizes(vector<int>& p, string str) {

        int n = p.size();

        parent = p;
        s = str;

        // Build the ORIGINAL tree.
        adj.assign(n, {});

        for (int i = 1; i < n; i++) {
            adj[parent[i]].push_back(i);
        }

        // Every node initially contributes 1 (itself).
        resultSize.assign(n, 1);

        // Stores the latest node for each character.
        // Initially, no character has appeared.
        last.assign(26, -1);

        // Start DFS from root.
        dfs(0);

        return resultSize;
    }
};

class Solution {
public:
    vector<vector<int>> adj;
    vector<int> resultSize;

    // Calculate subtree sizes in the final tree.
    void dfs(int node) {

        // Every node initially contributes itself.
        resultSize[node] = 1;

        // Process all children.
        for (int child : adj[node]) {

            dfs(child);

            // Add the child's complete subtree size.
            resultSize[node] += resultSize[child];
        }
    }

    vector<int> findSubtreeSizes(vector<int>& parent, string s) {

        int n = parent.size();

        // Store the new parent of every node.
        vector<int> newParent = parent;

        // STEP 1: Find the closest matching ancestor
        // independently for every node.
        for (int i = 1; i < n; i++) {

            // Start from the original parent of node i.
            int curr = parent[i];

            // Move upwards until a matching ancestor is found.
            while (curr != -1) {

                if (s[curr] == s[i]) {

                    // Found the closest matching ancestor.
                    newParent[i] = curr;
                    break;
                }

                // Move to the next ancestor.
                curr = parent[curr];
            }
        }

        // STEP 2: Construct the final tree.
        adj.resize(n);

        for (int i = 1; i < n; i++) {
            adj[newParent[i]].push_back(i);
        }

        // STEP 3: Calculate subtree sizes in the final tree.
        resultSize.assign(n, 0);

        dfs(0);

        return resultSize;
    }
};

/*
    TIME COMPLEXITY: O(N^2)

    1. Finding the closest matching ancestor:

       For every node, we travel upwards through its ancestors.

       In the worst case, the tree is a straight chain.

       Node 1 may check 1 ancestor.
       Node 2 may check 2 ancestors.
       Node 3 may check 3 ancestors.
       ...
       Node N-1 may check N-1 ancestors.

       Total operations:

       1 + 2 + 3 + ... + (N-1)

       = N*(N-1)/2

       Therefore, O(N^2).

    2. Constructing the final adjacency list:

       Every node contributes one edge.

       Time = O(N).

    3. Calculating subtree sizes using DFS:

       Every node is visited once.

       Time = O(N).

    Overall Time Complexity:

       O(N^2) + O(N) + O(N)

       = O(N^2)


    SPACE COMPLEXITY: O(N)

    1. newParent array: O(N)
    2. Final adjacency list: O(N)
    3. resultSize array: O(N)
    4. DFS recursion stack: O(N) in the worst case.

    Overall Space Complexity = O(N)
*/

class Solution {
public:
    vector<vector<int>> adj;
    vector<int> resultSize;

    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();

        vector<int> newParent = parent;

        // Step 1: Find the nearest matching ancestor
        // using the ORIGINAL parent array.
        for (int i = 1; i < n; i++) {
            int curr = parent[i];

            while (curr != -1) {
                if (s[curr] == s[i]) {
                    newParent[i] = curr;
                    break;
                }

                curr = parent[curr];
            }
        }

        // Step 2: Build the modified tree.
        adj.assign(n, {});

        for (int i = 1; i < n; i++) {
            adj[newParent[i]].push_back(i);
        }

        // Step 3: Initialize subtree sizes.
        resultSize.assign(n, 1);

        // Step 4: BFS traversal.
        queue<int> q;
        vector<int> order;

        q.push(0);

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            order.push_back(node);

            for (int child : adj[node]) {
                q.push(child);
            }
        }

        // Step 5: Process nodes in reverse BFS order.
        // Children will be processed before their parents.
        for (int i = n - 1; i > 0; i--) {
            int node = order[i];

            resultSize[newParent[node]] += resultSize[node];
        }

        return resultSize;
    }
};

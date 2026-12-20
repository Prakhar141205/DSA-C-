
class Solution {
public:

    // DFS to explore one connected component.
    void dfs(
        int i,
        unordered_map<int, vector<int>>& adj,
        vector<bool>& visited,
        int& v,
        int& e
    ) {

        // Mark current vertex as visited.
        visited[i] = true;

        // Count the current vertex.
        v++;

        // Count adjacency entries of this vertex.
        // Every undirected edge is counted twice overall.
        e += adj[i].size();

        // Visit all unvisited neighbors.
        for (int& ngbr : adj[i]) {

            if (!visited[ngbr]) {
                dfs(ngbr, adj, visited, v, e);
            }
        }
    }

    int countCompleteComponents(int n, vector<vector<int>>& edges) {

        // Step 1: Build the adjacency list.
        unordered_map<int, vector<int>> adj;

        for (auto& edge : edges) {

            int u = edge[0];
            int v = edge[1];

            // Undirected graph: add both directions.
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(n, false);

        int result = 0;

        // Step 2: Identify all connected components.
        for (int i = 0; i < n; i++) {

            // Skip already visited vertices.
            if (visited[i])
                continue;

            int v = 0;
            int e = 0;

            // Explore the current component.
            dfs(i, adj, visited, v, e);

            // Check whether the component is complete.
            // Total adjacency entries required = v * (v-1).
            if (v * (v - 1) == e) {
                result++;
            }
        }

        return result;
    }
};

/*
TIME COMPLEXITY:

1. Building adjacency list:
   Each edge is inserted twice.
   O(V + E).

2. DFS traversal:
   Each vertex is visited once.
   Each adjacency entry is explored once.
   O(V + E).

3. Checking completeness:
   O(1) per component.
   At most V components.
   O(V).

Overall TC = O(V + E).

SPACE COMPLEXITY:

1. Adjacency list = O(V + E).
2. Visited array = O(V).
3. DFS recursion stack = O(V) worst case.

Overall SC = O(V + E).
*/

class Solution {
public:

    // BFS to explore one connected component.
    void bfs(
        int i,
        unordered_map<int, vector<int>>& adj,
        vector<bool>& visited,
        int& v,
        int& e
    ) {

        queue<int> que;

        // Insert starting vertex and mark it visited.
        que.push(i);
        visited[i] = true;

        while (!que.empty()) {

            // Remove the front vertex.
            int curr = que.front();
            que.pop();

            // Count the current vertex.
            v++;

            // Count adjacency entries.
            // Each undirected edge is counted twice overall.
            e += adj[curr].size();

            // Explore all neighboring vertices.
            for (int& ngbr : adj[curr]) {

                if (!visited[ngbr]) {

                    // Mark visited before inserting into queue.
                    visited[ngbr] = true;

                    que.push(ngbr);
                }
            }
        }
    }

    int countCompleteComponents(int n, vector<vector<int>>& edges) {

        // Step 1: Build adjacency list.
        unordered_map<int, vector<int>> adj;

        for (auto& edge : edges) {

            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<bool> visited(n, false);

        int result = 0;

        // Step 2: Traverse all connected components.
        for (int i = 0; i < n; i++) {

            if (visited[i])
                continue;

            int v = 0;
            int e = 0;

            // Explore current component using BFS.
            bfs(i, adj, visited, v, e);

            // Check whether this component is complete.
            if (v * (v - 1) == e) {
                result++;
            }
        }

        return result;
    }
};

/*
TIME COMPLEXITY:

1. Building adjacency list = O(V + E).

2. BFS traversal:
   Each vertex enters the queue once.
   Every adjacency entry is examined once.
   O(V + E).

3. Checking completeness:
   At most V components.
   O(V).

Overall TC = O(V + E).

SPACE COMPLEXITY:

1. Adjacency list = O(V + E).
2. Visited array = O(V).
3. BFS queue = O(V) worst case.

Overall SC = O(V + E).
*/

class Solution {
public:

    // Disjoint Set Union.
    class DSU {

    public:

        vector<int> parent;
        vector<int> size;

        // Initially, every vertex is its own component.
        DSU(int n) {

            parent.resize(n);
            size.resize(n);

            for (int i = 0; i < n; i++) {

                parent[i] = i;
                size[i] = 1;
            }
        }

        // Find the representative of a component.
        // Path compression optimizes future find operations.
        int find(int x) {

            if (parent[x] == x) {
                return x;
            }

            return parent[x] = find(parent[x]);
        }

        // Merge two components using union by size.
        void Union(int x, int y) {

            int x_par = find(x);
            int y_par = find(y);

            // Already belong to the same component.
            if (x_par == y_par) {
                return;
            }

            // Attach the smaller component to the larger one.
            if (size[x_par] > size[y_par]) {

                parent[y_par] = x_par;
                size[x_par] += size[y_par];

            }
            else {

                parent[x_par] = y_par;
                size[y_par] += size[x_par];
            }
        }
    };

    int countCompleteComponents(int n, vector<vector<int>>& edges) {

        // Step 1: Initialize DSU.
        DSU dsu(n);

        // Step 2: Connect all vertices.
        for (auto& edge : edges) {

            int u = edge[0];
            int v = edge[1];

            dsu.Union(u, v);
        }

        // Step 3: Count edges belonging to each component.
        // Key = component root.
        // Value = number of actual edges.
        unordered_map<int, int> mp;

        for (auto& edge : edges) {

            int u = edge[0];

            // Find the final root of this component.
            int root = dsu.find(u);

            // Each original edge is counted only once.
            mp[root]++;
        }

        int result = 0;

        // Step 4: Check every component.
        for (int i = 0; i < n; i++) {

            // Only process representative/root vertices.
            if (dsu.find(i) == i) {

                // Number of vertices in this component.
                int v = dsu.size[i];

                // Number of actual edges in this component.
                int e = mp[i];

                // Complete graph requires v*(v-1)/2 edges.
                if ((v * (v - 1)) / 2 == e) {
                    result++;
                }
            }
        }

        return result;
    }
};

/*
TIME COMPLEXITY:

1. DSU initialization:
   O(V).

2. Union operations:
   E operations.
   Each takes amortized O(alpha(V)).
   O(E * alpha(V)).

3. Counting edges:
   E find operations.
   O(E * alpha(V)).

4. Checking components:
   V find operations.
   O(V * alpha(V)).

Overall TC = O((V + E) * alpha(V)).

SPACE COMPLEXITY:

1. Parent array = O(V).
2. Size array = O(V).
3. Edge-count map = O(V).

Overall SC = O(V).
*/


class Solution {
public:

    // DFS explores all stones belonging to the
    // same connected component.
    void dfs(vector<vector<int>>& stones,
             int u,
             vector<int>& vis) {

        // Mark the current stone as visited.
        vis[u] = 1;

        // Check every stone to find its neighbours.
        for (int i = 0; i < stones.size(); i++) {

            // Skip stones that are already visited.
            if (vis[i]) continue;

            // Two stones are connected if they share
            // either the same row or the same column.
            if (stones[i][0] == stones[u][0] ||
                stones[i][1] == stones[u][1]) {

                // Visit the connected stone.
                dfs(stones, i, vis);
            }
        }
    }

    int removeStones(vector<vector<int>>& stones) {

        int n = stones.size();

        // vis[i] = 1 means stone i has been visited.
        vector<int> vis(n, 0);

        // Number of connected components.
        int components = 0;

        // Try starting DFS from every unvisited stone.
        for (int i = 0; i < n; i++) {

            if (!vis[i]) {

                // A new DFS means a new component.
                components++;

                dfs(stones, i, vis);
            }
        }

        // One stone must remain in every component.
        return n - components;
    }
};



class Solution {
public:

    int removeStones(vector<vector<int>>& stones) {

        int n = stones.size();

        // Track visited stones.
        vector<int> vis(n, 0);

        // Count connected components.
        int components = 0;

        // Check every stone.
        for (int i = 0; i < n; i++) {

            // If already visited, it belongs to
            // a component that we have explored.
            if (vis[i]) continue;

            components++;

            // Queue stores indices of stones to process.
            queue<int> q;

            q.push(i);
            vis[i] = 1;

            // Explore the current connected component.
            while (!q.empty()) {

                int u = q.front();
                q.pop();

                // Find all neighbours of stone u.
                for (int j = 0; j < n; j++) {

                    // Ignore already visited stones.
                    if (vis[j]) continue;

                    // Check whether they share a row or column.
                    if (stones[u][0] == stones[j][0] ||
                        stones[u][1] == stones[j][1]) {

                        // Mark visited when pushing into queue
                        // to avoid inserting it multiple times.
                        vis[j] = 1;
                        q.push(j);
                    }
                }
            }
        }

        // Keep one stone per connected component.
        return n - components;
    }
};


class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // Find the ultimate parent of a node.
    // Path compression optimizes future find operations.
    int find(int x) {

        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merge two components using union by rank.
    void Union(int x, int y) {

        int x_parent = find(x);
        int y_parent = find(y);

        // Already in the same component.
        if (x_parent == y_parent)
            return;

        if (rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        }
        else if (rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        }
        else {
            parent[x_parent] = y_parent;
            rank[y_parent]++;
        }
    }

    int removeStones(vector<vector<int>>& stones) {

        int n = stones.size();

        // Initially, every stone belongs to its own component.
        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Compare every pair of stones.
        for (int i = 0; i < n; i++) {

            for (int j = i + 1; j < n; j++) {

                // Same row OR same column means connected.
                if (stones[i][0] == stones[j][0] ||
                    stones[i][1] == stones[j][1]) {

                    Union(i, j);
                }
            }
        }

        // Count the number of connected components.
        int components = 0;

        for (int i = 0; i < n; i++) {

            if (find(i) == i) {
                components++;
            }
        }

        // We must keep one stone in every component.
        return n - components;
    }
};

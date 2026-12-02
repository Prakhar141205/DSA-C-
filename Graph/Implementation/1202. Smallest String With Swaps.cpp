
class Solution {
public:

    // DFS to find all indices belonging to the same connected component
    void dfs(unordered_map<int, vector<int>>& adj,
             int u,
             vector<int>& vis,
             vector<int>& component) {

        // If the current index is already visited, return
        if(vis[u]) return;

        // Mark the current index as visited
        vis[u] = true;

        // Add the current index to the component
        component.push_back(u);

        // Explore all neighbours of the current index
        for(auto v : adj[u]) {

            if(!vis[v]) {
                dfs(adj, v, vis, component);
            }
        }
    }

    string smallestStringWithSwaps(string s,
                                    vector<vector<int>>& pairs) {

        int n = s.length();

        // Step 1: Build the adjacency list
        unordered_map<int, vector<int>> adj;

        for(auto& pair : pairs) {

            int u = pair[0];
            int v = pair[1];

            // Swaps are bidirectional, so add both connections
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // Step 2: Initialize the visited array
        vector<int> vis(n, false);

        // Step 3: Traverse all indices to find connected components
        for(int i = 0; i < n; i++) {

            // Start a new DFS only if the index is unvisited
            if(!vis[i]) {

                vector<int> component;

                // Find all indices belonging to this component
                dfs(adj, i, vis, component);

                // Step 4: Sort indices in ascending order
                sort(component.begin(), component.end());

                // Step 5: Collect characters at these indices
                string curr = "";

                for(auto& x : component) {
                    curr += s[x];
                }

                // Step 6: Sort characters in ascending order
                sort(curr.begin(), curr.end());

                // Step 7: Place sorted characters back at sorted indices
                for(int j = 0; j < component.size(); j++) {
                    s[component[j]] = curr[j];
                }
            }
        }

        // Step 8: Return the lexicographically smallest string
        return s;
    }
};




class Solution {
public:

    vector<int> parent, sz;

    // Find the representative of a component
    int find(int x) {
        if(parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merge two components
    void unite(int a, int b) {

        int pa = find(a);
        int pb = find(b);

        if(pa == pb)
            return;

        // Union by size
        if(sz[pa] < sz[pb])
            swap(pa, pb);

        parent[pb] = pa;
        sz[pa] += sz[pb];
    }

    string smallestStringWithSwaps(
        string s,
        vector<vector<int>>& pairs
    ) {

        int n = s.size();

        // Initialize DSU
        parent.resize(n);
        sz.assign(n, 1);

        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Step 1: Build connected components
        for(auto &p : pairs) {
            unite(p[0], p[1]);
        }

        // Step 2: Group indices by their representative
        unordered_map<int, vector<int>> groups;

        for(int i = 0; i < n; i++) {
            int root = find(i);
            groups[root].push_back(i);
        }

        // Step 3: Sort characters within each component
        for(auto &it : groups) {

            vector<int>& indices = it.second;

            string chars = "";

            for(int idx : indices) {
                chars += s[idx];
            }

            sort(chars.begin(), chars.end());

            // Step 4: Reconstruct the string
            for(int i = 0; i < indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};

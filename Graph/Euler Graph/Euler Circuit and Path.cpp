class Solution {

    // DFS traversal to visit all vertices reachable from source vertex u.
    void DFS(int V, vector<vector<int>>& adj, vector<bool>& vis, int u) {

        // Mark the current vertex as visited.
        vis[u] = true;

        // Traverse all adjacent vertices.
        for(int v : adj[u]) {

            // If the adjacent vertex is not visited,
            // recursively perform DFS from that vertex.
            if(!vis[v]) {
                DFS(V, adj, vis, v);
            }
        }
    }

    // Checks whether all non-isolated vertices belong to
    // a single connected component.
    bool isConnected(int V, vector<vector<int>>& adj) {

        // Find the first vertex having a non-zero degree.
        int nonZeroVerticeNode = -1;

        for(int i = 0; i < V; i++) {
            if(adj[i].size() != 0) {
                nonZeroVerticeNode = i;
                break;
            }
        }

        // Edge case: If no vertex has a non-zero degree,
        // the graph contains only isolated vertices (or V = 0).
        // There are no non-isolated components to check.
        if(nonZeroVerticeNode == -1) {
            return true;
        }

        // Visited array to track visited vertices.
        vector<bool> vis(V, false);

        // Start DFS from the first non-isolated vertex.
        DFS(V, adj, vis, nonZeroVerticeNode);

        // Check whether any non-isolated vertex remains unvisited.
        // Isolated vertices are ignored because they do not affect
        // Euler path or circuit connectivity.
        for(int i = 0; i < V; i++) {
            if(adj[i].size() != 0 && !vis[i]) {
                return false;
            }
        }

        return true;
    }

public:
    // Returns:
    // 0 -> Neither Euler Path nor Euler Circuit exists.
    // 1 -> Euler Path exists, but Euler Circuit does not.
    // 2 -> Euler Circuit exists.
    int isEulerCircuit(vector<vector<int>>& adj) {

        int V = adj.size();

        // Condition 1:
        // All non-isolated vertices must belong to one connected component.
        if(isConnected(V, adj) == false) {
            return 0;
        }

        // Count the number of vertices having odd degree.
        int oddCnt = 0;

        for(int i = 0; i < V; i++) {

            // In an undirected graph:
            // Even degree -> Required for Euler Circuit.
            // Odd degree  -> Can be an endpoint of Euler Path.
            if(adj[i].size() % 2 != 0) {
                oddCnt++;
            }
        }

        // More than two odd-degree vertices:
        // Neither Euler Path nor Euler Circuit is possible.
        if(oddCnt > 2) {
            return 0;
        }

        // Exactly two odd-degree vertices:
        // Euler Path exists, but Euler Circuit does not.
        if(oddCnt == 2) {
            return 1;
        }

        // Zero odd-degree vertices:
        // Every vertex has even degree, so Euler Circuit exists.
        return 2;
    }
};
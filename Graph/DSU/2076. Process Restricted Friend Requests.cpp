class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // Finds the root of the component containing x
    // Uses path compression to optimize future find operations
    int find(int x) {
        if (x == parent[x])
            return x;

        return parent[x] = find(parent[x]);
    }

    // Merges the components of x and y using Union by Rank
    void Union(int x, int y) {
        int px = find(x);
        int py = find(y);

        // Already part of the same component
        if (px == py)
            return;

        // Attach the smaller-rank tree under the larger-rank tree
        if (rank[px] > rank[py]) {
            parent[py] = px;
        }
        else if (rank[px] < rank[py]) {
            parent[px] = py;
        }
        else {
            // Both trees have equal rank
            parent[py] = px;
            rank[px]++;
        }
    }

    vector<bool> friendRequests(int n, vector<vector<int>>& rstns, vector<vector<int>>& requests) {

        // Initialize DSU
        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> ans;

        // Process each friendship request in order
        for (auto& req : requests) {

            // Find the current roots of the requested people
            int u = find(req[0]);
            int v = find(req[1]);

            // If they are already in the same component,
            // the request is automatically successful
            if (u == v) {
                ans.push_back(true);
                continue;
            }

            bool canBecomeFriends = true;

            // Check every restriction
            for (auto& res : rstns) {

                // Find the current components of restricted people
                int x = find(res[0]);
                int y = find(res[1]);

                // If the restricted components are exactly the
                // two components we are about to merge,
                // merging u and v would violate the restriction
                if ((u == x && v == y) ||
                    (u == y && v == x)) {

                    canBecomeFriends = false;
                    break;
                }
            }

            // If no restriction is violated, merge the components
            if (canBecomeFriends) {
                Union(u, v);
                ans.push_back(true);
            }
            else {
                // Reject the request
                ans.push_back(false);
            }
        }

        return ans;
    }
};
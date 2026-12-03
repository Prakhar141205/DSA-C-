
class Solution {
public:

    // Kahn's Algorithm (BFS-based Topological Sort)
    //
    // Time Complexity: O(V + E)
    // V = number of vertices in the given 'nodes' list
    // E = number of edges reachable from those vertices
    //
    // Space Complexity: O(V + E) for the local queue and result.
    // The indegree array is passed by value, requiring O(V) extra space.

    vector<int> topoSort(
        unordered_map<int, vector<int>>& adj,
        vector<int> indegree,
        vector<int>& nodes
    ) {
        queue<int> que;

        // Step 1: Push all nodes having indegree 0.
        // Time Complexity: O(V)

        for (int node : nodes) {
            if (indegree[node] == 0) {
                que.push(node);
            }
        }

        vector<int> result;

        // Step 2: Perform BFS.
        // Every vertex is processed at most once.
        // Every edge is visited exactly once.
        // Time Complexity: O(V + E)

        while (!que.empty()) {

            int u = que.front();
            que.pop();

            result.push_back(u);

            // Process all outgoing neighbours of u.
            for (int v : adj[u]) {

                indegree[v]--;

                if (indegree[v] == 0) {
                    que.push(v);
                }
            }
        }

        // Step 3: Check for a cycle.
        // Time Complexity: O(1)

        if (result.size() != nodes.size()) {
            return {};
        }

        return result;
    }

    vector<int> sortItems(
        int n,
        int m,
        vector<int>& group,
        vector<vector<int>>& beforeItems
    ) {

        // STEP 1: Assign a unique group to every ungrouped item.
        // Time Complexity: O(N)
        // Space Complexity: O(1) auxiliary space.

        for (int i = 0; i < n; i++) {
            if (group[i] == -1) {
                group[i] = m++;
            }
        }

        // STEP 2: Create the item graph and its indegree array.
        // Time Complexity: O(N) expected.
        // Space Complexity: O(N).

        unordered_map<int, vector<int>> itemGraph;
        vector<int> itemIndegree(n, 0);

        for (int i = 0; i < n; i++) {
            itemGraph[i] = {};
        }

        // STEP 3: Create the group graph and its indegree array.
        // Time Complexity: O(M) expected.
        // Space Complexity: O(M).

        unordered_map<int, vector<int>> groupGraph;
        vector<int> groupIndegree(m, 0);

        for (int i = 0; i < m; i++) {
            groupGraph[i] = {};
        }

        // STEP 4: Build both graphs.
        // Time Complexity: O(N + E) expected.
        // Space Complexity: O(E) for graph edges.

        for (int i = 0; i < n; i++) {

            for (int prev : beforeItems[i]) {

                // Same group: add dependency to item graph.
                if (group[prev] == group[i]) {

                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;

                }
                // Different groups: add dependency to group graph.
                else {

                    int prevGroup = group[prev];
                    int currGroup = group[i];

                    groupGraph[prevGroup].push_back(currGroup);
                    groupIndegree[currGroup]++;
                }
            }
        }

        // STEP 5: Prepare all group IDs.
        // Time Complexity: O(M)
        // Space Complexity: O(M).

        vector<int> allGroups;

        for (int i = 0; i < m; i++) {
            allGroups.push_back(i);
        }

        // STEP 6: Topologically sort the group graph.
        // Time Complexity: O(M + E_g)
        // Space Complexity: O(M + E_g) including graph storage
        // and temporary data structures.

        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree, allGroups);

        // If a cycle exists between groups, return empty.
        // Time Complexity: O(1)

        if (groupOrder.empty()) {
            return {};
        }

        // STEP 7: Store items belonging to each group.
        // Time Complexity: O(N)
        // Space Complexity: O(N + M).

        vector<vector<int>> groupToItems(m);

        for (int i = 0; i < n; i++) {
            groupToItems[group[i]].push_back(i);
        }

        // STEP 8: Sort items separately inside each group.
        // Total Time Complexity: O(N + E_i) across all groups.
        // Space Complexity: O(N + E_i) for temporary data,
        // excluding the already-created item graph.

        vector<int> result;

        for (int g : groupOrder) {

            // Get items belonging to the current group.
            // Time Complexity: O(1) for accessing the group vector.

            vector<int>& nodes = groupToItems[g];

            // Topologically sort only the items of this group.
            // The sum of all these sorting operations is O(N + E_i).

            vector<int> itemOrder =
                topoSort(itemGraph, itemIndegree, nodes);

            // Check whether all items in the group were processed.
            // Time Complexity: O(1)

            if (itemOrder.size() != nodes.size()) {
                return {};
            }

            // Append sorted items to the final answer.
            // Time Complexity: O(nodes.size()) for this group.
            // Total across all groups: O(N).

            result.insert(
                result.end(),
                itemOrder.begin(),
                itemOrder.end()
            );
        }

        return result;
    }
};

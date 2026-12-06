
class Solution {
public:

    vector<vector<int>> ans;

    bool backtrack(
        vector<vector<int>>& pairs,
        vector<bool>& used,
        int last,
        int count
    ) {

        // All pairs have been used.
        if (count == pairs.size()) {
            return true;
        }

        // Try every unused pair.
        for (int i = 0; i < pairs.size(); i++) {

            // Skip already-used pairs.
            if (used[i]) continue;

            // Check whether this pair can be connected.
            if (count > 0 && pairs[i][0] != last) {
                continue;
            }

            // Choose this pair.
            used[i] = true;
            ans.push_back(pairs[i]);

            // Explore the next pair.
            if (backtrack(pairs, used, pairs[i][1], count + 1)) {
                return true;
            }

            // Backtrack.
            ans.pop_back();
            used[i] = false;
        }

        return false;
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        int n = pairs.size();

        vector<bool> used(n, false);

        backtrack(pairs, used, -1, 0);

        return ans;
    }
};


class Solution {
public:
    vector<vector<int>> ans;

    bool backtrack(
        vector<vector<int>>& pairs,
        vector<bool>& used,
        int last
    ) {

        // Base case: All pairs have been used.
        if (ans.size() == pairs.size()) {
            return true;
        }

        // Try every unused pair.
        for (int i = 0; i < pairs.size(); i++) {

            // Skip already-used pairs.
            if (used[i]) continue;

            // Check connectivity with the previous pair.
            // First pair can be selected from anywhere.
            if (!ans.empty() && pairs[i][0] != last) {
                continue;
            }

            // CHOICE: Select the current pair.
            used[i] = true;
            ans.push_back(pairs[i]);

            // EXPLORE: Try arranging the remaining pairs.
            if (backtrack(pairs, used, pairs[i][1])) {
                return true;
            }

            // BACKTRACK: Undo the current choice.
            ans.pop_back();
            used[i] = false;
        }

        // No valid arrangement found.
        return false;
    }

    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        int n = pairs.size();

        vector<bool> used(n, false);

        // Start with an empty arrangement.
        backtrack(pairs, used, -1);

        return ans;
    }
};


class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // STEP 1: Build the directed graph using an adjacency list.
        // Each pair [u, v] represents a directed edge u -> v.
        //
        // Time Complexity: O(E)
        // Space Complexity: O(V + E)

        unordered_map<int, vector<int>> adj;

        // Store the indegree and outdegree of every vertex.
        unordered_map<int, int> indegree, outdegree;

        for (auto& edge : pairs) {

            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }

        // STEP 2: Find the starting vertex of the Eulerian Path.
        //
        // For a directed Eulerian Path:
        // Starting vertex: outdegree - indegree = 1
        // Ending vertex:   indegree - outdegree = 1
        //
        // If every vertex has equal indegree and outdegree,
        // the graph contains an Eulerian Circuit.
        // In that case, any vertex with an outgoing edge can be the start.
        //
        // Time Complexity: O(V)
        // Space Complexity: O(1)

        int startNode = pairs[0][0];

        for (auto& it : adj) {

            int node = it.first;

            if (outdegree[node] - indegree[node] == 1) {
                startNode = node;
                break;
            }
        }

        // STEP 3: Find the Eulerian Path using Hierholzer's Algorithm.
        //
        // Use an explicit stack instead of recursive DFS.
        //
        // Push the starting vertex into the stack.

        vector<int> eulerPath;
        stack<int> st;

        st.push(startNode);

        // Continue until all reachable edges have been processed.
        //
        // Each edge is removed and processed exactly once.
        // Time Complexity: O(V + E)

        while (!st.empty()) {

            int curr = st.top();

            // If the current vertex has unused outgoing edges,
            // take one edge and move to its destination.

            if (!adj[curr].empty()) {

                int nextNode = adj[curr].back();

                // Remove the edge after using it.
                adj[curr].pop_back();

                // Continue exploring from the next vertex.
                st.push(nextNode);
            }

            else {

                // No unused outgoing edges remain from this vertex.
                // Add it to the Eulerian Path during backtracking.

                eulerPath.push_back(curr);

                st.pop();
            }
        }

        // STEP 4: Reverse the Eulerian Path.
        //
        // Vertices are added during backtracking,
        // so the resulting order is reversed.
        //
        // Time Complexity: O(V)

        reverse(eulerPath.begin(), eulerPath.end());

        // STEP 5: Convert consecutive vertices into pairs.
        //
        // If the Eulerian Path is:
        // [a, b, c, d]
        //
        // The required arrangement is:
        // [[a, b], [b, c], [c, d]]
        //
        // Time Complexity: O(E)
        // Space Complexity: O(E)

        vector<vector<int>> result;

        for (int i = 0; i + 1 < eulerPath.size(); i++) {

            result.push_back({
                eulerPath[i],
                eulerPath[i + 1]
            });
        }

        return result;
    }
};

// Overall Time Complexity: O(V + E)
// Overall Space Complexity: O(V + E)
//
// V = Number of distinct vertices
// E = Number of given pairs (directed edges)



class Solution {
public:

    // Adjacency list representing the directed graph.
    unordered_map<int, vector<int>> adj;

    // Stores the Eulerian Path.
    vector<int> eulerPath;


    // STEP 1: Recursive DFS using Hierholzer's Algorithm.
    //
    // Explore all unused outgoing edges from the current vertex.
    // Add the current vertex to the path only after all its
    // outgoing edges have been processed.
    //
    // Time Complexity: O(V + E)
    // Space Complexity: O(V + E), including recursion stack.

    void dfs(int node) {

        // Process all unused outgoing edges.
        while (!adj[node].empty()) {

            // Get an adjacent vertex.
            int nextNode = adj[node].back();

            // Remove the edge after using it.
            adj[node].pop_back();

            // Recursively explore the next vertex.
            dfs(nextNode);
        }

        // Add the current vertex during backtracking.
        eulerPath.push_back(node);
    }


    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {

        // STEP 2: Build the directed graph.
        //
        // Each pair [u, v] represents an edge u -> v.
        //
        // Also calculate indegree and outdegree.
        //
        // Time Complexity: O(E)
        // Space Complexity: O(V + E)

        unordered_map<int, int> indegree, outdegree;

        for (auto& edge : pairs) {

            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);

            outdegree[u]++;
            indegree[v]++;
        }


        // STEP 3: Find the starting vertex of the Eulerian Path.
        //
        // Starting vertex condition:
        // outdegree - indegree = 1
        //
        // If no such vertex exists, the graph has an Eulerian
        // Circuit, so we can start from any vertex with an edge.
        //
        // Time Complexity: O(V)
        // Space Complexity: O(1)

        int startNode = pairs[0][0];

        for (auto& it : adj) {

            int node = it.first;

            if (outdegree[node] - indegree[node] == 1) {

                startNode = node;
                break;
            }
        }


        // STEP 4: Perform recursive DFS.
        //
        // Hierholzer's Algorithm constructs the Eulerian Path
        // by exploring unused edges and adding vertices
        // during backtracking.
        //
        // Time Complexity: O(V + E)
        // Recursion Space: O(E) in the worst case.

        dfs(startNode);


        // STEP 5: Reverse the Eulerian Path.
        //
        // Since vertices were added during backtracking,
        // reverse the path to get the correct order.
        //
        // Time Complexity: O(V)

        reverse(eulerPath.begin(), eulerPath.end());


        // STEP 6: Convert consecutive vertices into pairs.
        //
        // Example:
        // Euler Path = [1, 3, 2, 1]
        //
        // Result = [[1, 3], [3, 2], [2, 1]]
        //
        // Time Complexity: O(E)
        // Space Complexity: O(E)

        vector<vector<int>> result;

        for (int i = 0; i + 1 < eulerPath.size(); i++) {

            result.push_back({
                eulerPath[i],
                eulerPath[i + 1]
            });
        }

        return result;
    }
};

// Overall Time Complexity: O(V + E)
// Overall Space Complexity: O(V + E)
//
// V = Number of distinct vertices
// E = Number of given pairs (directed edges)

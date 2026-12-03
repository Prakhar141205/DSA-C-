
/**********************************************************************
    Approach: BFS (Two Traversals)

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    V = Number of vertices (nodes)
    E = Number of edges
**********************************************************************/

class Solution {
public:

    int treeDiameter(vector<vector<int>>& edges) {

        // STEP 1: Calculate the number of nodes.
        // A tree with E edges has E + 1 vertices.
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        int n = edges.size() + 1;


        // STEP 2: Build the adjacency list.
        //
        // Every undirected edge is inserted twice:
        // u -> v and v -> u.
        //
        // Time Complexity: O(E)
        // Space Complexity: O(V + E)

        unordered_map<int, vector<int>> adj;

        for (auto& edge : edges) {

            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }


        // STEP 3: Find the diameter using two BFS traversals.
        //
        // Time Complexity: O(V + E)
        // Space Complexity: O(V + E)

        return findDiameter(n, adj);
    }


private:

    // Function to find the diameter using two BFS traversals.
    //
    // First BFS:
    // Find a farthest node from an arbitrary starting node (0).
    //
    // Second BFS:
    // Start from that farthest node and find the maximum distance.
    // This maximum distance is the tree diameter.
    //
    // Time Complexity: O(V + E)
    // Space Complexity: O(V + E)

    int findDiameter(
        int n,
        unordered_map<int, vector<int>>& adj
    ) {

        // BFS 1: Find the farthest node from node 0.
        //
        // Time Complexity: O(V + E)
        // Space Complexity: O(V)

        auto [farthestNode, _] =
            findFarthestNode(n, adj, 0);


        // BFS 2: Find the farthest node from the first BFS result.
        // The distance obtained is the diameter.
        //
        // Time Complexity: O(V + E)
        // Space Complexity: O(V)

        auto [_, diameter] =
            findFarthestNode(n, adj, farthestNode);

        return diameter;
    }


    // BFS helper function:
    // Returns {farthestNode, maximumDistance}.
    //
    // Time Complexity: O(V + E)
    // Space Complexity: O(V)

    pair<int, int> findFarthestNode(
        int n,
        unordered_map<int, vector<int>>& adj,
        int sourceNode
    ) {

        // STEP 1: Initialize the BFS queue and visited array.
        //
        // Time Complexity: O(1) for queue initialization.
        // Space Complexity: O(V) for the visited array.

        queue<int> que;
        vector<bool> visited(n, false);


        // STEP 2: Insert the source node into the queue.
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        que.push(sourceNode);
        visited[sourceNode] = true;


        // Initialize the maximum distance and farthest node.
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        int maximumDistance = 0;
        int farthestNode = sourceNode;


        // STEP 3: Perform BFS level by level.
        //
        // Every vertex is inserted into and removed from
        // the queue at most once.
        //
        // Every adjacency-list entry is examined once.
        //
        // Time Complexity: O(V + E)
        // Space Complexity: O(V) for the queue.

        while (!que.empty()) {

            // Get the number of nodes at the current BFS level.
            //
            // Time Complexity: O(1)

            int size = que.size();


            // Process all nodes at the current level.
            //
            // Across the entire BFS, every node is processed once.

            for (int i = 0; i < size; ++i) {

                int currentNode = que.front();
                que.pop();


                // Update the farthest node.
                //
                // Since BFS explores level by level,
                // the last processed node belongs to
                // the farthest level.
                //
                // Time Complexity: O(1)

                farthestNode = currentNode;


                // Explore all neighbours of the current node.
                //
                // Each adjacency-list entry is checked once
                // throughout the BFS.
                //
                // Time Complexity: O(degree of currentNode)

                for (int neighbor : adj[currentNode]) {

                    if (!visited[neighbor]) {

                        // Mark the neighbour as visited.
                        //
                        // Time Complexity: O(1) per neighbour.

                        visited[neighbor] = true;


                        // Add the neighbour to the BFS queue.
                        //
                        // Time Complexity: O(1) per insertion.

                        que.push(neighbor);
                    }
                }
            }


            // Increase distance after completing one BFS level.
            //
            // Time Complexity: O(1) per level.
            // Total across BFS: O(V).

            if (!que.empty()) {
                maximumDistance++;
            }
        }


        // STEP 4: Return the farthest node and its distance.
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        return {farthestNode, maximumDistance};
    }
};


// FINAL COMPLEXITY:
//
// Building adjacency list: O(E)
//
// First BFS: O(V + E)
// Second BFS: O(V + E)
//
// Overall Time Complexity: O(V + E)
//
// Overall Space Complexity: O(V + E)
// Includes adjacency list, visited array and BFS queue.

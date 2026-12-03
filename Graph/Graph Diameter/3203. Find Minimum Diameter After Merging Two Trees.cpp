
/**********************************************************************
    Approach: BFS (Two Traversals)

    Time Complexity: O(V + E)
    Space Complexity: O(V + E)

    V = Number of vertices
    E = Number of edges
**********************************************************************/

class Solution {
public:

    // STEP 1: BFS to find the farthest node from a given source.
    //
    // Returns:
    // {farthestNode, maximumDistance}
    //
    // BFS explores the tree level by level.
    //
    // Time Complexity: O(V + E)
    // Space Complexity: O(V)

    pair<int, int> BFS(
        unordered_map<int, vector<int>>& adj,
        int source
    ) {

        // Initialize the BFS queue.
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        queue<int> que;
        que.push(source);


        // Maintain visited nodes to avoid revisiting vertices.
        // Time Complexity: O(1) for initialization.
        // Space Complexity: O(V).

        unordered_map<int, bool> visited;
        visited[source] = true;


        // Initialize the distance and farthest node.
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        int distance = 0;
        int farthestNode = source;


        // STEP 2: Perform BFS level by level.
        //
        // Every vertex is visited once.
        // Every edge is explored at most twice in an undirected graph.
        //
        // Time Complexity: O(V + E)
        // Space Complexity: O(V)

        while (!que.empty()) {

            // Number of nodes at the current BFS level.
            // Time Complexity: O(1)

            int size = que.size();


            // Process all nodes at the current level.
            //
            // Every node is processed exactly once.

            while (size--) {

                int curr = que.front();
                que.pop();


                // Update the farthest node.
                //
                // BFS processes nodes level by level.
                // Therefore, the last processed node
                // belongs to the farthest level.
                //
                // Time Complexity: O(1)

                farthestNode = curr;


                // Explore all neighbours of the current node.
                //
                // Total across the entire BFS:
                // O(V + E)

                for (auto& nbr : adj[curr]) {

                    // Visit only unvisited neighbours.
                    //
                    // Time Complexity: O(1) average per lookup.

                    if (!visited[nbr]) {

                        visited[nbr] = true;

                        // Insert neighbour into the BFS queue.
                        // Time Complexity: O(1)

                        que.push(nbr);
                    }
                }
            }


            // Increase distance after completing one BFS level.
            //
            // Time Complexity: O(1) per level.
            // Total: O(V).

            if (!que.empty()) {
                distance++;
            }
        }


        // Return the farthest vertex and its distance.
        // Time Complexity: O(1)

        return {farthestNode, distance};
    }


    // STEP 3: Calculate the diameter of a tree using two BFS calls.
    //
    // First BFS:
    // Start from an arbitrary node (0) and find a farthest node.
    //
    // Second BFS:
    // Start from that farthest node and find the maximum distance.
    // This maximum distance is the tree diameter.
    //
    // Time Complexity: O(V + E)
    // Space Complexity: O(V + E)
    //
    // Note: adj is passed by reference to avoid copying the graph.

    int findDiameter(
        unordered_map<int, vector<int>>& adj
    ) {

        // BFS 1: Find the farthest node from node 0.
        //
        // Time Complexity: O(V + E)

        auto [farthestNode, dist] = BFS(adj, 0);


        // BFS 2: Find the farthest node from the first BFS result.
        //
        // The distance returned by this BFS is the diameter.
        //
        // Time Complexity: O(V + E)

        auto [otherEndNode, diameter] = BFS(adj, farthestNode);

        return diameter;
    }


    // STEP 4: Build the adjacency list for a tree.
    //
    // Since the tree is undirected, every edge (u, v)
    // is stored in both directions:
    // u -> v and v -> u.
    //
    // Time Complexity: O(E)
    // Space Complexity: O(V + E)

    unordered_map<int, vector<int>> buildAdj(
        vector<vector<int>>& edges
    ) {

        unordered_map<int, vector<int>> adj;

        for (auto& edge : edges) {

            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        return adj;
    }


    // STEP 5: Find the minimum possible diameter after merging two trees.
    //
    // Time Complexity: O(V1 + E1 + V2 + E2)
    // Space Complexity: O(V1 + E1 + V2 + E2)

    int minimumDiameterAfterMerge(
        vector<vector<int>>& edges1,
        vector<vector<int>>& edges2
    ) {

        // Build adjacency lists for both trees.
        //
        // Time Complexity: O(E1 + E2)
        // Space Complexity: O(V1 + E1 + V2 + E2)

        unordered_map<int, vector<int>> adj1 = buildAdj(edges1);
        unordered_map<int, vector<int>> adj2 = buildAdj(edges2);


        // Calculate the diameter of the first tree.
        //
        // Time Complexity: O(V1 + E1)

        int d1 = findDiameter(adj1);


        // Calculate the diameter of the second tree.
        //
        // Time Complexity: O(V2 + E2)

        int d2 = findDiameter(adj2);


        // STEP 6: Calculate the minimum possible diameter
        // when connecting the two trees.
        //
        // Radius of a tree = ceil(diameter / 2)
        //
        // The optimal strategy is to connect the centers
        // of both trees.
        //
        // (d1 + 1) / 2 = ceil(d1 / 2)
        // (d2 + 1) / 2 = ceil(d2 / 2)
        //
        // The resulting diameter through the new edge:
        //
        // combined = radius1 + radius2 + 1
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        int combined = (d1 + 1) / 2 + (d2 + 1) / 2 + 1;


        // STEP 7: Return the maximum among:
        //
        // 1. Diameter of the first tree.
        // 2. Diameter of the second tree.
        // 3. Diameter of the path connecting both trees.
        //
        // The merged tree must preserve the original
        // paths within both trees.
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        return max({d1, d2, combined});
    }
};


// FINAL COMPLEXITY:
//
// Let:
// V1, E1 = Vertices and edges in Tree 1.
// V2, E2 = Vertices and edges in Tree 2.
//
// Overall Time Complexity:
// O(V1 + E1 + V2 + E2)
//
// Overall Space Complexity:
// O(V1 + E1 + V2 + E2)


// final code

class Solution {
public:
    pair<int, int> BFS(unordered_map<int, vector<int>>& adj, int src) {

        queue<int> que;
        que.push(src);

        unordered_map<int, bool> visited;
        visited[src] = true;

        int distance = 0;
        int farthestNode = src;


        while(!que.empty()) {
             
             int t = que.size();
             
            while(t-- ) {
               int curr = que.front();
               que.pop();


               farthestNode  = curr;

               for(int v : adj[curr]) {
                if(!visited[v]) {
                    visited[v] = true;
                    que.push(v);
                }
               } 
            }

            if(!que.empty()) distance++;
        }

        return {farthestNode, distance} ;
    }
    unordered_map<int, vector<int>> buildAdj(vector<vector<int>>& edges ) {
        unordered_map<int, vector<int>> adj;
        for(auto& edge : edges) 
        {   
            int u  = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        return adj;
    }

    int findDiameter(unordered_map<int, vector<int>>& adj ) {

        auto [farthestNode, distance] = BFS(adj, 0);

        auto [otherEndNode, diameter] = BFS(adj, farthestNode);

        return diameter;
    }
    int minimumDiameterAfterMerge(vector<vector<int>>& edges1, vector<vector<int>>& edges2) {
        
        unordered_map<int, vector<int>> adj1 = buildAdj(edges1);
        unordered_map<int, vector<int>> adj2 = buildAdj(edges2);

        int d1 = findDiameter(adj1);
        int d2 = findDiameter(adj2);

        int combined = ceil(d1/2.0) + ceil(d2/2.0) + 1 ;

        return max({d1, d2, combined});
    }
};
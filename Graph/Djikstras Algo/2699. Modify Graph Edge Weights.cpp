
class Solution {
public:

    // long long is used for path distances to avoid integer overflow.
    typedef long long ll;

    // Large positive weight assigned to unused unknown edges.
    // The problem allows weights up to 2 * 10^9.
    const int LARGE_VALUE = 2e9;

    // Pair format:
    // {distance, node}
    typedef pair<ll, ll> P;


    // ---------------------------------------------------------
    // DIJKSTRA'S ALGORITHM
    // Finds the shortest distance from src to dest.
    // Edges with weight -1 are ignored.
    // ---------------------------------------------------------
    ll DijkstraAlgo(
        vector<vector<int>>& edges,
        int n,
        int src,
        int dest
    ) {

        // STEP 1: BUILD THE GRAPH.
        // Adjacency list:
        // adj[u] = {{v, weight}, ...}
        unordered_map<ll, vector<pair<ll, ll>>> adj;

        for (vector<int>& edge : edges) {

            // Ignore edges whose weight is still unknown (-1).
            if (edge[2] != -1) {

                int u = edge[0];
                int v = edge[1];
                int wt = edge[2];

                // The graph is undirected, so add both directions.
                adj[u].push_back({v, wt});
                adj[v].push_back({u, wt});
            }
        }


        // STEP 2: INITIALIZE DIJKSTRA.
        
        // Min-heap stores {current distance, current node}.
        // The node with the smallest distance is processed first.
        priority_queue<P, vector<P>, greater<P>> pq;

        // result[i] stores the shortest known distance
        // from src to node i.
        vector<ll> result(n, LLONG_MAX);

        // Distance from source to itself is zero.
        result[src] = 0;

        // Initially, insert the source into the priority queue.
        pq.push({0, src});


        // STEP 3: PROCESS THE PRIORITY QUEUE.
        while (!pq.empty()) {

            // Extract the node having the smallest distance.
            ll currDist = pq.top().first;
            ll currNode = pq.top().second;

            // Remove this entry from the heap.
            pq.pop();


            // IMPORTANT:
            // A node can enter the priority queue multiple times.
            // If this entry has an outdated distance, skip it.
            if (currDist > result[currNode]) {
                continue;
            }


            // Explore all neighbours of the current node.
            for (auto& [nbr, wt] : adj[currNode]) {

                // Calculate the distance through the current node.
                ll newDist = currDist + wt;

                // If this path is shorter, update the distance.
                if (result[nbr] > newDist) {

                    // Store the improved shortest distance.
                    result[nbr] = newDist;

                    // Push the updated distance and neighbour.
                    pq.push({newDist, nbr});
                }
            }
        }


        // Return the shortest distance from src to dest.
        // If unreachable, result[dest] remains LLONG_MAX.
        return result[dest];
    }


    // ---------------------------------------------------------
    // MAIN FUNCTION
    // Assigns weights to unknown edges so that the shortest
    // path from source to destination becomes exactly target.
    // ---------------------------------------------------------
    vector<vector<int>> modifiedGraphEdges(
        int n,
        vector<vector<int>>& edges,
        int source,
        int destination,
        int target
    ) {

        // STEP 1:
        // Find the shortest path using only edges with known weights.
        //
        // All edges having weight -1 are ignored by Dijkstra.
        ll currShortestDist = DijkstraAlgo(
            edges, n, source, destination
        );


        // CASE 1:
        // If the existing shortest path is already smaller than target,
        // we cannot increase its length by modifying unknown edges.
        //
        // This path contains only fixed-weight edges, so it cannot
        // be changed by assigning weights to unknown edges.
        if (currShortestDist < target) {
            return {};
        }


        // CASE 2:
        // If the existing shortest path is exactly target,
        // we have already achieved the required shortest distance.
        //
        // All unknown edges can be assigned a very large weight
        // so that they do not create a shorter path.
        bool matchedTarget = (currShortestDist == target);


        // STEP 2:
        // Process every edge whose weight is unknown (-1).
        for (vector<int>& edge : edges) {

            // Only modify edges with unknown weights.
            if (edge[2] == -1) {

                // If the target distance was already achieved,
                // assign a very large weight to this edge.
                //
                // Otherwise, assign the minimum allowed weight (1)
                // to explore whether this edge can help create
                // a path whose distance is target.
                edge[2] = (matchedTarget == true)
                            ? LARGE_VALUE
                            : 1;


                // If target has not yet been achieved,
                // recompute the shortest path after assigning weight 1.
                if (matchedTarget != true) {

                    ll newShortestDist = DijkstraAlgo(
                        edges, n, source, destination
                    );


                    // If the new shortest distance is <= target,
                    // this edge has allowed us to reach or go below
                    // the required distance.
                    if (newShortestDist <= target) {

                        // Mark that we have found the edge
                        // where we can adjust the path length.
                        matchedTarget = true;


                        // Increase the current edge's weight by
                        // the exact difference between target
                        // and the newly calculated shortest distance.
                        //
                        // This makes the shortest distance exactly target.
                        edge[2] += (target - newShortestDist);
                    }
                }
            }
        }


        // STEP 3:
        // If no assignment could achieve the required distance,
        // return an empty array.
        if (matchedTarget == false) {
            return {};
        }


        // All unknown edges have now been assigned positive weights.
        // Return the modified edges.
        return edges;
    }
};


class Solution {
public:
    vector<vector<int>> modifiedGraphEdges(
        int n,
        vector<vector<int>>& edges,
        int source,
        int destination,
        int target
    ) {
        int m = edges.size();

        // id[u][v] stores the index of the edge connecting u and v.
        // -1 means no edge exists between these vertices.
        static int id[100][100];

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                id[i][j] = -1;
            }
        }

        // Build the edge-index matrix for the undirected graph.
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];

            id[u][v] = id[v][u] = i;
        }

        const long long INF = LLONG_MAX / 4;

        // dis[0]: distances from the first Dijkstra pass.
        // dis[1]: distances from the second Dijkstra pass.
        long long dis[2][100];

        for (int k = 0; k < 2; k++) {
            for (int i = 0; i < n; i++) {
                dis[k][i] = INF;
            }
        }

        // Both Dijkstra passes start from the source.
        dis[0][source] = 0;
        dis[1][source] = 0;

        long long delta = 0;

        // Run Dijkstra twice.
        for (int k = 0; k < 2; k++) {

            // Tracks vertices whose shortest distances are finalized.
            bool vis[100] = {};

            while (true) {

                // Find the unvisited vertex having minimum distance.
                int x = -1;

                for (int i = 0; i < n; i++) {
                    if (!vis[i] &&
                        (x == -1 || dis[k][i] < dis[k][x])) {
                        x = i;
                    }
                }

                // No reachable unvisited vertex remains.
                if (x == -1 || dis[k][x] >= INF) {
                    break;
                }

                vis[x] = true;

                // Examine every possible neighbor of x.
                for (int y = 0; y < n; y++) {

                    int e = id[x][y];

                    // No edge exists between x and y.
                    if (e == -1) {
                        continue;
                    }

                    // Temporarily treat an unknown edge as weight 1.
                    long long wt =
                        (edges[e][2] == -1) ? 1 : edges[e][2];

                    // During the second pass, dynamically assign
                    // a larger weight to an unknown edge if required.
                    if (k == 1 && edges[e][2] == -1) {

                        long long w =
                            delta + dis[0][y] - dis[1][x];

                        // Never decrease the minimum allowed weight.
                        if (w > wt) {
                            edges[e][2] = wt = w;
                        }
                    }

                    // Standard Dijkstra relaxation.
                    dis[k][y] = min(
                        dis[k][y],
                        dis[k][x] + wt
                    );
                }
            }

            // After the first Dijkstra pass, calculate
            // how much extra distance is needed.
            if (k == 0) {

                delta = target - dis[0][destination];

                // Even the minimum possible path is too long.
                if (delta < 0) {
                    return {};
                }
            }
        }

        // If the shortest distance is still below target,
        // the required target distance was not achieved.
        if (dis[1][destination] < target) {
            return {};
        }

        // Give all remaining unknown edges their minimum weight.
        for (auto& e : edges) {
            if (e[2] == -1) {
                e[2] = 1;
            }
        }

        return edges;
    }
};

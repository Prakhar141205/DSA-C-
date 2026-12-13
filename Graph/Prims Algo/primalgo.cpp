class Solution {
public:

    int spanningTree(int V, vector<vector<int>> adj[]) {

        // Stores {weight, node}
        // Min-heap: smallest weight comes first
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        // Start from vertex 0 with weight 0
        pq.push({0, 0});

        // Tracks vertices already included in MST
        vector<bool> inMST(V, false);

        int sum = 0;

        while (!pq.empty()) {

            // Get minimum-weight candidate
            // TC: O(log E) for pop
            auto p = pq.top();
            pq.pop();

            int wt = p.first;
            int node = p.second;

            // If already included, skip it
            if (inMST[node])
                continue;

            // Include this vertex in MST
            inMST[node] = true;

            // Add selected edge weight
            sum += wt;

            // Explore all adjacent vertices
            for (auto &tmp : adj[node]) {

                int neighbor = tmp[0];
                int neighbor_wt = tmp[1];

                // Consider only unvisited vertices
                if (!inMST[neighbor]) {

                    // Add candidate to min-heap
                    // TC: O(log E) per insertion
                    pq.push({neighbor_wt, neighbor});
                }
            }
        }

        return sum;
    }
};

/*
    TIME COMPLEXITY:

    1. Initialize inMST array = O(V).

    2. Every vertex is added to MST at most once.

    3. Every adjacency-list entry is examined once.
       For an undirected graph, total entries = 2E.

    4. Each entry can cause a priority queue insertion.
       At most O(E) insertions.

    5. Each insertion and removal costs O(log E).

    Total TC = O(V + E log E)
             = O(E log V) for a connected graph.

    SPACE COMPLEXITY:

    1. inMST array = O(V).
    2. Priority queue = O(E) in the worst case.

    Auxiliary SC = O(V + E).
*/
class Solution {
    typedef pair<int, int> P;

public:
    int spanningTree(int V, vector<vector<int>> adj[]) {

        // Min-heap stores {weight, node}
        priority_queue<P, vector<P>, greater<P>> pq;

        // Start from vertex 0
        pq.push({0, 0});

        // Tracks vertices already included in MST
        vector<bool> inMST(V, false);

        int sum = 0;

        while (!pq.empty()) {

            // Get minimum-weight candidate
            // TC: O(log E) for pop operation
            auto p = pq.top();
            pq.pop();

            int wt = p.first;
            int node = p.second;

            // Skip if vertex is already included
            if (inMST[node])
                continue;

            // Include vertex in MST
            inMST[node] = true;

            // Add selected edge weight
            sum += wt;

            // Explore all adjacent vertices
            for (auto &tmp : adj[node]) {

                int neighbor = tmp[0];
                int neighbor_wt = tmp[1];

                if (!inMST[neighbor]) {

                    // Insert candidate edge
                    // TC: O(log E) per insertion
                    pq.push({neighbor_wt, neighbor});
                }
            }
        }

        return sum;
    }
};

/*
    TIME COMPLEXITY:

    1. Every vertex is added to MST at most once.
    2. Every adjacency-list edge is examined once
       (for an undirected graph, 2E adjacency entries).
    3. Each examined edge can cause a priority_queue insertion.
    4. There can be O(E) insertions and removals.
    5. Each insertion/removal takes O(log E).

    Overall TC = O(V + E log E)
               = O(E log V) for a connected graph.

    SPACE COMPLEXITY:

    1. inMST array = O(V).
    2. Priority queue = O(E) in the worst case.

    Overall Auxiliary SC = O(V + E).
    Adjacency list is input storage and is not counted.
*/

// Finds the unvisited vertex with minimum key
int minKey(int V, const vector<bool>& inMST,
           const vector<int>& key) {

    int minValue = INT_MAX;
    int min_index = -1;

    // Check all vertices
    // TC: O(V)
    for (int v = 0; v < V; v++) {

        if (!inMST[v] && key[v] < minValue) {
            min_index = v;
            minValue = key[v];
        }
    }

    return min_index;
}

int spanningTree(int V, int E, vector<vector<int>>& graph) {

    vector<int> key(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> inMST(V, false);

    // Start from vertex 0
    key[0] = 0;

    // We need to select all V vertices
    for (int count = 0; count < V; count++) {

        // Find minimum-key unvisited vertex
        // TC: O(V)
        int u = minKey(V, inMST, key);

        inMST[u] = true;

        // Check all possible vertices
        // TC: O(V) for each selected vertex
        for (int v = 0; v < V; v++) {

            if (graph[u][v] != 0 &&
                !inMST[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    int sum = 0;

    // Add MST edge weights
    // TC: O(V)
    for (int i = 0; i < V; i++) {
        sum += key[i];
    }

    return sum;
}

/*
    TIME COMPLEXITY:

    1. Outer loop executes V times.
    2. minKey() scans all V vertices.
       Cost = O(V) per iteration.
    3. Updating adjacent vertices scans V entries.
       Cost = O(V) per iteration.
    4. Calculating final sum takes O(V).

    Total TC = V * (O(V) + O(V)) + O(V)

             = O(V^2).

    SPACE COMPLEXITY:

    1. key[] = O(V).
    2. parent[] = O(V).
    3. inMST[] = O(V).

    Overall Auxiliary SC = O(V).

    Note: Adjacency matrix requires O(V^2) input storage.
*/

class Solution {
public:

    vector<int> parent, size;

    // Finds representative of a set
    int find(int x) {

        // Base case
        if (parent[x] == x)
            return x;

        // Path compression
        // Amortized TC: O(alpha(V))
        return parent[x] = find(parent[x]);
    }

    // Combines two different sets
    void unite(int x, int y) {

        int px = find(x);
        int py = find(y);

        if (px == py)
            return;

        // Union by size
        // TC: O(1), excluding find operations
        if (size[px] < size[py])
            swap(px, py);

        parent[py] = px;
        size[px] += size[py];
    }

    int spanningTree(int V, vector<vector<int>> adj[]) {

        // Store edges as {weight, u, v}
        vector<tuple<int, int, int>> edges;

        // Extract all edges
        // TC: O(V + E)
        for (int u = 0; u < V; u++) {

            for (auto &e : adj[u]) {

                int v = e[0];
                int wt = e[1];

                // Avoid duplicate undirected edges
                if (u < v)
                    edges.push_back({wt, u, v});
            }
        }

        // Sort all edges by weight
        // TC: O(E log E)
        sort(edges.begin(), edges.end());

        // Initialize DSU
        // TC: O(V)
        parent.resize(V);
        size.assign(V, 1);

        for (int i = 0; i < V; i++)
            parent[i] = i;

        int sum = 0;
        int edgesUsed = 0;

        for (auto &[wt, u, v] : edges) {

            // Find both representatives
            // TC: O(alpha(V)) amortized
            if (find(u) != find(v)) {

                // Include edge in MST
                sum += wt;

                // Merge components
                // TC: O(alpha(V)) amortized
                unite(u, v);

                edgesUsed++;

                // MST needs exactly V-1 edges
                if (edgesUsed == V - 1)
                    break;
            }
        }

        return sum;
    }
};

/*
    TIME COMPLEXITY:

    1. Extract edges from adjacency list = O(V + E).
    2. Sort E edges = O(E log E).
    3. Process edges using DSU:
       At most O(E) find/union operations.
       Each takes O(alpha(V)) amortized.
       Total = O(E * alpha(V)).

    Overall TC = O(V + E + E log E + E alpha(V))

               = O(E log E).

    SPACE COMPLEXITY:

    1. Edge list = O(E).
    2. parent[] = O(V).
    3. size[] = O(V).

    Overall Auxiliary SC = O(V + E).

    alpha(V) = Inverse Ackermann function.
    It grows extremely slowly and is practically constant.
*/

class Solution {
public:
    int spanningTree(int V, vector<vector<int>> adj[]) {

        vector<int> key(V, INT_MAX);
        vector<bool> inMST(V, false);

        // Stores {weight, node} in sorted order
        set<pair<int, int>> st;

        key[0] = 0;
        st.insert({0, 0});

        int sum = 0;

        while (!st.empty()) {

            // Smallest element
            // TC: O(1)
            auto it = st.begin();

            int wt = it->first;
            int node = it->second;

            // Remove minimum element
            // TC: O(log V)
            st.erase(it);

            if (inMST[node])
                continue;

            inMST[node] = true;
            sum += wt;

            for (auto &e : adj[node]) {

                int neighbor = e[0];
                int edgeWt = e[1];

                if (!inMST[neighbor] &&
                    edgeWt < key[neighbor]) {

                    // Remove old candidate
                    // TC: O(log V)
                    if (key[neighbor] != INT_MAX)
                        st.erase({key[neighbor], neighbor});

                    key[neighbor] = edgeWt;

                    // Insert improved candidate
                    // TC: O(log V)
                    st.insert({edgeWt, neighbor});
                }
            }
        }

        return sum;
    }
};

/*
    TIME COMPLEXITY:

    1. Every vertex is inserted into the set initially
       or after a key update.
    2. Set contains at most O(V) elements because
       we erase the previous candidate before inserting
       the updated candidate.
    3. Each set insertion/deletion takes O(log V).
    4. Every adjacency entry is examined once.

    Overall TC = O(E log V + V log V)

               = O(E log V) for a connected graph.

    SPACE COMPLEXITY:

    1. key[] = O(V).
    2. inMST[] = O(V).
    3. Set = O(V).

    Overall Auxiliary SC = O(V).
*/
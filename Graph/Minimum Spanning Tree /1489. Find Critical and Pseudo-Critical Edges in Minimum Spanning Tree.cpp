// ORGANIZED C++ MST APPROACHES
// Each approach is a separate submission.
// The repeated Solution classes are alternatives: compile/submit ONE approach at a time.


// ==============================================================================
// PROBLEM 1: LEETCODE 1489 — FIND CRITICAL AND PSEUDO-CRITICAL EDGES IN MST
// ==============================================================================


// ------------------------------------------------------------------------
// APPROACH 1: KRUSKAL + DSU (SKIP/FORCE EDGE)
// ------------------------------------------------------------------------

***************************************** C++ *****************************************
//Using Union Find + Kruskal's. T.C : ElogE + E*@ + E*E*@ - Explained in the video above
class Solution {
public:
    int N;
    class UnionFind {
        public:
            vector<int> parent;
            vector<int> rank;

            UnionFind(int n) {
                parent.resize(n);
                rank.resize(n, 0);
                for (int i = 0; i < n; i++) {
                    parent[i] = i;
                }
            }    
        
            int find (int x) {
                if (x == parent[x]) 
                    return x;

                return parent[x] = find(parent[x]);
            }

            void Union (int x, int y) {
                int x_parent = find(x);
                int y_parent = find(y);

                if (x_parent == y_parent) 
                    return;

                if(rank[x_parent] > rank[y_parent]) {
                    parent[y_parent] = x_parent;
                } else if(rank[x_parent] < rank[y_parent]) {
                    parent[x_parent] = y_parent;
                } else {
                    parent[x_parent] = y_parent;
                    rank[y_parent]++;
                }
            }
    };
    
    int Kruskal(vector<vector<int>> &vec, int skip_edge, int force_edge) {

        int sum = 0;
        UnionFind uf(N);
        
        if(force_edge != -1) {
            uf.Union(vec[force_edge][0], vec[force_edge][1]);
            sum += vec[force_edge][2];
        }
        
        for(int i=0; i < vec.size(); i++) {
            
            if(i == skip_edge)
                continue;
            
            int u  = vec[i][0];
            int v  = vec[i][1];
            int wt = vec[i][2];
            
            int parent_u = uf.find(u);
            int parent_v = uf.find(v);
            
            if(parent_u != parent_v) {
                uf.Union(u, v);
                sum += wt;
            }
            
        }

        //Check if all vertices are included in MST
        for(int i = 0; i < N; i++) {
            if(uf.find(i) != uf.find(0))
                return INT_MAX;
        }
        
        return sum;
    }
    
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        N = n;
        
        //since for kruskal's algo, we will sort our input by edge weight.
        //But since we need to return the index in the last
        for(int i = 0; i < edges.size(); i++) {
            edges[i].push_back(i);
        }
        
        auto comparator = [&](auto &v1, auto &v2) {
            return v1[2] < v2[2];
        };
        //Now sort based on weight
        //O(ElogE)
        sort(edges.begin(), edges.end(), comparator);
        
        
        //Find MST now
        //Find MST weight using union-find
        //O(E*@)
        int MST_WEIGHT = Kruskal(edges, -1, -1);
        
        vector<int> critical, pseudo_critical;


      //O(E*E*@)
        for(int i = 0; i < edges.size(); i++) {
          
            if(Kruskal(edges, i, -1) > MST_WEIGHT) //Skipping ith edge
                critical.push_back(edges[i][3]); 
            
            else if(Kruskal(edges, -1, i) == MST_WEIGHT) // Force add ith edge
                pseudo_critical.push_back(edges[i][3]);
        }

        return {critical, pseudo_critical};
        
    }
};


// ------------------------------------------------------------------------
// APPROACH 2: OPTIMIZED KRUSKAL + DSU (COUNT V-1 EDGES)
// ------------------------------------------------------------------------

//Approach-2 (Better Kruskal's Function)
/*
If you remember, in the Kruskal's Function, in the end we checked if the graph was connected and wrote a for loop to check that as shown below : 
for(int i = 0; i<N; i++) {   
            if(uf.find(i) != uf.find(0))
                return INT_MAX;
 }

BUT BUT BUT, we can also directly check if the total edges we made from Union is equal to (V-1). 
Remember, in MST, there must be V vertices and must have (V-1) edges.
So, in Kruskal's function, whenever you do Union, just count the edges you draw.

So, simply replace the for loop with : 
if(edgesConnected != N-1)
            return INT_MAX;

Full code below :
*/
class Solution {
public:
    int N;
    class UnionFind {
        public:
            vector<int> parent;
            vector<int> rank;

            UnionFind(int n) {
                parent.resize(n);
                rank.resize(n, 0);
                for (int i = 0; i < n; i++) {
                    parent[i] = i;
                }
            }    
        
            int find (int x) {
                if (x == parent[x]) 
                    return x;

                return parent[x] = find(parent[x]);
            }

            bool Union (int x, int y) {
                int x_parent = find(x);
                int y_parent = find(y);

                if (x_parent == y_parent) 
                    return false;

                if(rank[x_parent] > rank[y_parent]) {
                    parent[y_parent] = x_parent;
                } else if(rank[x_parent] < rank[y_parent]) {
                    parent[x_parent] = y_parent;
                } else {
                    parent[x_parent] = y_parent;
                    rank[y_parent]++;
                }
                return true;
            }
    };
    
    int Kruskal(vector<vector<int>> &vec, int skip_edge, int add_edge) {

        int sum = 0;
        
        UnionFind uf(N);
        int edgesConnected = 0;
        
        if(add_edge != -1) {
            uf.Union(vec[add_edge][0], vec[add_edge][1]);
            sum += vec[add_edge][2];
            edgesConnected++;
        }
        
        //E
        
        for(int i = 0; i<vec.size(); i++) {
            
            if(i == skip_edge)
                continue;
            
            int u  = vec[i][0];
            int v  = vec[i][1];
            int wt = vec[i][2];
            //O(@)
            int parent_u = uf.find(u);
            int parent_v = uf.find(v);
            
            if(parent_u != parent_v) {
                uf.Union(u, v);
                edgesConnected++;
                sum += wt;
            }
            
        }

        if(edgesConnected != N-1)
            return INT_MAX;
        
        return sum;
    }
    
    vector<vector<int>> findCriticalAndPseudoCriticalEdges(int n, vector<vector<int>>& edges) {
        N = n;
        for(int i = 0; i<edges.size(); i++) {
            edges[i].push_back(i);  
        }
        
        auto lambda = [&](vector<int>& vec1, vector<int>& vec2) {
            return vec1[2] < vec2[2];
        };
        //ElogE
        sort(begin(edges), end(edges), lambda);
        
        
        int MST_WEIGHT = Kruskal(edges, -1, -1);

        vector<int> critical;
        vector<int> pseudo_critical;
        
        
        //E*E*@
        for(int i = 0; i<edges.size(); i++) {
            
            if(Kruskal(edges, i, -1) > MST_WEIGHT) { //skipping ith edge
                critical.push_back(edges[i][3]);
            }
            
            else if(Kruskal(edges, -1, i) == MST_WEIGHT) { //Force add this ith edge
                pseudo_critical.push_back(edges[i][3]);
            }
            
        }
        
        
        return {critical, pseudo_critical};
        
    }
};


class Solution {
public:
    using P = pair<int, int>; // {weight, node}

    int prim(int n, vector<vector<int>>& edges,
             int skipEdge, int forceEdge) {

        // Build adjacency list, excluding the skipped edge.
        vector<vector<P>> adj(n);

        for (int i = 0; i < edges.size(); i++) {
            if (i == skipEdge) continue;

            int u = edges[i][0];
            int v = edges[i][1];
            int wt = edges[i][2];

            adj[u].push_back({wt, v});
            adj[v].push_back({wt, u});
        }

        priority_queue<P, vector<P>, greater<P>> pq;

        vector<bool> inMST(n, false);

        int sum = 0;
        int count = 0;

        // Helper to insert edges from an included vertex.
        auto addEdges = [&](int node) {
            for (auto& [wt, neighbor] : adj[node]) {
                if (!inMST[neighbor]) {
                    pq.push({wt, neighbor});
                }
            }
        };

        // CASE 1: Force an edge into the MST.
        if (forceEdge != -1) {

            int u = edges[forceEdge][0];
            int v = edges[forceEdge][1];
            int wt = edges[forceEdge][2];

            // Include the forced edge.
            sum += wt;

            inMST[u] = true;
            inMST[v] = true;

            count = 2;

            // Explore from both endpoints.
            addEdges(u);
            addEdges(v);
        }

        // CASE 2: Normal Prim's algorithm.
        else {
            inMST[0] = true;
            count = 1;

            addEdges(0);
        }

        // Continue until all vertices are included.
        while (!pq.empty() && count < n) {

            auto [wt, node] = pq.top();
            pq.pop();

            // Ignore already included vertices.
            if (inMST[node]) continue;

            inMST[node] = true;
            sum += wt;
            count++;

            addEdges(node);
        }

        // Graph is disconnected under the given condition.
        if (count != n) return INT_MAX;

        return sum;
    }

    vector<vector<int>> findCriticalAndPseudoCriticalEdges(
        int n, vector<vector<int>>& edges) {

        int m = edges.size();

        // Calculate original MST weight.
        int mstWeight = prim(n, edges, -1, -1);

        vector<int> critical;
        vector<int> pseudoCritical;

        for (int i = 0; i < m; i++) {

            // Approach 1: Skip the current edge.
            if (prim(n, edges, i, -1) > mstWeight) {
                critical.push_back(i);
            }

            // Approach 2: Force the current edge.
            else if (prim(n, edges, -1, i) == mstWeight) {
                pseudoCritical.push_back(i);
            }
        }

        return {critical, pseudoCritical};
    }
};



class Solution {
public:
    using P = pair<int, int>; // {weight, node}

    int prim(int n, vector<vector<int>>& edges,
             int skipEdge, int forceEdge) {

        // Build adjacency list, excluding the skipped edge.
        vector<vector<P>> adj(n);

        for (int i = 0; i < edges.size(); i++) {

            if (i == skipEdge) continue;

            int u = edges[i][0];
            int v = edges[i][1];
            int wt = edges[i][2];

            adj[u].push_back({wt, v});
            adj[v].push_back({wt, u});
        }

        priority_queue<P, vector<P>, greater<P>> pq;

        vector<bool> inMST(n, false);

        int sum = 0;
        int count = 0;

        // Insert all outgoing edges of an included vertex.
        auto addEdges = [&](int node) {

            for (auto& [wt, neighbor] : adj[node]) {

                if (!inMST[neighbor]) {
                    pq.push({wt, neighbor});
                }
            }
        };

        // CASE 1: Force an edge into MST.
        if (forceEdge != -1) {

            int u = edges[forceEdge][0];
            int v = edges[forceEdge][1];
            int wt = edges[forceEdge][2];

            // Include the forced edge.
            sum += wt;

            inMST[u] = true;
            inMST[v] = true;

            count = 2;

            // Explore from both endpoints.
            addEdges(u);
            addEdges(v);
        }

        // CASE 2: Normal Prim initialization.
        else {

            inMST[0] = true;
            count = 1;

            addEdges(0);
        }

        // Continue until all vertices are included.
        while (!pq.empty() && count < n) {

            auto [wt, node] = pq.top();
            pq.pop();

            // Ignore already included vertices.
            if (inMST[node]) continue;

            inMST[node] = true;

            sum += wt;
            count++;

            addEdges(node);
        }

        // Check whether all vertices were connected.
        if (count != n) return INT_MAX;

        return sum;
    }

    vector<vector<int>> findCriticalAndPseudoCriticalEdges(
        int n, vector<vector<int>>& edges) {

        int m = edges.size();

        // Calculate original MST weight.
        int mstWeight = prim(n, edges, -1, -1);

        vector<int> critical;
        vector<int> pseudoCritical;

        for (int i = 0; i < m; i++) {

            // Skip current edge.
            if (prim(n, edges, i, -1) > mstWeight) {

                critical.push_back(i);
            }

            // Force current edge.
            else if (prim(n, edges, -1, i) == mstWeight) {

                pseudoCritical.push_back(i);
            }
        }

        return {critical, pseudoCritical};
    }
};

/*
    TIME COMPLEXITY:

    Let V = number of vertices and E = number of edges.

    1. Building adjacency list:
       O(V + E)

    2. Every adjacency entry can be inserted into the heap.
       At most O(E) insertions.

    3. Every heap insertion and removal:
       O(log E)

    4. One execution of Prim:
       O(V + E + E log E)
       = O(V + E log E)

    5. We execute Prim:
       - Once for the original MST.
       - Once for skipping each of E edges.
       - At most once for forcing each of E edges.

       Total executions = 2E + 1.

    Overall TC:
       O(E * (V + E log E))
       = O(EV + E^2 log E)

    For a connected graph, V = O(E), so:
       O(E^2 log E)

    SPACE COMPLEXITY:

    1. Adjacency list = O(V + E)
    2. Priority queue = O(E)
    3. inMST array = O(V)

    Auxiliary SC = O(V + E)
*/


class Solution {
public:

    int prim(int n, vector<vector<int>>& edges,
             int skipEdge, int forceEdge) {

        // Build adjacency list.
        vector<vector<pair<int, int>>> adj(n);

        for (int i = 0; i < edges.size(); i++) {

            if (i == skipEdge) continue;

            int u = edges[i][0];
            int v = edges[i][1];
            int wt = edges[i][2];

            adj[u].push_back({v, wt});
            adj[v].push_back({u, wt});
        }

        vector<int> key(n, INT_MAX);
        vector<bool> inMST(n, false);

        int sum = 0;
        int count = 0;

        // Update keys of adjacent unvisited vertices.
        auto relax = [&](int u) {

            for (auto& [v, wt] : adj[u]) {

                if (!inMST[v] && wt < key[v]) {
                    key[v] = wt;
                }
            }
        };

        // CASE 1: Force an edge.
        if (forceEdge != -1) {

            int u = edges[forceEdge][0];
            int v = edges[forceEdge][1];
            int wt = edges[forceEdge][2];

            sum += wt;

            inMST[u] = true;
            inMST[v] = true;

            count = 2;

            // Update keys from both endpoints.
            relax(u);
            relax(v);
        }

        // CASE 2: Normal Prim initialization.
        else {

            key[0] = 0;
        }

        // Continue until all vertices are included.
        while (count < n) {

            int u = -1;
            int minValue = INT_MAX;

            // Find the minimum-key unvisited vertex.
            for (int i = 0; i < n; i++) {

                if (!inMST[i] && key[i] < minValue) {

                    minValue = key[i];
                    u = i;
                }
            }

            // No reachable vertex exists.
            if (u == -1) return INT_MAX;

            inMST[u] = true;

            sum += key[u];
            count++;

            // Update neighboring vertices.
            relax(u);
        }

        return sum;
    }

    vector<vector<int>> findCriticalAndPseudoCriticalEdges(
        int n, vector<vector<int>>& edges) {

        int m = edges.size();

        // Original MST weight.
        int mstWeight = prim(n, edges, -1, -1);

        vector<int> critical;
        vector<int> pseudoCritical;

        for (int i = 0; i < m; i++) {

            // Skip current edge.
            if (prim(n, edges, i, -1) > mstWeight) {

                critical.push_back(i);
            }

            // Force current edge.
            else if (prim(n, edges, -1, i) == mstWeight) {

                pseudoCritical.push_back(i);
            }
        }

        return {critical, pseudoCritical};
    }
};

/*
    TIME COMPLEXITY:

    Let V = number of vertices and E = number of edges.

    1. Building adjacency list:
       O(V + E)

    2. Outer Prim loop executes V times.

    3. Finding minimum-key vertex:
       O(V) per iteration.
       Total = O(V^2)

    4. Relaxing adjacent vertices:
       Across all iterations, O(E).

    5. One execution of Prim:
       O(V + E + V^2)
       = O(V^2 + E)

    6. Prim is executed 2E + 1 times.

    Overall TC:
       O(E * (V^2 + E))
       = O(EV^2 + E^2)

    SPACE COMPLEXITY:

    1. Adjacency list = O(V + E)
    2. key array = O(V)
    3. inMST array = O(V)

    Auxiliary SC = O(V + E)
*/
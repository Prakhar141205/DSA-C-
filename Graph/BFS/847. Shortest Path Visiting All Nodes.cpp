
/********************************************************* C++ *******************************************************/
class Solution {
public:
    
    typedef pair<int, int> P;
    
    int shortestPathLength(vector<vector<int>>& graph) {
        int n = graph.size();
        
        if(n == 1 || n == 0)
            return 0;
        
        queue<P> que;
        
        set<P> vis;
        //Instead of set, you can also use : vector<vector<bool>> visited(n, vector<bool>(finalState, false));
        //Just like done in Java code below

        int allVisitedState = (1 << n) - 1; // if all nodes visited then
            
        for(int i = 0; i < n; i++) {
            int maskValue = (1 << i);
            
            que.push({i, maskValue});
            
            vis.insert({i, maskValue});
        }
        
        int result = 0;
        
        // Implementing BFS
        while(!que.empty())  {
            
            int N = que.size();
            result++;
            while(N--) {
                
                auto curr = que.front();
                que.pop();
                
                int currNode = curr.first;
                int currMask = curr.second;
                
                for(auto &adj: graph[currNode]) {
                    int nextMask = currMask | (1 << adj);
                    
                    if(nextMask == allVisitedState)
                        return result;
                    
                    if(vis.find({adj, nextMask}) == vis.end()) {
                        vis.insert({adj, nextMask});
                        que.push({adj, nextMask});                      
                    }
                }  
            }
        }

        return -1;
    }
};

class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {

        int n = graph.size();

        // INTUITION:
        // We need to visit all n nodes.
        // Each bit represents whether a particular node is visited.
        //
        // (1 << n) gives 2^n.
        // Subtracting 1 gives a mask with all n bits set.
        //
        // Example: n = 4
        // 1 << 4 = 10000
        // 10000 - 1 = 01111
        //
        // Time: O(1)
        int fullMask = (1 << n) - 1;


        // visited[mask][node] tells us whether we have
        // already discovered this particular state.
        //
        // A state is uniquely identified by:
        // 1. Current node
        // 2. Set of visited nodes (mask)
        //
        // There are 2^n possible masks and n possible nodes.
        //
        // Total states = n * 2^n
        //
        // Space: O(n * 2^n)
        vector<vector<bool>> visited(
            1 << n,
            vector<bool>(n, false)
        );


        // Each queue element stores:
        // {current node, visited mask, distance}
        //
        // Distance represents the number of edges travelled.
        queue<tuple<int, int, int>> q;


        // MULTI-SOURCE BFS:
        //
        // We can start from any node.
        // Therefore, insert every node into the queue.
        //
        // Initially, only the starting node is visited.
        // Distance is 0 because we haven't travelled any edge.
        //
        // Time: O(n)
        for (int i = 0; i < n; i++) {

            // Mark node i as visited.
            //
            // Example:
            // If i = 2, mask = 0100.
            int mask = (1 << i);

            // Insert starting state into the queue.
            // {starting node, visited mask, distance}
            q.push({i, mask, 0});

            // Mark this state as discovered.
            visited[mask][i] = true;
        }


        // BFS:
        //
        // BFS explores states level by level.
        // Therefore, states with smaller distances
        // are processed before states with larger distances.
        while (!q.empty()) {

            // Get the front state.
            auto [node, mask, dist] = q.front();
            q.pop();


            // BASE CASE:
            //
            // If mask == fullMask, every node has been visited.
            //
            // Since BFS processes states in increasing distance,
            // this is the minimum distance.
            if (mask == fullMask) {
                return dist;
            }


            // Explore all neighbours of the current node.
            //
            // Moving from node to next costs exactly one edge.
            for (int next : graph[node]) {

                // BITMASK UPDATE:
                //
                // Set the bit corresponding to 'next' to 1.
                //
                // OR operation preserves already visited bits
                // and marks the next node as visited.
                //
                // Example:
                // mask    = 0011
                // next    = 2
                // 1 << 2  = 0100
                // newMask = 0111
                //
                // Time: O(1)
                int newMask = mask | (1 << next);


                // CHECK DUPLICATE STATE:
                //
                // If we have already reached 'next' with exactly
                // the same visited mask, there is no need to
                // process this state again.
                //
                // This prevents repeated BFS work.
                if (!visited[newMask][next]) {

                    // Mark this state as discovered.
                    visited[newMask][next] = true;

                    // Push the new state into the queue.
                    //
                    // Current node becomes 'next'.
                    // Visited mask becomes 'newMask'.
                    // Distance increases by 1.
                    q.push({
                        next,
                        newMask,
                        dist + 1
                    });
                }
            }
        }

        // For a connected graph, a valid answer always exists.
        // This return is kept as a fallback.
        return -1;
    }
};


class Solution {
public:
    int shortestPathLength(vector<vector<int>>& graph) {

        // Number of nodes.
        // Time: O(1)
        int n = graph.size();

        struct State {
            int node;
            vector<bool> visited;
            int dist;
        };

        // Stores the minimum answer found.
        // Time: O(1)
        int ans = INT_MAX;

        // Try every node as the starting node.
        // Time: O(N)
        for (int start = 0; start < n; start++) {

            // Initialize BFS queue.
            // Time: O(1)
            queue<State> q;

            // Stores all unique visited vectors for each node.
            // Maximum possible states per node = 2^N.
            // Space: O(N * 2^N) for this structure.
            vector<vector<vector<bool>>> vis(n);

            // Create initial visited vector.
            // Time: O(N)
            vector<bool> initialVisited(n, false);

            // Mark starting node as visited.
            // Time: O(1)
            initialVisited[start] = true;

            // Push initial state into queue.
            // Copying visited vector takes O(N).
            q.push({start, initialVisited, 0});

            // Store initial state.
            // Copying visited vector takes O(N).
            vis[start].push_back(initialVisited);

            // Process BFS states.
            // Maximum unique states = N * 2^N.
            while (!q.empty()) {

                // Get and remove front state.
                // Copying State takes O(N) because of visited vector.
                // Queue pop itself takes O(1).
                State curr = q.front();
                q.pop();

                // Assume all nodes are visited.
                // Time: O(1)
                bool allVisited = true;

                // Check whether every node has been visited.
                // Time: O(N)
                for (int i = 0; i < n; i++) {
                    if (!curr.visited[i]) {
                        allVisited = false;
                        break;
                    }
                }

                // If all nodes are visited, update answer.
                // Time: O(1)
                if (allVisited) {
                    ans = min(ans, curr.dist);
                    break;
                }

                // Explore all neighbors of current node.
                // Total neighbor explorations across all states:
                // O(M * 2^N), where M = number of edges.
                for (int next : graph[curr.node]) {

                    // Copy current visited vector.
                    // Time: O(N)
                    vector<bool> newVisited = curr.visited;

                    // Mark next node as visited.
                    // Time: O(1)
                    newVisited[next] = true;

                    // Check whether this exact state already exists.
                    // At most 2^N vectors can exist for this node.
                    // Each vector comparison takes O(N).
                    // Time: O(N * 2^N) in the worst case.
                    bool alreadyVisited = false;

                    for (auto &v : vis[next]) {
                        if (v == newVisited) {
                            alreadyVisited = true;
                            break;
                        }
                    }

                    // Insert only a new state.
                    if (!alreadyVisited) {

                        // Store new visited vector.
                        // Copying takes O(N).
                        vis[next].push_back(newVisited);

                        // Push new state into queue.
                        // Copying visited vector takes O(N).
                        q.push({
                            next,
                            newVisited,
                            curr.dist + 1
                        });
                    }
                }
            }
        }

        return ans;
    }
};

/*
TIME COMPLEXITY DERIVATION:

Let:
N = Number of nodes
M = Number of edges

1. Outer loop:
   We start BFS from every node.
   Time = O(N)

2. Maximum number of unique states:
   A state consists of:
   - Current node: N possibilities
   - Visited vector: 2^N possibilities

   Maximum states per BFS = N * 2^N

3. Processing each state:
   - Copying curr state: O(N)
   - Checking all visited nodes: O(N)

4. Exploring neighbors:
   Across all states, total neighbor explorations:
   O(M * 2^N)

5. Checking duplicate states:
   - At most 2^N visited vectors for a particular node.
   - Comparing two vectors takes O(N).
   - Each neighbor exploration may require O(N * 2^N).

   Total duplicate-checking time:
   O(M * N * 2^N)

6. Combining all operations for one BFS:
   O(N^2 * 2^N + M * N * 2^N)

7. We perform BFS from N starting nodes:

   TOTAL TIME COMPLEXITY:
   O(N^3 * 2^N + M * N^2 * 2^N)


SPACE COMPLEXITY:

1. vis:
   N nodes * 2^N possible states * O(N) per vector.
   Space = O(N^2 * 2^N)

2. Queue:
   Maximum O(N * 2^N) states.
   Each state stores O(N) visited information.
   Space = O(N^2 * 2^N)

3. Other variables:
   O(N)

   TOTAL SPACE COMPLEXITY:
   O(N^2 * 2^N)
*/
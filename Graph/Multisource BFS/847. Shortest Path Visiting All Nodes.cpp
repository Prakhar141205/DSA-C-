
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


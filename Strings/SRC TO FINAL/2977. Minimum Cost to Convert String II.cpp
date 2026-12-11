
class Solution {
public:
    typedef long long ll;
    typedef pair<ll, string> P ;

    ll BIG_VAL = 1e10;
    unordered_map<string, vector<pair<string, ll>>> adj;
    vector<ll> dpMemo;

    unordered_map<string, unordered_map<string, ll>> dijkstraMemo;


    string sourceStr;
    string targetStr;
    set<int> validLengths;
    ll Dijkstra(string& start, string& end) {
        
        if(dijkstraMemo[start].count(end)) {
            dijkstraMemo[start][end];

        }
        priority_queue<P, vector<P>, greater<P>> pq;
        unordered_map<string, ll > result;

        result[start] = 0;
        pq.push({0, start});

        while(!pq.empty()) {
            auto [currCost, node] = pq.top();
            pq.pop();

            if(node == end) break;

            for(auto [adjNode, edgeCost] : adj[node]) {


                if(!result.count(adjNode) or currCost + edgeCost < result[adjNode]) {
                    result[adjNode] = currCost + edgeCost;
                    pq.push({currCost+edgeCost, adjNode});
                }
            } 
        }

        ll finalCost = result.count(end) ? result[end] : BIG_VAL;
        return dijkstraMemo[start][end] = finalCost;
    } 
    ll solve(int idx) {
        if(idx >= sourceStr.size()) {
            return 0;
        }

        if(dpMemo[idx] != -1) return dpMemo[idx];

        ll minCost = BIG_VAL;

        if(sourceStr[idx] == targetStr[idx]) minCost = solve(idx+1);

        for(auto& len : validLengths) {

            if(idx+len > sourceStr.length()) {
                break;
            }

            string srcsub = sourceStr.substr(idx, len);
            string tgtsub = targetStr.substr(idx, len);

            if(!adj.count(srcsub)) continue;

            ll minPathCost = Dijkstra(srcsub, tgtsub);
            if(minPathCost == BIG_VAL) continue;

            minCost = min(minCost, minPathCost + solve(idx+len));
        }

        return dpMemo[idx]= minCost;
    }
    long long minimumCost(string source, string target, vector<string>& original, vector<string>& changed, vector<int>& cost) {
        
        sourceStr = source;
        targetStr = target;

        dpMemo.assign(10001, -1);

        for(int i=0; i<original.size(); i++) {

            adj[original[i]].push_back({changed[i], cost[i]});
            validLengths.insert(original[i].length());
        }

        ll result  = solve(0);

        return result == BIG_VAL ? -1 : result;
    }
};

class Solution {
public:
    typedef long long ll;
    typedef pair<ll, string> P;

    // Represents an effectively infinite conversion cost.
    ll BIG_VALUE = 1e10;

    // Adjacency list:
    // source substring -> {destination substring, conversion cost}
    unordered_map<string, vector<pair<string, ll>>> adj;

    // Memoization for Dijkstra:
    // dijkstraMemo[start][end] stores the minimum cost
    // of converting 'start' substring into 'end' substring.
    unordered_map<string, unordered_map<string, ll>> dijkstraMemo;

    // DP memoization:
    // dpMemo[idx] stores the minimum cost to convert
    // sourceStr[idx ... n-1] into targetStr[idx ... n-1].
    vector<ll> dpMemo;

    string sourceStr, targetStr;

    // Stores all distinct lengths of substrings
    // that appear in the conversion rules.
    set<int> validLengths;


    // --------------------------------------------------
    // DIJKSTRA'S ALGORITHM
    // Finds the minimum cost to convert start into end.
    // --------------------------------------------------
    ll dijkstra(string& start, string& end) {

        // If this conversion query was already calculated,
        // return its previously stored answer.
        if (dijkstraMemo[start].count(end)) {
            return dijkstraMemo[start][end];
        }

        // Min-heap storing {cost, string}.
        // The string with the smallest cost is processed first.
        priority_queue<P, vector<P>, greater<P>> pq;

        // Stores the minimum known distance from start
        // to every reachable substring.
        unordered_map<string, ll> result;

        // Distance from start to itself is zero.
        result[start] = 0;

        // Initially, insert the starting substring.
        pq.push({0, start});

        // Process nodes until the priority queue becomes empty.
        while (!pq.empty()) {

            // Get the substring having the smallest current cost.
            ll currCost = pq.top().first;
            string node = pq.top().second;

            // Remove this entry from the priority queue.
            pq.pop();

            // Since Dijkstra processes minimum distances first,
            // reaching the destination means its shortest distance
            // has been finalized (assuming non-negative edge costs).
            if (node == end) {
                break;
            }

            // Explore all outgoing conversion rules from this node.
            for (auto& edge : adj[node]) {

                // Destination substring of the current edge.
                string adjNode = edge.first;

                // Cost of converting node into adjNode.
                ll edgeCost = edge.second;

                // Relaxation:
                // Update the distance if this is the first visit
                // or if we found a cheaper path.
                if (!result.count(adjNode) ||
                    currCost + edgeCost < result[adjNode]) {

                    // Update the minimum known conversion cost.
                    result[adjNode] = currCost + edgeCost;

                    // Push the updated distance into the min-heap.
                    pq.push({currCost + edgeCost, adjNode});
                }
            }
        }

        // If destination is reachable, return its minimum cost.
        // Otherwise, return BIG_VALUE.
        ll finalCost = result.count(end) ? result[end] : BIG_VALUE;

        // Store the answer so the same conversion query
        // does not require running Dijkstra again.
        return dijkstraMemo[start][end] = finalCost;
    }


    // --------------------------------------------------
    // DP FUNCTION
    // Returns the minimum cost to convert both remaining
    // suffixes, starting from index idx.
    // --------------------------------------------------
    ll solve(int idx) {

        // Base case:
        // If all characters have been processed,
        // no additional conversion cost is required.
        if (idx >= sourceStr.length()) {
            return 0;
        }

        // If this DP state has already been calculated,
        // return its stored answer.
        if (dpMemo[idx] != -1) {
            return dpMemo[idx];
        }

        // Initially, assume conversion is impossible.
        ll minCost = BIG_VALUE;


        // CASE 1:
        // If the current characters are already equal,
        // we do not need to convert them.
        // Simply move to the next index.
        if (sourceStr[idx] == targetStr[idx]) {
            minCost = solve(idx + 1);
        }


        // CASE 2:
        // Try converting substrings starting at the current index.
        // We only consider lengths that exist in conversion rules.
        for (auto& len : validLengths) {

            // If the selected substring goes beyond the string,
            // no larger length will be valid either.
            if (idx + len > sourceStr.length()) {
                break;
            }

            // Extract the source substring of length len.
            string srcSub = sourceStr.substr(idx, len);

            // Extract the corresponding target substring.
            string tgtSub = targetStr.substr(idx, len);


            // If srcSub is not present as a graph node,
            // there are no outgoing conversion rules from it.
            if (!adj.count(srcSub)) {
                continue;
            }


            // Find the minimum cost of converting srcSub
            // into tgtSub using Dijkstra's algorithm.
            ll minPathCost = dijkstra(srcSub, tgtSub);


            // If no conversion path exists, skip this substring.
            if (minPathCost == BIG_VALUE) {
                continue;
            }


            // Total cost =
            // Current substring conversion cost
            // + Minimum cost of converting the remaining suffix.
            ll totalCost = minPathCost + solve(idx + len);


            // Update the minimum cost among all possible choices.
            minCost = min(minCost, totalCost);
        }


        // Store the minimum cost for this index
        // and return the answer.
        return dpMemo[idx] = minCost;
    }


    // --------------------------------------------------
    // MAIN FUNCTION
    // --------------------------------------------------
    long long minimumCost(
        string source,
        string target,
        vector<string>& original,
        vector<string>& changed,
        vector<int>& cost
    ) {

        // Store the input strings as class variables.
        sourceStr = source;
        targetStr = target;

        // Clear previous data in case this Solution object
        // is used for more than one test case.
        adj.clear();
        dijkstraMemo.clear();
        validLengths.clear();

        // Initialize DP with -1, meaning uncomputed.
        // source length is at most 10^5.
        dpMemo.assign(sourceStr.length() + 1, -1);


        // STEP 1: BUILD THE CONVERSION GRAPH.
        for (int i = 0; i < original.size(); i++) {

            // Add a directed edge:
            // original[i] -> changed[i], with cost[i].
            adj[original[i]].push_back({
                changed[i],
                cost[i]
            });
        }


        // STEP 2: COLLECT DISTINCT SUBSTRING LENGTHS.
        for (auto& s : original) {

            // Store each distinct conversion substring length.
            // set automatically removes duplicate lengths
            // and maintains them in sorted order.
            validLengths.insert(s.length());
        }


        // STEP 3: START DP FROM INDEX ZERO.
        ll result = solve(0);


        // If the answer is still BIG_VALUE,
        // no valid conversion sequence exists.
        if (result == BIG_VALUE) {
            return -1;
        }

        // Otherwise, return the minimum conversion cost.
        return result;
    }
};

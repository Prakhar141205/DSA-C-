
class Solution {
public:
    int minOperations(string s, int k) {

        int n = s.length();

        // Count the zeros in the initial binary string.
        int startZeros = 0;

        for (char ch : s) {
            if (ch == '0') {
                startZeros++;
            }
        }

        // Already equalized.
        if (startZeros == 0) {
            return 0;
        }

        // operations[z] stores the minimum number of operations
        // needed to reach a state containing z zeros.
        vector<int> operations(n + 1, -1);

        // Store all unvisited even and odd states separately.
        set<int> evenSet;
        set<int> oddSet;

        for (int count = 0; count <= n; count++) {

            if (count % 2 == 0) {
                evenSet.insert(count);
            }
            else {
                oddSet.insert(count);
            }
        }

        // Initialize BFS.
        queue<int> que;

        que.push(startZeros);
        operations[startZeros] = 0;

        // Remove the starting state from the unvisited set.
        if (startZeros % 2 == 0) {
            evenSet.erase(startZeros);
        }
        else {
            oddSet.erase(startZeros);
        }

        while (!que.empty()) {

            // Get the current number of zeros.
            int z = que.front();
            que.pop();

            // Calculate the minimum reachable number of zeros.
            // This happens when we flip the maximum possible zeros.
            int min_new_z = z + k - 2 * min(k, z);

            // Calculate the maximum reachable number of zeros.
            // This happens when we flip the minimum possible zeros.
            int max_new_z = z + k - 2 * max(0, k - n + z);

            // All reachable states have the same parity.
            // Select the corresponding unvisited set.
            set<int>& currSet =
                (min_new_z % 2 == 0) ? evenSet : oddSet;

            // Find the first unvisited state >= min_new_z.
            auto it = currSet.lower_bound(min_new_z);

            // Process all unvisited states within the reachable range.
            while (it != currSet.end() && *it <= max_new_z) {

                int newZ = *it;

                // This state is reached in one additional operation.
                operations[newZ] = operations[z] + 1;

                // We have reached the target state.
                if (newZ == 0) {
                    return operations[newZ];
                }

                // Add the newly discovered state to BFS.
                que.push(newZ);

                // Erase this state from the unvisited set.
                // erase(it) returns an iterator to the next element.
                it = currSet.erase(it);
            }
        }

        // If BFS finishes without reaching zero, return -1.
        return -1;
    }
};


class Solution {
public:
    int minOperations(string s, int k) {

        int n = s.length();

        // Count the number of zeros in the initial string.
        int startZeros = 0;

        for (char ch : s) {
            if (ch == '0') {
                startZeros++;
            }
        }

        // If there are no zeros, the string is already equalized.
        if (startZeros == 0) {
            return 0;
        }

        // operations[z] stores the minimum number of operations
        // required to reach a state containing exactly z zeros.
        //
        // -1 means that this state has not been visited.
        vector<int> operations(n + 1, -1);

        // BFS queue stores the number of zeros in each state.
        queue<int> que;

        // Start BFS from the initial number of zeros.
        que.push(startZeros);
        operations[startZeros] = 0;

        while (!que.empty()) {

            // Get the current number of zeros.
            int z = que.front();
            que.pop();

            // Minimum possible number of zeros we must flip.
            int minF = max(0, k - n + z);

            // Maximum possible number of zeros we can flip.
            int maxF = min(k, z);

            // Try every valid number of zeros to flip.
            for (int f = minF; f <= maxF; f++) {

                // f zeros become ones.
                // (k-f) ones become zeros.
                int newZ = z + k - 2 * f;

                // Process only states that have not been visited.
                if (operations[newZ] == -1) {

                    // One additional operation is required.
                    operations[newZ] = operations[z] + 1;

                    // We have successfully reached zero zeros.
                    if (newZ == 0) {
                        return operations[newZ];
                    }

                    // Add the new state to the BFS queue.
                    que.push(newZ);
                }
            }
        }

        // Zero zeros cannot be reached.
        return -1;
    }
};

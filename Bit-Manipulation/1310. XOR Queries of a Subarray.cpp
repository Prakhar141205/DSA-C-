
class Solution {
public:
    vector<int> xorQueries(vector<int>& arr, vector<vector<int>>& queries) {

        int n = arr.size();

        // STEP 1: Create a prefix XOR array.
        // cumXor[i] stores the XOR of all elements
        // from index 0 to i.
        vector<int> cumXor(n, 0);  // Space: O(n)

        // Initialize the first prefix XOR.
        cumXor[0] = arr[0];

        // Calculate prefix XOR for the remaining elements.
        // cumXor[i] = cumXor[i-1] ^ arr[i]
        // Time: O(n)
        for (int i = 1; i < n; i++) {
            cumXor[i] = cumXor[i - 1] ^ arr[i];
        }

        // STEP 2: Process each query.
        // Each query contains two indices: L and R.
        vector<int> result;

        for (vector<int>& query : queries) {  // O(q)

            int L = query[0];
            int R = query[1];

            // STEP 3: Calculate XOR of the subarray [L, R].
            //
            // cumXor[R] contains XOR from index 0 to R.
            // cumXor[L-1] contains XOR from index 0 to L-1.
            //
            // XOR properties:
            // a ^ a = 0
            // a ^ 0 = a
            //
            /*
            a[0] xor a[1] xor ... xor a[L-1] xor a[L] xor ... xor a[R]
            a[0] xor a[1] xor ... xor a[L-1] = cumXor[L-1]
            taking xor of both sides:
            (a[0] xor a[1] xor ... xor a[L-1]) xor (a[L] xor ... xor a[R]) = cumXor[L-1] xor cumXor[R] */
            // Therefore, the common prefix elements cancel out.
            //
            // If L == 0, there is no prefix to remove,
            // so we use 0.
            int xor_val = cumXor[R] ^
                          (L == 0 ? 0 : cumXor[L - 1]);

            // Store the answer for this query.
            result.push_back(xor_val);
        }

        // Return XOR answers for all queries.
        return result;
    }
};

/*
============================================================
                 2D PREFIX SUM - NOTES
============================================================

INTUITION:
-----------
2D Prefix Sum answers multiple rectangular submatrix-sum
queries efficiently.

Instead of traversing every element inside each queried
rectangle, preprocess the matrix once and answer each query
in O(1) time.

THE ENTIRE CONCEPT IN THREE POINTS:
-----------------------------------

1. PREPROCESSING:
   Store the sum of every rectangle starting from the
   top-left corner (0, 0) and ending at the current cell.

2. CONSTRUCTION:
   Upper prefix + Left prefix
   - Overlapping prefix + Current element.

3. QUERY:
   Use the Inclusion-Exclusion Principle to calculate the
   sum of any rectangular submatrix using four prefix values.


MOST IMPORTANT FORMULAS:
------------------------

We use:
- 0-based indexing for the original matrix A.
- 1-based indexing for the prefix sum matrix P.
- An extra row and column of zeroes in P.

A) PREFIX SUM CONSTRUCTION:

   P[i][j] = A[i-1][j-1]
             + P[i-1][j]
             + P[i][j-1]
             - P[i-1][j-1]

   Explanation:
   - P[i-1][j]   = sum of the rectangle above.
   - P[i][j-1]   = sum of the rectangle to the left.
   - P[i-1][j-1] = overlapping region counted twice.
   - A[i-1][j-1] = current matrix element.

   Subtract the overlapping region once because it was
   included in both the upper and left prefix sums.


B) RECTANGULAR QUERY:

   For a query from (r1, c1) to (r2, c2), using
   1-based query coordinates:

   Sum = P[r2][c2]
         - P[r1-1][c2]
         - P[r2][c1-1]
         + P[r1-1][c1-1]

   Explanation:
   - Take the prefix rectangle ending at (r2, c2).
   - Subtract the region above the required rectangle.
   - Subtract the region to its left.
   - Add the top-left overlapping region back because
     it was subtracted twice.


TIME AND SPACE COMPLEXITY:
--------------------------

Let:
- N = number of rows.
- M = number of columns.
- Q = number of rectangular queries.

1. Reading the matrix: O(N * M).
   Every matrix element is read once.

2. Building the prefix sum: O(N * M).
   Each prefix cell is calculated once using a constant
   number of operations.

3. One query: O(1).
   Only four prefix values and a fixed number of
   arithmetic operations are used.

4. Q queries: O(Q).

5. TOTAL TIME: O(N * M + Q).

6. AUXILIARY SPACE: O(N * M), for the prefix matrix.

KEY TAKEAWAY:
-------------
2D Prefix Sum preprocesses cumulative rectangular sums
from the top-left corner so that any submatrix sum can be
calculated in O(1) using the Inclusion-Exclusion Principle.

============================================================
                 C++ IMPLEMENTATION
============================================================

INPUT FORMAT:
N M
N rows containing M integers each
Q
Q lines, each containing: r1 c1 r2 c2

Query coordinates are 1-based and inclusive.
For example, (1, 1, 2, 3) means rows 1 through 2
and columns 1 through 3.
*/

#include <bits/stdc++.h>
using namespace std;

int main() {

    int n, m;
    cin >> n >> m;

    // Original matrix uses 0-based indexing.
    vector<vector<long long>> a(n, vector<long long>(m));

    // Read the matrix: O(N * M).
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> a[i][j];
        }
    }

    // Prefix sum uses 1-based indexing.
    // The extra row and column are initialized to zero.
    // Space: O((N + 1) * (M + 1)) = O(N * M).
    vector<vector<long long>> prefix(
        n + 1, vector<long long>(m + 1, 0)
    );

    // Build the 2D prefix sum.
    // Each cell takes O(1) time to calculate.
    // Total preprocessing time: O(N * M).
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {

            prefix[i][j] =
                a[i - 1][j - 1]         // Current element
                + prefix[i - 1][j]      // Upper prefix
                + prefix[i][j - 1]      // Left prefix
                - prefix[i - 1][j - 1]; // Remove overlap
        }
    }

    int q;
    cin >> q;

    // Each query is answered in O(1).
    // Total time for Q queries: O(Q).
    while (q--) {

        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;

        // Query coordinates are 1-based and inclusive.
        //
        // Inclusion-Exclusion:
        // 1. Take the complete prefix rectangle.
        // 2. Remove the area above the required rectangle.
        // 3. Remove the area to its left.
        // 4. Add back the overlap removed twice.
        long long sum =
            prefix[r2][c2]
            - prefix[r1 - 1][c2]
            - prefix[r2][c1 - 1]
            + prefix[r1 - 1][c1 - 1];

        cout << sum << '\n';
    }

    return 0;
}

/*
============================================================
                 FINAL COMPLEXITY
============================================================

Preprocessing:             O(N * M)
One rectangular query:     O(1)
Q rectangular queries:     O(Q)

TOTAL TIME:                O(N * M + Q)
AUXILIARY SPACE:           O(N * M)

The original matrix and prefix matrix each use O(N * M)
space. Their combined storage is still O(N * M).

============================================================
*/

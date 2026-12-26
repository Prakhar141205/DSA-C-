int main()
{

    // n = number of rows
    // m = number of columns
    int n, m;
    cin >> n >> m;

    // Input the 2D grid
    vector<vector<int>> grid(n, vector<int>(m));
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];
        }
    }

    // Build the 2D prefix sum array.
    // prefixSum[i][j] stores the sum of the rectangle
    // from (1,1) to (i,j) using 1-based indexing.
    vector<vector<long long>> prefixSum(n + 1, vector<long long>(m + 1));

    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {

            // Current cell value
            prefixSum[i][j] = grid[i - 1][j - 1];

            // Add the sum of the upper rectangle
            prefixSum[i][j] += prefixSum[i - 1][j];

            // Add the sum of the left rectangle
            prefixSum[i][j] += prefixSum[i][j - 1];

            // Remove the overlapping rectangle
            prefixSum[i][j] -= prefixSum[i - 1][j - 1];
        }
    }

    // q = number of submatrix sum queries
    int q;
    cin >> q;

    while (q--)
    {

        // Query asks for the sum of the rectangle
        // with corners (x1, y1) and (x2, y2)
        // using 1-based indexing.
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        // Compute the submatrix sum in O(1)
        // using inclusion-exclusion.
        long long sum =
            prefixSum[x2][y2] - prefixSum[x1 - 1][y2] - prefixSum[x2][y1 - 1] + prefixSum[x1 - 1][y1 - 1];

        cout << sum << '\n';
    }
}

// Time Complexity: O(1) pre query
// Space Complexity: O(n*m)
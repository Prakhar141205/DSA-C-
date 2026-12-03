
class Solution {
public:

    // Four possible directions:
    // Down, Up, Right, Left.
    //
    // Time Complexity: O(1)
    // Space Complexity: O(1)

    vector<pair<int, int>> directions = {
        {1, 0},
        {-1, 0},
        {0, 1},
        {0, -1}
    };


    int orangesRotting(vector<vector<int>>& grid) {

        // STEP 1: Get the dimensions of the grid.
        //
        // Time Complexity: O(1)
        // Space Complexity: O(1)

        int m = grid.size();

        if (m == 0) return 0;

        int n = grid[0].size();


        // STEP 2: Initialize the BFS queue and count fresh oranges.
        //
        // Initially, all rotten oranges are pushed into the queue.
        // This is called Multi-Source BFS.
        //
        // Time Complexity: O(m * n)
        // Space Complexity: O(m * n) in the worst case.

        queue<pair<int, int>> que;

        int freshOranges = 0;


        // Traverse the entire grid.
        //
        // Time Complexity: O(m * n)

        for (int i = 0; i < m; i++) {

            for (int j = 0; j < n; j++) {

                // If the orange is already rotten,
                // add its position to the BFS queue.

                if (grid[i][j] == 2) {

                    que.push({i, j});
                }

                // Count the fresh oranges.

                else if (grid[i][j] == 1) {

                    freshOranges++;
                }
            }
        }


        // STEP 3: If there are no fresh oranges,
        // no rotting operation is required.
        //
        // Time Complexity: O(1)

        if (freshOranges == 0) {
            return 0;
        }


        // STEP 4: Perform Multi-Source BFS.
        //
        // Each BFS level represents one minute.
        //
        // Time Complexity: O(m * n)
        // Space Complexity: O(m * n)

        int cost = 0;

        while (!que.empty()) {

            // Number of oranges at the current BFS level.
            //
            // These oranges were rotten at the same time.
            //
            // Time Complexity: O(1)

            int t = que.size();


            // Process all oranges at the current level.

            while (t--) {

                auto [i, j] = que.front();
                que.pop();


                // Explore all four adjacent cells.
                //
                // Time Complexity: O(1) per cell
                // (Exactly four directions.)

                for (auto [x, y] : directions) {

                    int n_i = i + x;
                    int n_j = j + y;


                    // Check whether the neighbour is inside the grid
                    // and contains a fresh orange.
                    //
                    // Time Complexity: O(1)

                    if (
                        n_i >= 0 && n_i < m &&
                        n_j >= 0 && n_j < n &&
                        grid[n_i][n_j] == 1
                    ) {

                        // Make the fresh orange rotten.
                        //
                        // Marking it immediately prevents it
                        // from being inserted into the queue again.
                        //
                        // Time Complexity: O(1)

                        grid[n_i][n_j] = 2;


                        // Add the newly rotten orange to the queue.
                        //
                        // Time Complexity: O(1)

                        que.push({n_i, n_j});


                        // Decrease the number of fresh oranges.

                        freshOranges--;
                    }
                }
            }


            // One complete BFS level has been processed.
            // Therefore, one minute has passed.
            //
            // Time Complexity: O(1)

            cost++;
        }


        // STEP 5: Return the answer.
        //
        // If fresh oranges remain, some oranges could not rot.
        // Otherwise, return the elapsed minutes.
        //
        // Time Complexity: O(1)

        return freshOranges == 0 ? cost - 1 : -1;
    }
};


// FINAL COMPLEXITY:
//
// Time Complexity: O(m * n)
// Space Complexity: O(m * n)
//
// m = Number of rows
// n = Number of columns

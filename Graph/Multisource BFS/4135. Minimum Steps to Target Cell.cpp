
class Solution {
public:
    int minStepsToTarget(vector<vector<int>>& grid, vector<int>& target) {

        // Get the dimensions of the grid.
        // Time: O(1)
        int m = grid.size();
        int n = grid[0].size();

        // Direction mapping:
        // d = 0 -> UP    (-1, 0) -> bitmask 1
        // d = 1 -> RIGHT ( 0, 1) -> bitmask 2
        // d = 2 -> DOWN  ( 1, 0) -> bitmask 4
        // d = 3 -> LEFT  ( 0,-1) -> bitmask 8
        //
        // Time: O(1), since there are exactly 4 directions.
        vector<vector<int>> directions = {
            {-1, 0},
            {0, 1},
            {1, 0},
            {0, -1}
        };

        // Queue stores the coordinates of cells to process.
        // Time: O(1)
        queue<pair<int, int>> que;

        // cost[r][c] stores the minimum steps to reach
        // cell (r,c) from any valid boundary starting cell.
        //
        // -1 means the cell has not been visited.
        //
        // Time: O(m * n)
        // Space: O(m * n)
        vector<vector<int>> cost(m, vector<int>(n, -1));


        // STEP 1: Find all valid boundary starting cells.
        //
        // Time: O(m * n)
        for(int r = 0; r < m; r++) {

            for(int c = 0; c < n; c++) {

                // Check whether this cell can EXIT the grid.
                //
                // Top boundary    -> UP    -> bit 1
                // Bottom boundary -> DOWN  -> bit 4
                // Left boundary   -> LEFT  -> bit 8
                // Right boundary  -> RIGHT -> bit 2

                bool canEnter =
                    (r == 0     && (grid[r][c] & 1)) ||
                    (r == m - 1 && (grid[r][c] & 4)) ||
                    (c == 0     && (grid[r][c] & 8)) ||
                    (c == n - 1 && (grid[r][c] & 2));

                if(canEnter) {

                    // Starting cells have distance 1.
                    // (The problem's counting convention includes
                    // the starting cell as step 1.)
                    //
                    // Time: O(1)
                    cost[r][c] = 1;

                    // Add this starting cell to the BFS queue.
                    // Time: O(1) amortized
                    que.push({r, c});
                }
            }
        }


        // STEP 2: Perform Multi-Source BFS.
        //
        // Every valid boundary cell is already in the queue.
        while(!que.empty()) {

            // Get the front cell and remove it.
            // Time: O(1)
            auto [x, y] = que.front();
            que.pop();


            // STEP 3: Check whether we reached the target.
            //
            // Time: O(1)
            if(x == target[0] && y == target[1]) {
                return cost[x][y];
            }


            // STEP 4: Explore all four directions.
            //
            // Exactly 4 iterations per processed cell.
            // Time per cell: O(1)
            for(int d = 0; d < 4; d++) {

                // Check whether movement in direction d
                // is allowed by the current cell's bitmask.
                //
                // Time: O(1)
                if(grid[x][y] & (1 << d)) {

                    // Calculate the neighbouring cell.
                    //
                    // Time: O(1)
                    int nx = x + directions[d][0];
                    int ny = y + directions[d][1];


                    // Check:
                    // 1. Neighbour is inside the grid.
                    // 2. Neighbour has not been visited.
                    //
                    // Time: O(1)
                    if(nx >= 0 && nx < m &&
                       ny >= 0 && ny < n &&
                       cost[nx][ny] == -1) {

                        // Distance of neighbour =
                        // current cell's distance + 1.
                        //
                        // Time: O(1)
                        cost[nx][ny] = cost[x][y] + 1;

                        // Add the newly discovered cell.
                        //
                        // Time: O(1) amortized
                        que.push({nx, ny});
                    }
                }
            }
        }

        // STEP 5: Target was never reached.
        // Therefore, no valid path exists.
        //
        // Time: O(1)
        return -1;
    }
};

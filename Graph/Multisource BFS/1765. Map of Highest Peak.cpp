
class Solution {
public:
    int m, n;

    // Four possible directions: Up, Down, Left, Right.
    // Time: O(1) to initialize.
    vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    };

    vector<vector<int>> highestPeak(vector<vector<int>>& isWater) {

        // Queue stores the coordinates of cells to be processed.
        // Each cell is inserted at most once.
        // Space: O(m * n) in the worst case.
        queue<pair<int, int>> que;

        // Get the number of rows and columns.
        // Time: O(1).
        m = isWater.size();
        n = isWater[0].size();

        // Lambda function to check whether a cell is inside the grid.
        // Time: O(1) per call.
        auto isValid = [&](int i, int j) {
            return i >= 0 && i < m && j >= 0 && j < n;
        };

        // STEP 1: Initialize all water cells as height 0.
        // Insert every water cell into the queue.
        // Mark all land cells as -1 (unvisited).
        // Time: O(m * n).
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (isWater[i][j] == 1) {

                    // Water cells have height 0.
                    que.push({i, j});

                    isWater[i][j] = 0;
                }
                else {

                    // -1 indicates that this land cell
                    // has not yet been assigned a height.
                    isWater[i][j] = -1;
                }
            }
        }

        // STEP 2: Perform Multi-Source BFS.
        // z represents the height assigned to the next layer.
        int z = 1;

        // Continue until all reachable cells are processed.
        // Each cell enters the queue at most once.
        while (!que.empty()) {

            // Number of cells currently present at this BFS level.
            // Time: O(1).
            int t = que.size();

            // Process all cells belonging to the current level.
            while (t--) {

                // Get the front cell and remove it.
                // Each queue operation: O(1).
                auto [i, j] = que.front();
                que.pop();

                // Explore all four neighbouring cells.
                // Exactly 4 direction checks per processed cell.
                for (auto [x, y] : directions) {

                    int nx = i + x;
                    int ny = j + y;

                    // Ignore coordinates outside the grid.
                    // Time: O(1).
                    if (!isValid(nx, ny)) continue;

                    // Process only unvisited land cells.
                    if (isWater[nx][ny] == -1) {

                        // Assign height to this neighbouring cell.
                        // Its height is one greater than the current layer.
                        isWater[nx][ny] = z;

                        // Insert it into the queue for the next BFS level.
                        // Time: O(1).
                        que.push({nx, ny});
                    }
                }
            }

            // Move to the next BFS level.
            // All cells processed in the next iteration
            // will receive height z + 1.
            z++;
        }

        // Every cell now contains its maximum possible height
        // while satisfying the problem's adjacent-cell constraint.
        // Time: O(1).
        return isWater;
    }
};

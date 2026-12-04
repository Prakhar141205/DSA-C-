
class Solution {
public:
    // Four possible movement directions.
    // Time: O(1).
    vector<pair<int, int>> directions = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    bool findSafeWalk(vector<vector<int>>& grid, int health) {

        int m = grid.size();
        int n = grid[0].size();

        // res[i][j] stores the minimum health loss
        // required to reach cell (i, j) from (0, 0).
        // Initially, all cells are unreachable.
        // Space: O(m * n).
        vector<vector<int>> res(m, vector<int>(n, INT_MAX));

        // Starting cell's cost must also be included.
        // Time: O(1).
        res[0][0] = grid[0][0];

        // Deque is used for 0-1 BFS.
        // Weight 0 edges go to the front.
        // Weight 1 edges go to the back.
        deque<pair<int, int>> deq;

        // Insert the starting cell.
        // Time: O(1).
        deq.push_front({0, 0});

        // Perform 0-1 BFS.
        while (!deq.empty()) {

            // Extract the front cell.
            // Time: O(1).
            auto [i, j] = deq.front();
            deq.pop_front();

            // Explore all four neighbours.
            // Time: O(1) per cell for four directions.
            for (auto& [x, y] : directions) {

                int nr = i + x;
                int nc = j + y;

                // Ignore out-of-bounds neighbours.
                if (nr < 0 || nr >= m || nc < 0 || nc >= n)
                    continue;

                // Calculate the health loss required to reach
                // the neighbouring cell.
                int newCost = res[i][j] + grid[nr][nc];

                // Relaxation: update only if we found a
                // better (smaller) cost.
                if (newCost < res[nr][nc]) {

                    res[nr][nc] = newCost;

                    // 0-weight edge: process earlier.
                    if (grid[nr][nc] == 0) {
                        deq.push_front({nr, nc});
                    }
                    // 1-weight edge: process later.
                    else {
                        deq.push_back({nr, nc});
                    }
                }
            }
        }

        // Minimum health loss required to reach destination.
        int minimumHealthLoss = res[m - 1][n - 1];

        // At least 1 health must remain.
        return minimumHealthLoss < health;
    }
};


// 
class Solution {
public:
    vector<pair<int, int>> directions = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    bool findSafeWalk(vector<vector<int>>& grid, int health) {
        int m  = grid.size();
        int n = grid[0].size();

        typedef pair<int, int> P ;
        vector<vector<int>> res(m, vector<int> (n, INT_MAX - 2));

        deque<P> deq;
        // int cost = 0;

        deq.push_front({0, 0});
        res[0][0] = grid[0][0] ;

        while(!deq.empty()) {
            auto [i, j] = deq.front();
            deq.pop_front();

            for(auto [x, y] : directions) {
                int nx = x + i ;
                int ny = y + j;

                if(nx >= 0 and ny >= 0 and nx < m and ny < n) {

                    if(res[i][j] + grid[nx][ny] < res[nx][ny]) {
                        
                        res[nx][ny] = res[i][j] + grid[nx][ny] ;
                        if(grid[nx][ny] == 0) {
                            deq.push_front({nx, ny});
                        }else {
                            deq.push_back({nx, ny});
                        }
                    }
                }
            }

        }

        return res[m-1][n-1] < health ;
    }
};

// dfs 

class Solution {
public:
    vector<pair<int, int>> directions = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1}
    };

    int m, n;

    bool dfs(int i, int j, int health,
             vector<vector<int>>& grid,
             vector<vector<bool>>& visited) {

        // Account for the current cell's health cost.
        health -= grid[i][j];

        // At least 1 health must remain.
        if (health <= 0) {
            return false;
        }

        // Destination reached successfully.
        if (i == m - 1 && j == n - 1) {
            return true;
        }

        // Mark current cell as visited in this path.
        visited[i][j] = true;

        // Explore all four directions.
        for (auto [x, y] : directions) {

            int nx = i + x;
            int ny = j + y;

            // Check boundaries and avoid cycles.
            if (nx >= 0 && nx < m &&
                ny >= 0 && ny < n &&
                !visited[nx][ny]) {

                if (dfs(nx, ny, health, grid, visited)) {
                    return true;
                }
            }
        }

        // Backtracking: allow this cell to be visited
        // through another path.
        visited[i][j] = false;

        return false;
    }

    bool findSafeWalk(vector<vector<int>>& grid, int health) {

        m = grid.size();
        n = grid[0].size();

        vector<vector<bool>> visited(
            m, vector<bool>(n, false)
        );

        return dfs(0, 0, health, grid, visited);
    }
};

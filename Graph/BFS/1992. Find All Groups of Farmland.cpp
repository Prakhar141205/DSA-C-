// optimized no need to check for all four directions, only right and down is enough

class Solution {
public:
    vector<pair<int, int>> directions = {{1, 0},{0, 1}};
    int m, n;
    vector<int> bfs(vector<vector<int>>& land, int i, int j) {
        vector<int> ans;
        queue<pair<int, int>> que;
        que.push({i, j});
        land[i][j] = 0;

        int anslx = i;
        int ansly = j;
        int ansrx = i;
        int ansry = j;

        while(!que.empty()) {
            auto [x, y] = que.front();
            que.pop();

            ansrx = x;
            ansry = y ;
            for(auto [x_, y_] : directions) {
                int nx = x + x_;
                int ny = y + y_;

                if(nx < 0 or ny < 0 or nx >= m or ny >= n or land[nx][ny] == 0) {
                    continue;
                }

                if(land[nx][ny] == 1) {
                    land[nx][ny] = 0;
                    que.push({nx, ny});
                }
            }
        }

        ans.push_back(anslx);
        ans.push_back(ansly);
        ans.push_back(ansrx);
        ans.push_back(ansry);

        return ans;
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        vector<vector<int>> ans;

        m = land.size();
        n = land[0].size();
        
        bool noAnyLand = true;

        for(int i=0; i<m; i++) {

            for(int j=0; j<n; j++) {

                if(land[i][j] == 1) {
                    noAnyLand = false;
                    vector<int> temp = bfs(land, i, j);
                    ans.push_back(temp);
                }
            }
        }

        return noAnyLand ? vector<vector<int>> ({}) : ans;
    }
};

class Solution {
public:
    // Directions: Up, Down, Left, Right
    vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    };

    int m, n;

    // BFS to find all connected cells belonging to one farmland group
    vector<int> bfs(vector<vector<int>>& land, int i, int j) {

        queue<pair<int, int>> que;

        // Insert the starting cell into the queue
        que.push({i, j});

        // Mark it visited immediately
        land[i][j] = 0;

        // Initially, the starting cell is both top-left and bottom-right
        int minRow = i;
        int minCol = j;
        int maxRow = i;
        int maxCol = j;

        while(!que.empty()) {

            // Get the current cell
            auto [x, y] = que.front();
            que.pop();

            // Update the bounding coordinates of the farmland
            minRow = min(minRow, x);
            minCol = min(minCol, y);

            maxRow = max(maxRow, x);
            maxCol = max(maxCol, y);

            // Explore all four neighboring cells
            for(auto [dx, dy] : directions) {

                int nx = x + dx;
                int ny = y + dy;

                // Check whether the neighboring cell is within the grid
                if(nx < 0 || ny < 0 || nx >= m || ny >= n) {
                    continue;
                }

                // If the neighboring cell contains unvisited farmland
                if(land[nx][ny] == 1) {

                    // Mark visited before inserting into the queue
                    land[nx][ny] = 0;

                    que.push({nx, ny});
                }
            }
        }

        // Return top-left and bottom-right coordinates
        return {minRow, minCol, maxRow, maxCol};
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {

        vector<vector<int>> ans;

        m = land.size();
        n = land[0].size();

        // Traverse every cell in the matrix
        for(int i = 0; i < m; i++) {

            for(int j = 0; j < n; j++) {

                // Found a new unvisited farmland group
                if(land[i][j] == 1) {

                    // BFS finds the complete group and its boundaries
                    vector<int> temp = bfs(land, i, j);

                    ans.push_back(temp);
                }
            }
        }

        return ans;
    }
};

/*
TIME COMPLEXITY DERIVATION:

Let:
m = number of rows
n = number of columns

1. Outer nested loops:
   We visit every cell exactly once.
   Therefore: O(m * n)

2. BFS:
   Every cell containing 1 is inserted into the queue
   at most once because we mark it 0 before insertion.

   For each visited cell, we check exactly 4 directions.
   Therefore: O(4 * m * n) = O(m * n)

3. Overall Time Complexity:
   O(m * n) + O(m * n)
   = O(m * n)

SPACE COMPLEXITY:

1. BFS queue:
   In the worst case, it can contain O(m * n) cells.

2. Answer vector:
   If there are k farmland groups, it stores k coordinate
   vectors: O(k), where k <= m * n.

3. Auxiliary Space:
   O(m * n) for the BFS queue.

   Overall auxiliary space: O(m * n).
*/



class Solution {
public:
    int m, n;

    // Four possible directions: Up, Down, Left, Right
    vector<pair<int, int>> directions = {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1}
    };

    // DFS to visit all cells of one farmland group
    void dfs(vector<vector<int>>& land, int x, int y,
             int& maxRow, int& maxCol) {

        // Mark the current cell as visited
        land[x][y] = 0;

        // Update the bottom-right coordinates
        maxRow = max(maxRow, x);
        maxCol = max(maxCol, y);

        // Explore all four neighboring cells
        for(auto [dx, dy] : directions) {

            int nx = x + dx;
            int ny = y + dy;

            // Check grid boundaries
            if(nx < 0 || ny < 0 || nx >= m || ny >= n) {
                continue;
            }

            // Visit the neighboring farmland cell
            if(land[nx][ny] == 1) {
                dfs(land, nx, ny, maxRow, maxCol);
            }
        }
    }

    vector<vector<int>> findFarmland(vector<vector<int>>& land) {

        m = land.size();
        n = land[0].size();

        vector<vector<int>> ans;

        // Traverse the complete matrix from  left to right, top to bottom
        for(int i = 0; i < m; i++) {

            for(int j = 0; j < n; j++) {

                // Found the top-left cell of a new farmland group
                if(land[i][j] == 1) {

                    // Starting cell is the top-left coordinate
                    int maxRow = i;
                    int maxCol = j;

                    // Visit the complete connected component
                    dfs(land, i, j, maxRow, maxCol);

                    // Store top-left and bottom-right coordinates
                    ans.push_back({i, j, maxRow, maxCol});
                }
            }
        }

        return ans;
    }
};

/*
TIME COMPLEXITY DERIVATION:

Let:
m = number of rows
n = number of columns

1. Outer nested loops:
   Every matrix cell is checked exactly once.
   Complexity = O(m * n)

2. DFS:
   Every land cell is visited exactly once.
   Each visited cell checks 4 neighboring directions.
   Complexity = O(4 * m * n) = O(m * n)

3. Overall Time Complexity:
   O(m * n) + O(m * n)
   = O(m * n)

SPACE COMPLEXITY:

1. Recursive DFS call stack:
   In the worst case, all m * n cells belong to
   one connected farmland group.
   Complexity = O(m * n)

2. Answer vector:
   If there are k farmland groups, it requires O(k) space.

Auxiliary Space = O(m * n)
Output Space = O(k)
*/

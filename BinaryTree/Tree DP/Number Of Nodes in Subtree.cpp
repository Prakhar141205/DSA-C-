
/*
    CSES Problem Set: Tree Algorithms
    Task: Subordinates

    Approach: DFS (Depth First Search)

    Intuition:
    The number of subordinates of a node is the total number of
    employees in all its child subtrees.

    For every child:
        - Count the child itself: 1
        - Count all employees below that child: ans[child]

    Therefore:
        ans[src] = sum(1 + ans[child]) for every child of src.
*/

#include <bits/stdc++.h>
using namespace std;

vector<int> tree[200001];

// DFS to calculate the number of subordinates of each node.
void solve(int src, int par, vector<int>& ans)
{
    int subords = 0;

    // Traverse all adjacent nodes.
    for (int child : tree[src])
    {
        // Avoid going back to the parent.
        if (child != par)
        {
            // First calculate the subordinate count of the child.
            solve(child, src, ans);

            // Count the child itself + all its subordinates.
            subords += (1 + ans[child]);
        }
    }

    // Store the total number of subordinates of the current node.
    ans[src] = subords;
}

int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    vector<int> ans(n + 1, 0);

    // Input gives the direct manager of employees 2 to n.
    for (int i = 2; i <= n; i++)
    {
        int x;
        cin >> x;

        // Build an undirected tree.
        tree[x].push_back(i);
        tree[i].push_back(x);
    }

    // Employee 1 is the root and has no parent.
    solve(1, 0, ans);

    // Print the subordinate count of every employee.
    for (int i = 1; i <= n; i++)
    {
        cout << ans[i] << " ";
    }

    return 0;
}

/*
    TIME COMPLEXITY: O(N)

    1. Building the tree:
       There are N employees and N-1 manager relationships.
       Each relationship is inserted twice into the adjacency list.
       Therefore, tree construction takes O(N) time.

    2. DFS traversal:
       Every node is visited exactly once.
       Every edge is traversed at most twice because the tree is
       represented using an undirected adjacency list.

       A tree with N nodes has exactly N-1 edges.

       Therefore, DFS takes:
           O(N + 2*(N-1)) = O(N)

    3. Printing the answer:
       We print the answer for N employees.
       Therefore, printing takes O(N) time.

    Overall Time Complexity:
       O(N) + O(N) + O(N) = O(N)


    SPACE COMPLEXITY: O(N)

    1. Adjacency list:
       Stores N nodes and 2*(N-1) adjacency entries.
       Therefore, O(N) space.

    2. Answer vector:
       Stores the subordinate count for N employees.
       Therefore, O(N) space.

    3. Recursion stack:
       DFS can go as deep as the height of the tree.
       In the worst case, the tree can be a straight chain of N nodes.
       Therefore, recursion stack space is O(N).

    Overall Auxiliary Space Complexity:
       O(N) + O(N) = O(N)
*/

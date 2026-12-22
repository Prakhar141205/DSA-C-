
class Solution {
public:
    const int INF = 1e8;

    // Returns:
    // dp[0] = Current node has a camera.
    // dp[1] = Current node is covered by a child camera.
    // dp[2] = Current node is uncovered and needs its parent.

    vector<int> dfs(TreeNode* root) {

        // Base case: NULL node.
        if (root == nullptr) {
            return {INF, 0, 0};
        }

        // Calculate DP states for left and right subtrees.
        vector<int> L = dfs(root->left);
        vector<int> R = dfs(root->right);

        vector<int> dp(3);

        // State 0: Place a camera at the current node.
        dp[0] = 1 + min({L[0], L[1], L[2]})
                  + min({R[0], R[1], R[2]});

        // State 1: Current node is covered by at least
        // one of its children's cameras.
        dp[1] = min(
            L[0] + min(R[0], R[1]),
            R[0] + min(L[0], L[1])
        );

        // State 2: Current node is uncovered.
        // Both children must be covered by their own subtrees.
        dp[2] = L[1] + R[1];

        return dp;
    }

    int minCameraCover(TreeNode* root) {

        vector<int> ans = dfs(root);

        // Root cannot remain uncovered.
        return min(ans[0], ans[1]);
    }
};

/*
TIME COMPLEXITY:

Let N = number of nodes.

1. Every node is visited exactly once.
2. Each node performs a constant number of DP transitions.
3. Each node calculates only three DP states.

Total Time Complexity = O(N).

SPACE COMPLEXITY:

1. Each recursive call uses O(1) DP values.
2. Recursion stack uses O(H), where H is tree height.

Auxiliary Space Complexity = O(H).

Note: The returned vectors have constant size (3).
*/

class Solution {
public:
    int cameras = 0;

    // States:
    // 0 = Node is not covered
    // 1 = Node has a camera
    // 2 = Node is covered

    int dfs(TreeNode* root) {

        // NULL nodes are considered covered.
        if (root == nullptr) {
            return 2;
        }

        // First process left and right subtrees.
        int left = dfs(root->left);
        int right = dfs(root->right);

        // Case 1: If any child is uncovered,
        // install a camera at the current node.
        if (left == 0 || right == 0) {
            cameras++;
            return 1;
        }

        // Case 2: If any child has a camera,
        // the current node is covered.
        if (left == 1 || right == 1) {
            return 2;
        }

        // Case 3: Both children are covered,
        // but neither has a camera.
        // Current node is uncovered.
        return 0;
    }

    int minCameraCover(TreeNode* root) {

        // Process the complete tree.
        int state = dfs(root);

        // If root is uncovered, install a camera there.
        if (state == 0) {
            cameras++;
        }

        return cameras;
    }
};

/*
TIME COMPLEXITY:

Let N = number of nodes in the binary tree.

1. Every node is visited exactly once using DFS.
2. At each node, we perform constant-time operations:
   - Check left and right states.
   - Decide whether to install a camera.
   - Return the appropriate state.

Therefore:

Time Complexity = O(N)

SPACE COMPLEXITY:

1. Recursive DFS uses the call stack.
2. Maximum recursion depth equals the height of the tree (H).

Therefore:

Auxiliary Space = O(H)

Best case (balanced tree): O(log N)
Worst case (skewed tree): O(N)
*/

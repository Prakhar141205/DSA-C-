/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int maxSum;

    int solve(TreeNode* root) {
        if(!root) return 0;

        int l = solve(root->left);
        int r = solve(root->right);

        int niche_hi_milgya_ans = l + r + root->val ;
        int koi_ek_achchca = max(l, r) + root->val ;
        int only_root = root->val ;

        maxSum = max({maxSum, niche_hi_milgya_ans, koi_ek_achchca, only_root});

        return max({only_root, koi_ek_achchca});
     }  
    int maxPathSum(TreeNode* root) {
        if(!root) return 0;
        maxSum = INT_MIN ;
        solve(root);

        return maxSum ;
        
    }
};

// other approach

class Solution {
public:

    int maxSum = INT_MIN;

    // Returns the maximum one-sided path sum
    // starting from the current node.
    int solve(TreeNode* root) {

        // Base case: Empty node contributes 0.
        if(root == nullptr) {
            return 0;
        }


        // Calculate maximum path sum from the left subtree.
        // Ignore negative contributions.
        int leftGain = max(0, solve(root->left));


        // Calculate maximum path sum from the right subtree.
        // Ignore negative contributions.
        int rightGain = max(0, solve(root->right));


        // Maximum path passing through the current node.
        // This path can use BOTH left and right children.
        int currentPath = root->val + leftGain + rightGain;


        // Update the global maximum path sum.
        maxSum = max(maxSum, currentPath);


        // Return only ONE side to the parent.
        // A path cannot branch when extended upward.
        return root->val + max(leftGain, rightGain);
    }


    int maxPathSum(TreeNode* root) {

        solve(root);

        return maxSum;
    }
};


class Solution {
public:

    // Returns:
    // first  = Maximum one-sided path sum from this node.
    // second = Maximum path sum anywhere in this subtree.
    pair<int, int> solve(TreeNode* root) {

        // Base case:
        // Empty subtree contributes no path.
        // Its maximum path sum is impossible.
        if(root == nullptr) {
            return {0, INT_MIN};
        }


        // Recursively solve left and right subtrees.
        auto left = solve(root->left);
        auto right = solve(root->right);


        // Ignore negative one-sided gains.
        int leftGain = max(0, left.first);
        int rightGain = max(0, right.first);


        // Maximum one-sided path that can be extended
        // to the parent.
        int gain = root->val + max(leftGain, rightGain);


        // Maximum path passing through the current node.
        int currentPath = root->val + leftGain + rightGain;


        // Maximum path anywhere in this subtree.
        int best = max({
            currentPath,
            left.second,
            right.second
        });


        return {gain, best};
    }


    int maxPathSum(TreeNode* root) {

        return solve(root).second;
    }
};


/*
    TIME COMPLEXITY:

    Every node is visited exactly once.

    T(n) = T(left) + T(right) + O(1)

    Time = O(n)


    SPACE COMPLEXITY:

    Recursion stack depends on tree height h.

    Space = O(h)

    Balanced tree : O(log n)
    Skewed tree   : O(n)


    FINAL COMPLEXITIES:

    Time  : O(n)
    Space : O(h)
*/



class Solution {
public:

    int ans = INT_MIN;


    // Calculates the maximum downward path sum
    // starting from the current node.
    int maxDownwardPath(TreeNode* root) {

        if(root == nullptr) {
            return 0;
        }


        // Find the best downward path in both subtrees.
        int leftGain = max(0, maxDownwardPath(root->left));
        int rightGain = max(0, maxDownwardPath(root->right));


        // Consider the current node as the highest point
        // of a complete path.
        int currentPath = root->val + leftGain + rightGain;


        // Update the global maximum.
        ans = max(ans, currentPath);


        // Return only one branch to the parent.
        return root->val + max(leftGain, rightGain);
    }


    int maxPathSum(TreeNode* root) {

        maxDownwardPath(root);

        return ans;
    }
};


/*
    TIME COMPLEXITY:

    Each node is visited once.

    Time = O(n)


    SPACE COMPLEXITY:

    Recursion stack = O(h)

    Balanced tree : O(log n)
    Skewed tree   : O(n)


    FINAL COMPLEXITIES:

    Time  : O(n)
    Space : O(h)
*/



class Solution {
public:

    int maxPathSum(TreeNode* root) {

        int ans = INT_MIN;

        // Stores the maximum downward path gain
        // calculated for each node.
        unordered_map<TreeNode*, int> gain;

        // Stack stores {node, visited}.
        // visited = false -> Node is being processed first time.
        // visited = true  -> Children have been processed.
        stack<pair<TreeNode*, bool>> st;

        // Start traversal from the root.
        st.push({root, false});


        while(!st.empty()) {

            auto [node, visited] = st.top();
            st.pop();


            // First visit: Push the node back as visited,
            // then process its children.
            if(!visited) {

                // Mark the current node for processing later.
                st.push({node, true});

                // Push right child first.
                if(node->right != nullptr) {
                    st.push({node->right, false});
                }

                // Push left child second.
                if(node->left != nullptr) {
                    st.push({node->left, false});
                }
            }


            // Second visit: Both children are already processed.
            else {

                // Get the maximum downward gain from left child.
                int leftGain = 0;

                if(node->left != nullptr) {
                    leftGain = max(0, gain[node->left]);
                }


                // Get the maximum downward gain from right child.
                int rightGain = 0;

                if(node->right != nullptr) {
                    rightGain = max(0, gain[node->right]);
                }


                // Maximum path passing through the current node.
                int currentPath = node->val + leftGain + rightGain;


                // Update the overall maximum path sum.
                ans = max(ans, currentPath);


                // Calculate the maximum one-sided path gain.
                // Return only one branch to the parent.
                gain[node] = node->val + max(leftGain, rightGain);
            }
        }

        return ans;
    }
};


/*
    ==========================================
             TIME COMPLEXITY
    ==========================================

    Every node is pushed and popped from the stack
    a constant number of times.

    Each node's gain is calculated exactly once.

    Hash map operations take O(1) average time.

    Therefore:

        TIME COMPLEXITY = O(n)


    ==========================================
             SPACE COMPLEXITY
    ==========================================

    Stack can store at most O(n) nodes.

    Hash map stores one gain value for each node.

    Therefore:

        Stack Space    = O(n)
        Hash Map Space = O(n)

        SPACE COMPLEXITY = O(n)


    ==========================================
             FINAL COMPLEXITIES
    ==========================================

    Time  : O(n) average
    Space : O(n)
*/

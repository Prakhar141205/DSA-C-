
class Solution {
public:
    TreeNode* recoverFromPreorder(string traversal) {

        stack<TreeNode*> st;
        TreeNode* root = nullptr;

        int i = 0;
        int n = traversal.size();

        while (i < n) {

            // STEP 1: Calculate the depth.
            int depth = 0;

            while (i < n && traversal[i] == '-') {
                depth++;
                i++;
            }

            // STEP 2: Extract the node value.
            int value = 0;

            while (i < n && isdigit(traversal[i])) {
                value = value * 10 + (traversal[i] - '0');
                i++;
            }

            // STEP 3: Create the current node.
            TreeNode* node = new TreeNode(value);

            // STEP 4: Handle the root.
            if (depth == 0) {
                root = node;
                st.push(node);
                continue;
            }

            // STEP 5: Find the correct parent.
            while (st.size() > depth) {
                st.pop();
            }

            TreeNode* parent = st.top();

            // STEP 6: Attach the node.
            if (parent->left == nullptr) {
                parent->left = node;
            } else {
                parent->right = node;
            }

            // STEP 7: Current node can be a future parent.
            st.push(node);
        }

        return root;
    }
};


class Solution {
private:
    int index = 0;
    string s;

    TreeNode* build(int expectedDepth) {

        int n = s.size();

        // STEP 1: Count consecutive dashes.
        // This tells us the depth of the next node.
        int j = index;
        int depth = 0;

        while (j < n && s[j] == '-') {
            depth++;
            j++;
        }

        // STEP 2: Check whether this node belongs
        // to the current recursive call.
        if (depth != expectedDepth) {
            return nullptr;
        }

        // STEP 3: Move index past the dashes.
        index = j;

        // STEP 4: Extract the node value.
        int value = 0;

        while (index < n && isdigit(s[index])) {
            value = value * 10 + (s[index] - '0');
            index++;
        }

        // STEP 5: Create the current node.
        TreeNode* node = new TreeNode(value);

        // STEP 6: Recursively construct left subtree.
        node->left = build(expectedDepth + 1);

        // STEP 7: Recursively construct right subtree.
        node->right = build(expectedDepth + 1);

        return node;
    }

public:
    TreeNode* recoverFromPreorder(string traversal) {

        s = traversal;
        index = 0;

        return build(0);
    }
};

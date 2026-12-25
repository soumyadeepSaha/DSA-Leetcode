// Problem: Given the root of a binary tree, find the length of the longest
// path between any two of its nodes. Length is counted in edges, and the path
// does not have to go through the root. An empty tree has length 0.
//
// Example 1: root = [1, 2, 3, 4, 5]              ->  3   (4 - 2 - 1 - 3)
// Example 2: root = [1, 2, null, 3, 4, 5, null, null, 6]
//                                                ->  4   (5 - 3 - 2 - 4 - 6)
//            Here the best path bends at node 2 and never touches the root.
//
// Approach: post-order DFS. Every path has one highest node where it bends, and
// the longest path bending at a node uses (left height + right height) edges,
// with height counted in nodes. So compute heights bottom-up and, while
// returning each height to the parent, update the best bend seen so far. This
// avoids recomputing heights at every node, which would cost O(n^2) on a
// skewed tree.
// Time: O(n), Space: O(h) for the recursion stack (h = tree height)
//
// struct TreeNode { int val; TreeNode *left; TreeNode *right; };
class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root) {
        int best = 0;
        height(root, best);
        return best;
    }

private:
    // Returns the number of nodes on the longest downward path from node.
    int height(TreeNode* node, int& best) {
        if (!node) return 0;

        int left = height(node->left, best);
        int right = height(node->right, best);
        best = max(best, left + right);
        return 1 + max(left, right);
    }
};

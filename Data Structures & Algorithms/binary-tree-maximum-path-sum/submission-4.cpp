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
    int maxPathSum(TreeNode* root) {
        xmax = -10000;
        checksum(root);
        return xmax;
    }
private:
    int xmax;
    int checksum(TreeNode* cur) {
        if(!cur) return -10000;

        int cval = cur->val;
        int lsum = checksum(cur->left);
        int rsum = checksum(cur->right);

        int csum = max({cval, cval+lsum, cval+rsum});
        xmax = max({xmax, csum, lsum, rsum, cval+lsum+rsum});

        // cout<<"NODE "<<cval<<"-> csum:"<<csum<<" xmax:"<<xmax<<endl;

        return csum;
    }
};

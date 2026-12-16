class Codec {
public:
    string serialize(TreeNode* root) {
        if (!root) return "";

        string ans;
        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();

            if (!cur) {
                ans += "N,";
                continue;
            }

            ans += to_string(cur->val) + ",";

            q.push(cur->left);
            q.push(cur->right);
        }

        return ans;
    }

    TreeNode* deserialize(string data) {
        if (data.empty()) return nullptr;

        stringstream ss(data);
        string val;

        getline(ss, val, ',');

        TreeNode* root = new TreeNode(stoi(val));

        queue<TreeNode*> q;
        q.push(root);

        while (!q.empty()) {
            TreeNode* cur = q.front();
            q.pop();

            if (!getline(ss, val, ',')) break;

            if (val != "N") {
                cur->left = new TreeNode(stoi(val));
                q.push(cur->left);
            }

            if (!getline(ss, val, ',')) break;

            if (val != "N") {
                cur->right = new TreeNode(stoi(val));
                q.push(cur->right);
            }
        }

        return root;
    }
};
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int val;
    Node* left;
    Node* right;
    Node(int x) : val(x), left(nullptr), right(nullptr) {}
};

Node* LCA(Node* root, int n1, int n2) {
    if (!root) return nullptr;
    if (root->val > n1 && root->val > n2)
        return LCA(root->left, n1, n2);
    if (root->val < n1 && root->val < n2)
        return LCA(root->right, n1, n2);
    return root;
}

int main() {
    Node* root = new Node(20);
    root->left = new Node(8);
    root->right = new Node(22);
    root->left->left = new Node(4);
    root->left->right = new Node(12);

    Node* lca = LCA(root, 4, 12);
    cout << "LCA of 4 and 12 is " << (lca ? lca->val : -1) << "\n"; // 8
    return 0;
}

#include <bits/stdc++.h>//build from postfix & evaluate
using namespace std;

struct Node {
    char val;
    Node* left;
    Node* right;
    Node(char v) : val(v), left(nullptr), right(nullptr) {}
};

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

Node* buildTree(string postfix) {
    stack<Node*> st;
    for (char c : postfix) {
        if (!isOperator(c)) {
            st.push(new Node(c));
        } else {
            Node* right = st.top(); st.pop();
            Node* left = st.top(); st.pop();
            Node* node = new Node(c);
            node->left = left;
            node->right = right;
            st.push(node);
        }
    }
    return st.top();
}

int evaluate(Node* root) {
    if (!root) return 0;
    if (!isOperator(root->val)) return root->val - '0';
    int leftVal = evaluate(root->left);
    int rightVal = evaluate(root->right);
    switch (root->val) {
        case '+': return leftVal + rightVal;
        case '-': return leftVal - rightVal;
        case '*': return leftVal * rightVal;
        case '/': return leftVal / rightVal;
    }
    return 0;
}

int main() {
    string postfix = "23*54*+9-";  // (2*3)+(5*4)-9 = 17
    Node* root = buildTree(postfix);
    cout << "Expression evaluates to: " << evaluate(root) << "\n";
    return 0;
}

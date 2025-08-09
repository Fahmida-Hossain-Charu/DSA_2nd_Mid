#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int key;
    struct node *left, *right, *p;
} Node;

Node* newNodeBST(int key) {
    Node* temp = malloc(sizeof(Node));
    temp->key = key;
    temp->left = temp->right = temp->p = NULL;
    return temp;
}

void TreeInsert(Node** root, Node* z) {
    Node* y = NULL;
    Node* x = *root;
    while (x != NULL) {
        y = x;
        if (z->key < x->key)
            x = x->left;
        else
            x = x->right;
    }
    z->p = y;
    if (y == NULL)
        *root = z;
    else if (z->key < y->key)
        y->left = z;
    else
        y->right = z;
}

Node* TreeSearch(Node* x, int k) {
    if (x == NULL || k == x->key)
        return x;
    if (k < x->key)
        return TreeSearch(x->left, k);
    else
        return TreeSearch(x->right, k);
}

Node* IterativeTreeSearch(Node* x, int k) {
    while (x != NULL && k != x->key) {
        if (k < x->key)
            x = x->left;
        else
            x = x->right;
    }
    return x;
}

Node* TreeMinimum(Node* x) {
    while (x->left != NULL)
        x = x->left;
    return x;
}

Node* TreeMaximum(Node* x) {
    while (x->right != NULL)
        x = x->right;
    return x;
}

Node* TreeSuccessor(Node* x) {
    if (x->right != NULL)
        return TreeMinimum(x->right);
    Node* y = x->p;
    while (y != NULL && x == y->right) {
        x = y;
        y = y->p;
    }
    return y;
}

void Transplant(Node** root, Node* u, Node* v) {
    if (u->p == NULL)
        *root = v;
    else if (u == u->p->left)
        u->p->left = v;
    else
        u->p->right = v;
    if (v != NULL)
        v->p = u->p;
}

void TreeDelete(Node** root, Node* z) {
    if (z->left == NULL)
        Transplant(root, z, z->right);
    else if (z->right == NULL)
        Transplant(root, z, z->left);
    else {
        Node* y = TreeMinimum(z->right);
        if (y->p != z) {
            Transplant(root, y, y->right);
            y->right = z->right;
            y->right->p = y;
        }
        Transplant(root, z, y);
        y->left = z->left;
        y->left->p = y;
    }
}

void InorderTraversal(Node* root) {
    if (root == NULL) return;
    InorderTraversal(root->left);
    printf("%d ", root->key);
    InorderTraversal(root->right);
}

int main() {
    Node* root = NULL;
    int keys[] = {15, 6, 18, 3, 7, 17, 20};
    int n = sizeof(keys)/sizeof(keys[0]);

    for(int i = 0; i < n; i++) {
        TreeInsert(&root, newNodeBST(keys[i]));
    }

    printf("Inorder traversal: ");
    InorderTraversal(root);
    printf("\n");

    int searchKey = 7;
    Node* found = TreeSearch(root, searchKey);
    printf("Search %d: %s\n", searchKey, found ? "Found" : "Not found");

    Node* minNode = TreeMinimum(root);
    printf("Minimum key: %d\n", minNode->key);

    Node* maxNode = TreeMaximum(root);
    printf("Maximum key: %d\n", maxNode->key);

    Node* succ = TreeSuccessor(root->left); // successor of 6
    if (succ)
        printf("Successor of 6: %d\n", succ->key);
    else
        printf("No successor\n");

    // Delete node with key 6
    Node* delNode = TreeSearch(root, 6);
    if (delNode) {
        TreeDelete(&root, delNode);
        printf("Inorder after deleting 6: ");
        InorderTraversal(root);
        printf("\n");
    }

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

typedef struct bt_node {
    int data;
    struct bt_node *left, *right;
} BTNode;

BTNode* newNode(int data) {
    BTNode* temp = malloc(sizeof(BTNode));
    temp->data = data;
    temp->left = temp->right = NULL;
    return temp;
}

void Preorder(BTNode* root) {
    if (root == NULL) return;
    printf("%d ", root->data);
    Preorder(root->left);
    Preorder(root->right);
}

void Inorder(BTNode* root) {
    if (root == NULL) return;
    Inorder(root->left);
    printf("%d ", root->data);
    Inorder(root->right);
}

void Postorder(BTNode* root) {
    if (root == NULL) return;
    Postorder(root->left);
    Postorder(root->right);
    printf("%d ", root->data);
}

int main() {
    BTNode* root = newNode(1);
    root->left = newNode(2);
    root->right = newNode(3);
    root->left->left = newNode(4);
    root->left->right = newNode(5);

    printf("Preorder traversal: ");
    Preorder(root);
    printf("\n");

    printf("Inorder traversal: ");
    Inorder(root);
    printf("\n");

    printf("Postorder traversal: ");
    Postorder(root);
    printf("\n");

    return 0;
}

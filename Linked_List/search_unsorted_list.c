#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Create unsorted linked list
struct Node* createList(int n) {
    struct Node *head = NULL, *temp = NULL, *newNode = NULL;
    int i, val;

    for (i = 0; i < n; i++) {
        printf("Enter value for node %d: ", i + 1);
        scanf("%d", &val);

        newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = val;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            temp = head;
        } else {
            temp->next = newNode;
            temp = newNode;
        }
    }
    return head;
}

// Search unsorted list
struct Node* searchUnsorted(struct Node* head, int key) {
    struct Node* current = head;
    while (current != NULL) {
        if (current->data == key)
            return current;
        current = current->next;
    }
    return NULL;
}

int main() {
    int n, key;
    struct Node *head = NULL, *found = NULL;

    printf("Enter number of nodes (unsorted): ");
    scanf("%d", &n);

    head = createList(n);

    printf("Enter value to search: ");
    scanf("%d", &key);

    found = searchUnsorted(head, key);

    if (found)
        printf("Item %d found in the list.\n", key);
    else
        printf("Item %d not found in the list.\n", key);

    return 0;
}

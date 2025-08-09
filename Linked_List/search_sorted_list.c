#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Insert in sorted linked list
void insertSorted(struct Node** head_ref, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->data = new_data;
    new_node->next = NULL;

    if (*head_ref == NULL || (*head_ref)->data >= new_data) {
        new_node->next = *head_ref;
        *head_ref = new_node;
        return;
    }

    struct Node* current = *head_ref;
    while (current->next != NULL && current->next->data < new_data) {
        current = current->next;
    }
    new_node->next = current->next;
    current->next = new_node;
}

// Create sorted linked list
struct Node* createSortedList(int n) {
    struct Node* head = NULL;
    int val, i;
    for (i = 0; i < n; i++) {
        printf("Enter value %d: ", i + 1);
        scanf("%d", &val);
        insertSorted(&head, val);
    }
    return head;
}

// Search sorted list (early exit)
struct Node* searchSorted(struct Node* head, int key) {
    struct Node* current = head;
    while (current != NULL && current->data <= key) {
        if (current->data == key)
            return current;
        current = current->next;
    }
    return NULL;
}

int main() {
    int n, key;
    struct Node* head = NULL;
    struct Node* found = NULL;

    printf("Enter number of nodes (sorted): ");
    scanf("%d", &n);

    head = createSortedList(n);

    printf("Enter value to search: ");
    scanf("%d", &key);

    found = searchSorted(head, key);

    if (found)
        printf("Item %d found in the list.\n", key);
    else
        printf("Item %d not found in the list.\n", key);

    return 0;
}

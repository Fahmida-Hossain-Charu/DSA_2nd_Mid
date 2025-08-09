#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Create linked list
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

// Insert at beginning
struct Node* insertAtBeginning(struct Node* head, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->data = new_data;
    new_node->next = head;
    return new_node;
}

// Insert at end
struct Node* insertAtEnd(struct Node* head, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->data = new_data;
    new_node->next = NULL;

    if (head == NULL) {
        return new_node;
    }

    struct Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = new_node;
    return head;
}

// Insert at given position (1-based)
struct Node* insertAtPosition(struct Node* head, int new_data, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return head;
    }

    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->data = new_data;

    if (pos == 1) {
        new_node->next = head;
        return new_node;
    }

    struct Node* temp = head;
    int i;
    for (i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Position out of bounds\n");
        free(new_node);
        return head;
    }

    new_node->next = temp->next;
    temp->next = new_node;

    return head;
}

// Insert before a given node value
struct Node* insertBeforeValue(struct Node* head, int new_data, int given_val) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->data = new_data;

    // If list empty
    if (head == NULL) {
        printf("List is empty. Inserting as first node.\n");
        new_node->next = NULL;
        return new_node;
    }

    // If given_val is in first node
    if (head->data == given_val) {
        new_node->next = head;
        return new_node;
    }

    struct Node* temp = head;
    while (temp->next != NULL && temp->next->data != given_val) {
        temp = temp->next;
    }

    if (temp->next == NULL) {
        printf("Value %d not found in the list. Insertion failed.\n", given_val);
        free(new_node);
        return head;
    }

    new_node->next = temp->next;
    temp->next = new_node;
    return head;
}

// Traverse list
void traverseList(struct Node* head) {
    struct Node* temp = head;
    printf("Linked list: ");
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int n, val, pos, given_val;
    struct Node* head = NULL;

    printf("Enter number of nodes to create: ");
    scanf("%d", &n);

    head = createList(n);

    printf("Original list:\n");
    traverseList(head);

    // Insert at beginning
    printf("Enter value to insert at beginning: ");
    scanf("%d", &val);
    head = insertAtBeginning(head, val);
    printf("After insertion at beginning:\n");
    traverseList(head);

    // Insert at end
    printf("Enter value to insert at end: ");
    scanf("%d", &val);
    head = insertAtEnd(head, val);
    printf("After insertion at end:\n");
    traverseList(head);

    // Insert at position
    printf("Enter value to insert and position: ");
    scanf("%d %d", &val, &pos);
    head = insertAtPosition(head, val, pos);
    printf("After insertion at position %d:\n", pos);
    traverseList(head);

    // Insert before given value
    printf("Enter value to insert and node value before which to insert: ");
    scanf("%d %d", &val, &given_val);
    head = insertBeforeValue(head, val, given_val);
    printf("After insertion before value %d:\n", given_val);
    traverseList(head);

    return 0;
}

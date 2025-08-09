#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Create linked list from user input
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
struct Node* insertBeginning(struct Node* head, int new_data) {
    struct Node* new_node = (struct Node*)malloc(sizeof(struct Node));
    new_node->data = new_data;
    new_node->next = head;
    head = new_node;
    return head;
}

// Traverse list (to show result)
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
    int n, val;
    struct Node* head = NULL;

    printf("Enter number of nodes to create: ");
    scanf("%d", &n);

    head = createList(n);

    printf("Original list:\n");
    traverseList(head);

    printf("Enter value to insert at beginning: ");
    scanf("%d", &val);

    head = insertBeginning(head, val);

    printf("List after insertion at beginning:\n");
    traverseList(head);

    return 0;
}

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
        printf("Enter value %d: ", i + 1);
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

// Function to insert node in sorted order into sorted linked list
struct Node* sortedInsert(struct Node* head, struct Node* newNode) {
    if (head == NULL || newNode->data <= head->data) {
        newNode->next = head;
        return newNode;
    }
    struct Node* current = head;
    while (current->next != NULL && current->next->data < newNode->data) {
        current = current->next;
    }
    newNode->next = current->next;
    current->next = newNode;
    return head;
}

// Insertion sort on linked list
struct Node* insertionSort(struct Node* head) {
    struct Node* sorted = NULL; // new sorted list
    struct Node* current = head;
    while (current != NULL) {
        struct Node* next = current->next;
        sorted = sortedInsert(sorted, current);
        current = next;
    }
    return sorted;
}

void traverseList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    int n;
    struct Node* head = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    head = createList(n);

    printf("Original list:\n");
    traverseList(head);

    head = insertionSort(head);

    printf("Sorted list after insertion sort:\n");
    traverseList(head);

    return 0;
}

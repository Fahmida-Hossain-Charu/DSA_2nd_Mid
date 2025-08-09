#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createSortedList(int n) {
    struct Node* head = NULL;
    struct Node* temp = NULL;
    struct Node* newNode = NULL;
    int i, val;
    for (i = 0; i < n; i++) {
        printf("Enter sorted value %d: ", i + 1);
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

struct Node* removeDuplicates(struct Node* head) {
    struct Node* current = head;
    while (current != NULL && current->next != NULL) {
        if (current->data == current->next->data) {
            struct Node* dup = current->next;
            current->next = current->next->next;
            free(dup);
        } else {
            current = current->next;
        }
    }
    return head;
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

    printf("Enter number of nodes (sorted list): ");
    scanf("%d", &n);

    head = createSortedList(n);

    printf("Original list:\n");
    traverseList(head);

    head = removeDuplicates(head);

    printf("List after removing duplicates:\n");
    traverseList(head);

    return 0;
}

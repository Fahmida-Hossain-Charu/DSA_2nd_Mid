#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Create sorted linked list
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

// Merge two sorted linked lists
struct Node* mergeSortedLists(struct Node* l1, struct Node* l2) {
    if (l1 == NULL) return l2;
    if (l2 == NULL) return l1;

    if (l1->data < l2->data) {
        l1->next = mergeSortedLists(l1->next, l2);
        return l1;
    } else {
        l2->next = mergeSortedLists(l1, l2->next);
        return l2;
    }
}

void traverseList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    int n1, n2;
    struct Node* l1 = NULL;
    struct Node* l2 = NULL;
    struct Node* merged = NULL;

    printf("Enter number of nodes for first sorted list: ");
    scanf("%d", &n1);
    l1 = createSortedList(n1);

    printf("Enter number of nodes for second sorted list: ");
    scanf("%d", &n2);
    l2 = createSortedList(n2);

    printf("First sorted list:\n");
    traverseList(l1);

    printf("Second sorted list:\n");
    traverseList(l2);

    merged = mergeSortedLists(l1, l2);

    printf("Merged sorted list:\n");
    traverseList(merged);

    return 0;
}

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node* createLinkedList(int n) {
    struct Node *head = NULL, *temp, *newNode;
    int data, i;

    for (i = 0; i < n; i++) {
        newNode = (struct Node*)malloc(sizeof(struct Node));
        printf("Enter data for node %d: ", i + 1);
        scanf("%d", &data);
        newNode->data = data;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
            temp = head;
        } else {
            temp->next = newNode;
            temp = temp->next;
        }
    }
    return head;
}

int main() {
    int n;
    struct Node *head;
    printf("Enter number of nodes: ");
    scanf("%d", &n);
    head = createLinkedList(n);
    printf("Linked list created.\n");
    return 0;
}

#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Create a list with cycle for testing
struct Node* createListWithCycle(int n, int pos) {
    struct Node *head = NULL, *temp = NULL, *newNode = NULL;
    struct Node* cycleNode = NULL;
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
        if (i == pos - 1) {
            cycleNode = newNode;
        }
    }
    if (pos > 0 && cycleNode != NULL) {
        temp->next = cycleNode; // create cycle
    }
    return head;
}

int detectCycle(struct Node* head) {
    struct Node *slow = head, *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
            return 1; // cycle detected
    }
    return 0; // no cycle
}

int main() {
    int n, pos;
    struct Node* head = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter position to create cycle (0 for no cycle): ");
    scanf("%d", &pos);

    head = createListWithCycle(n, pos);

    if (detectCycle(head))
        printf("Cycle detected in the list.\n");
    else
        printf("No cycle detected.\n");

    return 0;
}

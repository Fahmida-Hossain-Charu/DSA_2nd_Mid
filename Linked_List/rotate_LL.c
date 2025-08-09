#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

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

int getLength(struct Node* head) {
    int len = 0;
    while (head != NULL) {
        len++;
        head = head->next;
    }
    return len;
}

struct Node* rotateRight(struct Node* head, int k) {
    if (head == NULL || k == 0) return head;

    int len = getLength(head);
    k = k % len;
    if (k == 0) return head;

    struct Node *fast = head, *slow = head;

    // Move fast pointer k steps ahead
    for (int i = 0; i < k; i++) {
        fast = fast->next;
    }

    // Move both pointers until fast reaches the last node
    while (fast->next != NULL) {
        slow = slow->next;
        fast = fast->next;
    }

    // Rotate
    fast->next = head;
    head = slow->next;
    slow->next = NULL;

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
    int n, k;
    struct Node* head = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    head = createList(n);

    printf("Original list:\n");
    traverseList(head);

    printf("Enter rotation count k: ");
    scanf("%d", &k);

    head = rotateRight(head, k);

    printf("List after rotating right by %d:\n", k);
    traverseList(head);

    return 0;
}

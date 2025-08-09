#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createList(int n) {
    struct Node* head = NULL;
    struct Node* temp = NULL;
    struct Node* newNode = NULL;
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

// Returns nth node from end, or NULL if not found
struct Node* nthFromEnd(struct Node* head, int n) {
    struct Node* main_ptr = head;
    struct Node* ref_ptr = head;

    int count = 0;
    while (count < n) {
        if (ref_ptr == NULL) return NULL; // n > length
        ref_ptr = ref_ptr->next;
        count++;
    }

    while (ref_ptr != NULL) {
        main_ptr = main_ptr->next;
        ref_ptr = ref_ptr->next;
    }
    return main_ptr;
}

void traverseList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    int n, pos;
    struct Node* head = NULL;
    struct Node* result = NULL;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    head = createList(n);

    printf("Linked list:\n");
    traverseList(head);

    printf("Enter n (to find nth node from end): ");
    scanf("%d", &pos);

    result = nthFromEnd(head, pos);
    if (result != NULL)
        printf("The %d-th node from the end is: %d\n", pos, result->data);
    else
        printf("Position %d is greater than the length of the list.\n", pos);

    return 0;
}

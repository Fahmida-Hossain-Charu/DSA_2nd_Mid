#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

// Create list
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

// Get length of list
int getLength(struct Node* head) {
    int len = 0;
    while (head != NULL) {
        len++;
        head = head->next;
    }
    return len;
}

// Find intersection node (by reference)
struct Node* getIntersectionNode(struct Node* headA, struct Node* headB) {
    int lenA = getLength(headA);
    int lenB = getLength(headB);

    struct Node* currA = headA;
    struct Node* currB = headB;

    // Move pointer of longer list ahead by difference
    if (lenA > lenB) {
        int diff = lenA - lenB;
        while (diff--) currA = currA->next;
    } else {
        int diff = lenB - lenA;
        while (diff--) currB = currB->next;
    }

    while (currA != NULL && currB != NULL) {
        if (currA == currB)
            return currA;
        currA = currA->next;
        currB = currB->next;
    }

    return NULL;
}

void traverseList(struct Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head1 = NULL;
    struct Node* head2 = NULL;
    struct Node* intersect = NULL;

    int n1, n2, i, val;

    printf("Create first list:\n");
    printf("Enter number of nodes: ");
    scanf("%d", &n1);
    head1 = createList(n1);

    printf("Create second list:\n");
    printf("Enter number of nodes: ");
    scanf("%d", &n2);
    head2 = createList(n2);

    // For testing intersection, manually create intersection:
    // Example: connect last node of second list to some node in first list
    if (head1 != NULL && head2 != NULL) {
        struct Node* temp1 = head1;
        struct Node* temp2 = head2;

        printf("Enter intersection position in first list (0 for no intersection): ");
        int pos;
        scanf("%d", &pos);

        if (pos > 0) {
            int count = 1;
            while (count < pos && temp1 != NULL) {
                temp1 = temp1->next;
                count++;
            }
            if (temp1 != NULL) {
                while (temp2->next != NULL)
                    temp2 = temp2->next;
                temp2->next = temp1; // create intersection
            }
        }
    }

    printf("First list:\n");
    traverseList(head1);

    printf("Second list:\n");
    traverseList(head2);

    intersect = getIntersectionNode(head1, head2);

    if (intersect != NULL)
        printf("Intersection node data: %d\n", intersect->data);
    else
        printf("No intersection found.\n");

    return 0;
}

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
        printf("Enter digit %d (0-9): ", i + 1);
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

struct Node* reverseList(struct Node* head) {
    struct Node *prev = NULL, *curr = head, *next = NULL;
    while (curr != NULL) {
        next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

struct Node* addTwoNumbers(struct Node* l1, struct Node* l2) {
    l1 = reverseList(l1);
    l2 = reverseList(l2);

    struct Node* result = NULL;
    struct Node* temp = NULL;
    int carry = 0;

    while (l1 != NULL || l2 != NULL || carry) {
        int sum = carry;
        if (l1 != NULL) {
            sum += l1->data;
            l1 = l1->next;
        }
        if (l2 != NULL) {
            sum += l2->data;
            l2 = l2->next;
        }
        carry = sum / 10;
        struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
        newNode->data = sum % 10;
        newNode->next = NULL;

        if (result == NULL) {
            result = newNode;
            temp = newNode;
        } else {
            temp->next = newNode;
            temp = newNode;
        }
    }

    result = reverseList(result);
    return result;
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
    struct Node* sumList = NULL;

    printf("Enter number of digits for first number: ");
    scanf("%d", &n1);
    l1 = createList(n1);

    printf("Enter number of digits for second number: ");
    scanf("%d", &n2);
    l2 = createList(n2);

    printf("First number: ");
    traverseList(l1);

    printf("Second number: ");
    traverseList(l2);

    sumList = addTwoNumbers(l1, l2);

    printf("Sum: ");
    traverseList(sumList);

    return 0;
}

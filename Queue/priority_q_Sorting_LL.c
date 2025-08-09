#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    int priority;
    struct Node* next;
};

struct Node* front = NULL;

void insert(int data, int priority) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->priority = priority;
    newNode->next = NULL;

    if (front == NULL || priority < front->priority) {
        newNode->next = front;
        front = newNode;
    } else {
        struct Node* temp = front;
        while (temp->next != NULL && temp->next->priority <= priority)
            temp = temp->next;
        newNode->next = temp->next;
        temp->next = newNode;
    }
}

int delete() {
    if (front == NULL) return -1;
    struct Node* temp = front;
    int data = temp->data;
    front = front->next;
    free(temp);
    return data;
}

void priorityQueueSort(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        insert(arr[i], arr[i]); // Using data as priority for sorting
    }
    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        int val = delete();
        printf("%d ", val);
    }
    printf("\n");
}

int main() {
    int arr[] = {5, 3, 8, 1, 7};
    int n = sizeof(arr) / sizeof(arr[0]);
    priorityQueueSort(arr, n);
    return 0;
}

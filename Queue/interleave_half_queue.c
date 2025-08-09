#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

void enqueue(Queue* q, int val) {
    q->data[++q->rear] = val;
    if (q->front == -1) q->front = 0;
}

int dequeue(Queue* q) {
    if (q->front == -1 || q->front > q->rear) return -1;
    return q->data[q->front++];
}

int size(Queue* q) {
    if (q->front == -1) return 0;
    return q->rear - q->front + 1;
}

void interleaveQueue(Queue* q) {
    int n = size(q);
    if (n % 2 != 0) {
        printf("Queue size must be even.\n");
        return;
    }
    int half = n / 2;
    int* firstHalf = (int*)malloc(half * sizeof(int));
    for (int i = 0; i < half; i++)
        firstHalf[i] = dequeue(q);
    for (int i = 0; i < half; i++)
        enqueue(q, firstHalf[i]);
    for (int i = 0; i < half; i++) {
        int x = dequeue(q);
        int y = dequeue(q);
        enqueue(q, x);
        enqueue(q, y);
    }
    free(firstHalf);
}

void display(Queue* q) {
    if (q->front == -1 || q->front > q->rear) {
        printf("Queue is empty.\n");
        return;
    }
    for (int i = q->front; i <= q->rear; i++)
        printf("%d ", q->data[i]);
    printf("\n");
}

int main() {
    Queue q = {.front = -1, .rear = -1};
    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    enqueue(&q, 4);
    enqueue(&q, 5);
    enqueue(&q, 6);

    printf("Original queue: ");
    display(&q);

    interleaveQueue(&q);

    printf("Interleaved queue: ");
    display(&q);

    return 0;
}
// What it is:
// Given a queue with an even number of elements, rearrange it so that the elements from the first half and second half are interleaved.

// Example:
// Input: 1 2 3 4 5 6
// Output: 1 4 2 5 3 6
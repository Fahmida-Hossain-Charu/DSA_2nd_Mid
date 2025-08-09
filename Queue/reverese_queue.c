#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int front, rear;
} Queue;

void enqueue(Queue* q, int val) {
    if (q->rear == MAX - 1) return;
    q->data[++q->rear] = val;
    if (q->front == -1) q->front = 0;
}

int dequeue(Queue* q) {
    if (q->front == -1 || q->front > q->rear) return -1;
    return q->data[q->front++];
}

int isEmpty(Queue* q) {
    return (q->front == -1 || q->front > q->rear);
}

void reverseQueue(Queue* q) {
    if (isEmpty(q)) return;
    int val = dequeue(q);
    reverseQueue(q);
    enqueue(q, val);
}

void display(Queue* q) {
    if (isEmpty(q)) {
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

    printf("Original queue: ");
    display(&q);

    reverseQueue(&q);

    printf("Reversed queue: ");
    display(&q);

    return 0;
}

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

// Stack using two queues
typedef struct {
    Queue q1, q2;
} Stack;

void push(Stack* s, int val) {
    enqueue(&s->q1, val);
}

int pop(Stack* s) {
    if (isEmpty(&s->q1)) return -1;
    while (s->q1.front != s->q1.rear) {
        enqueue(&s->q2, dequeue(&s->q1));
    }
    int popped = dequeue(&s->q1);
    Queue temp = s->q1;
    s->q1 = s->q2;
    s->q2 = temp;
    s->q2.front = s->q2.rear = -1; // reset q2
    return popped;
}

int main() {
    Stack s = {.q1 = {.front = -1, .rear = -1}, .q2 = {.front = -1, .rear = -1}};
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);

    printf("Popped: %d\n", pop(&s));
    printf("Popped: %d\n", pop(&s));
    printf("Popped: %d\n", pop(&s));
    printf("Popped: %d\n", pop(&s)); // empty

    return 0;
}

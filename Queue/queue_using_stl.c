#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int top;
} Stack;

void push(Stack* s, int val) {
    if (s->top == MAX - 1) return;
    s->data[++s->top] = val;
}

int pop(Stack* s) {
    if (s->top == -1) return -1;
    return s->data[s->top--];
}

int isEmpty(Stack* s) {
    return s->top == -1;
}

// Queue using two stacks
typedef struct {
    Stack s1, s2;
} Queue;

void enqueue(Queue* q, int val) {
    push(&q->s1, val);
}

int dequeue(Queue* q) {
    if (isEmpty(&q->s2)) {
        while (!isEmpty(&q->s1)) {
            push(&q->s2, pop(&q->s1));
        }
    }
    return pop(&q->s2);
}

int main() {
    Queue q = {.s1 = {.top = -1}, .s2 = {.top = -1}};
    enqueue(&q, 10);
    enqueue(&q, 20);
    enqueue(&q, 30);

    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q));
    printf("Dequeued: %d\n", dequeue(&q)); // empty

    return 0;
}

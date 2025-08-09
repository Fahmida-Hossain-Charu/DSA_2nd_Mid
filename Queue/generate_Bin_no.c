#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000

typedef struct {
    char* data[MAX];
    int front, rear;
} Queue;

void enqueue(Queue* q, char* val) {
    q->data[++q->rear] = val;
    if (q->front == -1) q->front = 0;
}

char* dequeue(Queue* q) {
    if (q->front == -1 || q->front > q->rear) return NULL;
    return q->data[q->front++];
}

int isEmpty(Queue* q) {
    return (q->front == -1 || q->front > q->rear);
}

void generateBinaryNumbers(int n) {
    Queue q = {.front = -1, .rear = -1};
    enqueue(&q, strdup("1"));

    for (int i = 1; i <= n; i++) {
        char* s1 = dequeue(&q);
        printf("%s\n", s1);

        int len = strlen(s1);
        char* s2 = (char*)malloc(len + 2);
        strcpy(s2, s1);
        s2[len] = '0';
        s2[len+1] = '\0';

        char* s3 = (char*)malloc(len + 2);
        strcpy(s3, s1);
        s3[len] = '1';
        s3[len+1] = '\0';

        enqueue(&q, s2);
        enqueue(&q, s3);
        free(s1);
    }
}

int main() {
    int n = 10;
    generateBinaryNumbers(n);
    return 0;
}

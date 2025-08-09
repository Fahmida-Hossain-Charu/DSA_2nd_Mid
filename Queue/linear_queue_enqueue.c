#include <stdio.h>
#define MAX 5

int queue[MAX], front = -1, rear = -1;

void enqueue(int element) {
    if (rear == MAX - 1) {
        printf("Queue is full.\n");
        return;
    }
    if (front == -1) front = 0;
    queue[++rear] = element;
    printf("Inserted %d\n", element);
}

int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);
    return 0;
}

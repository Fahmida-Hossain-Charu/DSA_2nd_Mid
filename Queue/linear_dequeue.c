#include <stdio.h>
#define MAX 5

int queue[MAX], front = 0, rear = 2;

void dequeue() {
    if (front > rear || front == -1) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Deleted element: %d\n", queue[front++]);
}

int main() {
    // sample queue initialization
    queue[0] = 10; queue[1] = 20; queue[2] = 30;
    dequeue();
    dequeue();
    dequeue();
    dequeue(); // one extra to show empty
    return 0;
}

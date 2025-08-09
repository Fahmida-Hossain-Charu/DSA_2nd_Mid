#include <stdio.h>
#define MAX 5

int queue[MAX], front = 0, rear = 2;

void display() {
    if (front > rear || front == -1) {
        printf("Queue is empty.\n");
        return;
    }
    printf("Queue elements: ");
    for (int i = front; i <= rear; i++)
        printf("%d ", queue[i]);
    printf("\n");
}

int main() {
    queue[0] = 10; queue[1] = 20; queue[2] = 30;
    display();
    return 0;
}

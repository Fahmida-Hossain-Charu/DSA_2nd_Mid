#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *arr;
    int front, rear;
    int size;
} Deque;

Deque* createDeque(int size) {
    Deque* dq = (Deque*)malloc(sizeof(Deque));
    dq->arr = (int*)malloc(size * sizeof(int));
    dq->front = 0;
    dq->rear = -1;
    dq->size = size;
    return dq;
}

int isEmpty(Deque* dq) {
    return dq->rear < dq->front;
}

void pushBack(Deque* dq, int val) {
    dq->arr[++dq->rear] = val;
}

void popBack(Deque* dq) {
    dq->rear--;
}

int front(Deque* dq) {
    return dq->arr[dq->front];
}

void popFront(Deque* dq) {
    dq->front++;
}

void slidingWindowMax(int arr[], int n, int k) {
    Deque* dq = createDeque(n);
    int i;

    for (i = 0; i < k; i++) {
        while (!isEmpty(dq) && arr[i] >= arr[dq->arr[dq->rear]])
            popBack(dq);
        pushBack(dq, i);
    }

    for (; i < n; i++) {
        printf("%d ", arr[dq->arr[dq->front]]);
        while (!isEmpty(dq) && dq->arr[dq->front] <= i - k)
            popFront(dq);
        while (!isEmpty(dq) && arr[i] >= arr[dq->arr[dq->rear]])
            popBack(dq);
        pushBack(dq, i);
    }
    printf("%d\n", arr[dq->arr[dq->front]]);
    free(dq->arr);
    free(dq);
}

int main() {
    int arr[] = {1,3,-1,-3,5,3,6,7};
    int n = sizeof(arr)/sizeof(arr[0]);
    int k = 3;
    slidingWindowMax(arr, n, k);
    return 0;
}
// What is the problem exactly?
// You have:

// An integer array, say: [1, 3, -1, -3, 5, 3, 6, 7]

// A window size k (for example, 3)

// You want to find the maximum value in every sliding window of size k as it moves from the start to the end of the array.

// Example:

// Window 1: [1, 3, -1] → max is 3

// Window 2: [3, -1, -3] → max is 3

// Window 3: [-1, -3, 5] → max is 5

// Window 4: [-3, 5, 3] → max is 5

// Window 5: [5, 3, 6] → max is 6

// Window 6: [3, 6, 7] → max is 7

// Output: [3, 3, 5, 5, 6, 7]
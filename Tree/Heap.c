#include <stdio.h>
#include <limits.h>

int heap_size;

int left(int i) { return 2*i; }
int right(int i) { return 2*i + 1; }
int parent(int i) { return i/2; }

void MaxHeapify(int A[], int i) {
    int l = left(i), r = right(i), largest = i;
    if (l <= heap_size && A[l] > A[largest]) largest = l;
    if (r <= heap_size && A[r] > A[largest]) largest = r;
    if (largest != i) {
        int temp = A[i]; A[i] = A[largest]; A[largest] = temp;
        MaxHeapify(A, largest);
    }
}

void BuildMaxHeap(int A[], int length) {
    heap_size = length;
    for (int i = length/2; i >= 1; i--)
        MaxHeapify(A, i);
}

void HeapSort(int A[], int length) {
    BuildMaxHeap(A, length);
    for (int i = length; i >= 2; i--) {
        int temp = A[1]; A[1] = A[i]; A[i] = temp;
        heap_size--;
        MaxHeapify(A, 1);
    }
}

int HeapMaximum(int A[]) {
    return A[1];
}

int HeapExtractMax(int A[]) {
    if (heap_size < 1) {
        printf("Heap underflow\n");
        return INT_MIN;
    }
    int max = A[1];
    A[1] = A[heap_size];
    heap_size--;
    MaxHeapify(A, 1);
    return max;
}

void HeapIncreaseKey(int A[], int i, int key) {
    if (key < A[i]) {
        printf("New key is smaller than current key\n");
        return;
    }
    A[i] = key;
    while (i > 1 && A[parent(i)] < A[i]) {
        int temp = A[i]; A[i] = A[parent(i)]; A[parent(i)] = temp;
        i = parent(i);
    }
}

void MaxHeapInsert(int A[], int key) {
    heap_size++;
    A[heap_size] = INT_MIN;
    HeapIncreaseKey(A, heap_size, key);
}

void printHeap(int A[], int n) {
    for (int i = 1; i <= n; i++)
        printf("%d ", A[i]);
    printf("\n");
}

int main() {
    int A[20] = {-1, 16, 14, 10, 8, 7, 9, 3, 2, 4, 1};
    int length = 10;

    BuildMaxHeap(A, length);
    printf("Max heap: ");
    printHeap(A, heap_size);

    printf("Heap maximum: %d\n", HeapMaximum(A));

    printf("Extract max: %d\n", HeapExtractMax(A));
    printf("Heap after extract max: ");
    printHeap(A, heap_size);

    HeapIncreaseKey(A, 5, 15);
    printf("Heap after increase key at index 5 to 15: ");
    printHeap(A, heap_size);

    MaxHeapInsert(A, 17);
    printf("Heap after insert 17: ");
    printHeap(A, heap_size);

    HeapSort(A, heap_size);
    printf("Heap after HeapSort (sorted): ");
    for(int i = 1; i <= length; i++) printf("%d ", A[i]);
    printf("\n");

    return 0;
}

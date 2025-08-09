#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point data[MAX*MAX];
    int front, rear;
} Queue;

void enqueue(Queue* q, Point p) {
    q->data[++q->rear] = p;
    if (q->front == -1) q->front = 0;
}

Point dequeue(Queue* q) {
    return q->data[q->front++];
}

int isEmpty(Queue* q) {
    return (q->front == -1 || q->front > q->rear);
}

int minTimeToRot(int grid[MAX][MAX], int R, int C) {
    Queue q = {.front = -1, .rear = -1};
    int time = 0, fresh = 0;

    for (int i=0; i<R; i++) {
        for (int j=0; j<C; j++) {
            if (grid[i][j] == 2) enqueue(&q, (Point){i,j});
            else if (grid[i][j] == 1) fresh++;
        }
    }
    int dx[] = {-1,1,0,0};
    int dy[] = {0,0,-1,1};

    while (!isEmpty(&q)) {
        int size = q.rear - q.front + 1;
        int rotten_this_round = 0;
        for (int i=0; i<size; i++) {
            Point p = dequeue(&q);
            for (int d=0; d<4; d++) {
                int nx = p.x + dx[d];
                int ny = p.y + dy[d];
                if (nx >= 0 && nx < R && ny >= 0 && ny < C && grid[nx][ny] == 1) {
                    grid[nx][ny] = 2;
                    enqueue(&q, (Point){nx, ny});
                    fresh--;
                    rotten_this_round = 1;
                }
            }
        }
        if (rotten_this_round) time++;
    }
    return fresh == 0 ? time : -1;
}

int main() {
    int grid[MAX][MAX] = {
        {2,1,1},
        {1,1,0},
        {0,1,1}
    };
    int R = 3, C = 3;
    int result = minTimeToRot(grid, R, C);
    if (result == -1) printf("All oranges cannot rot.\n");
    else printf("Minimum time to rot all oranges: %d\n", result);
    return 0;
}
// What it is:
// You have a grid representing oranges:

// 0 = empty cell

// 1 = fresh orange

// 2 = rotten orange

// Every minute, rotten oranges rot adjacent fresh oranges (up/down/left/right).
// The task is to find the minimum time required to rot all oranges or determine if it's impossible.
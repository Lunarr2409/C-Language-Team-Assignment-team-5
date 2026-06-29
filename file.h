#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE 100
#define FILE_NAME "tasks.txt"

typedef struct Task {
    int id;
    char title[MAX_TITLE];
    char deadline[50];
    int status; // 0 = pending, 1 = done
    struct Task* next;
} Task;

typedef struct {
    Task* front;
    Task* rear;
} Queue;

// Initialize queue
void initQueue(Queue* q) {
    q->front = q->rear = NULL;
}

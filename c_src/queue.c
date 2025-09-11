#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "queue.h"


Queue* create_queue() {
    Queue* q = (Queue*)malloc(sizeof(Queue));
    if (q == NULL) {
        fprintf(stderr, "Failed to allocate memory for queue.\n");
        return NULL;
    }
 
    q->front = -1;
    q->rear = -1;
    return q;
}


int is_queue_full(Queue* q) {
    return q->rear == MAX_QUEUE_SIZE - 1;
}

int is_queue_empty(Queue* q) {
    return q->front == -1 || q->front > q->rear;
}

void enqueue(Queue* q, int item) {
    if (is_queue_full(q)) {
        printf("Queue Overflow: Cannot add item, queue is full.\n");
        return;
    }
    if (q->front == -1) {
        q->front = 0;
    }
    q->items[++(q->rear)] = item;
}


int dequeue(Queue* q) {
    if (is_queue_empty(q)) {
        printf("Queue Underflow: Cannot remove item, queue is empty.\n");
        return -1;
    }
    return q->items[(q->front)++];
}


int peek_queue(Queue* q) {
    if (is_queue_empty(q)) {
        printf("Queue is empty. Nothing to peek.\n");
        return -1;
    }
    return q->items[q->front];
}


char* queue_to_json(Queue* q) {
    char* buffer = (char*)malloc(1024 * sizeof(char));
    if (buffer == NULL) {
        fprintf(stderr, "Failed to allocate memory for JSON.\n");
        return NULL;
    }

    char temp[20];
    sprintf(buffer, "{\"type\":\"queue\", \"max_size\":%d, \"front\":%d, \"rear\":%d, \"elements\":[",
            MAX_QUEUE_SIZE, q->front, q->rear);

 
    for (int i = q->front; i <= q->rear; i++) {
        sprintf(temp, "%d", q->items[i]);
        strcat(buffer, temp);
        if (i < q->rear) strcat(buffer, ",");
    }

    strcat(buffer, "]}");
    return buffer;
}

#ifndef QUEUE_H
#define QUEUE_H

#define MAX_QUEUE_SIZE 50

typedef struct {
    int items[MAX_QUEUE_SIZE];
    int front;
    int rear;  
} Queue;

Queue* create_queue();

int is_queue_full(Queue* q);

int is_queue_empty(Queue* q);

void enqueue(Queue* q, int item);

int dequeue(Queue* q);

int peek_queue(Queue* q);

char* queue_to_json(Queue* q);

#endif 

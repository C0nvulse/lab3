#ifndef QUEUE_H
#define QUEUE_H

typedef struct Node {
    int value;
    struct Node *next;
    struct Node *prev;
} Node;

typedef struct {
    Node *first;
    Node *last;
    int size;
} Queue;

int enqueue(Queue *q, int value);
void dequeue(Queue *q);
void clear_queue(Queue *q);
int copy_queue(Queue *from, Queue *to);

#endif

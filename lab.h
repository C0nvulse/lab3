#ifndef LAB_H
#define LAB_H

#include <stdio.h>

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
int read_queue(FILE *file, Queue *q);
void print_queue(FILE *file, Queue *q);
int copy_queue(Queue *from, Queue *to);
void selection_sort(Queue *q);
void quick_sort(Node *first, Node *last, int n);
double now_ms(void);
int sort_and_save(Queue *q);
int show_file(char *name);
int benchmark(void);

#endif

#include "queue.h"
#include <stdlib.h>

int enqueue(Queue *q, int value)
{
    Node *p = malloc(sizeof(Node));
    if (p == NULL)
        return 0;
    p->value = value;
    p->next = NULL;
    p->prev = q->last;
    if (q->last == NULL)
        q->first = p;
    else
        q->last->next = p;
    q->last = p;
    q->size++;
    return 1;
}

void dequeue(Queue *q)
{
    Node *p = q->first;
    if (p == NULL)
        return;
    q->first = p->next;
    if (q->first == NULL)
        q->last = NULL;
    else
        q->first->prev = NULL;
    free(p);
    q->size--;
}

void clear_queue(Queue *q)
{
    while (q->first != NULL)
        dequeue(q);
}

int copy_queue(Queue *from, Queue *to)
{
    for (Node *p = from->first; p != NULL; p = p->next)
        if (!enqueue(to, p->value))
            return 0;
    return 1;
}

#ifndef SORT_H
#define SORT_H

#include "queue.h"

void selection_sort(Queue *q);
void quick_sort(Node *first, Node *last, int n);
double now_ms(void);

#endif

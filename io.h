#ifndef IO_H
#define IO_H

#include <stdio.h>
#include "queue.h"

int read_queue(FILE *file, Queue *q);
void print_queue(FILE *file, Queue *q);
int sort_and_save(Queue *q);
int show_file(char *name);

#endif

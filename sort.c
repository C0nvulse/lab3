#include "sort.h"
#include <windows.h>

static void swap(Node *a, Node *b)
{
    int temp = a->value;
    a->value = b->value;
    b->value = temp;
}

void selection_sort(Queue *q)
{
    for (Node *i = q->first; i != NULL; i = i->next) {
        Node *min = i;
        for (Node *j = i->next; j != NULL; j = j->next)
            if (j->value < min->value)
                min = j;
        swap(i, min);
    }
}

void quick_sort(Node *first, Node *last, int n)
{
    while (n > 1) {
        Node *middle = first;
        for (int k = 0; k < n / 2; k++)
            middle = middle->next;
        int pivot = middle->value;
        Node *left = first, *right = last;
        int i = 0, j = n - 1;

        while (i <= j) {
            while (i <= j && left->value < pivot) {
                left = left->next;
                i++;
            }
            while (i <= j && right->value > pivot) {
                right = right->prev;
                j--;
            }
            if (i <= j) {
                swap(left, right);
                left = left->next;
                right = right->prev;
                i++;
                j--;
            }
        }

        if (j + 1 < n - i) {
            quick_sort(first, right, j + 1);
            first = left;
            n = n - i;
        } else {
            quick_sort(left, last, n - i);
            last = right;
            n = j + 1;
        }
    }
}

double now_ms(void)
{
    LARGE_INTEGER ticks, frequency;
    QueryPerformanceCounter(&ticks);
    QueryPerformanceFrequency(&frequency);
    return 1000.0 * ticks.QuadPart / frequency.QuadPart;
}

#include "lab.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <windows.h>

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

int read_queue(FILE *file, Queue *q)
{
    char line[120000];
    if (!fgets(line, sizeof line, file))
        return feof(file) ? 0 : -1;
    if (!strchr(line, '\n') && !feof(file)) {
        int c;
        while ((c = fgetc(file)) != '\n' && c != EOF) {}
        return -1;
    }
    char *word = strtok(line, " \t\r\n");
    if (word == NULL)
        return -1;
    while (word != NULL) {
        char *end;
        errno = 0;
        long value = strtol(word, &end, 10);
        if (*end != '\0' || errno == ERANGE || value < INT_MIN ||
            value > INT_MAX || !enqueue(q, (int)value)) {
            clear_queue(q);
            return -1;
        }
        word = strtok(NULL, " \t\r\n");
    }
    return 1;
}

void print_queue(FILE *file, Queue *q)
{
    for (Node *p = q->first; p != NULL; p = p->next)
        fprintf(file, "%d ", p->value);
    fprintf(file, "\n");
}

int copy_queue(Queue *from, Queue *to)
{
    for (Node *p = from->first; p != NULL; p = p->next)
        if (!enqueue(to, p->value))
            return 0;
    return 1;
}

void swap(Node *a, Node *b)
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

int sort_and_save(Queue *q)
{
    Queue copy = {0};
    if (!copy_queue(q, &copy)) {
        clear_queue(&copy);
        return 0;
    }
    FILE *file = fopen("result.txt", "w");
    if (file == NULL) {
        clear_queue(&copy);
        return 0;
    }
    print_queue(file, q);
    double start = now_ms();
    selection_sort(q);
    double selection = now_ms() - start;
    print_queue(file, q);
    int ok = !ferror(file);
    if (fclose(file) != 0)
        ok = 0;

    start = now_ms();
    quick_sort(copy.first, copy.last, copy.size);
    double hoare = now_ms() - start;
    printf("После прямого выбора: ");
    print_queue(stdout, q);
    printf("После Хоара: ");
    print_queue(stdout, &copy);
    printf("Прямой выбор: %.6f мс\nХоар: %.6f мс\n", selection, hoare);
    clear_queue(&copy);
    return ok;
}

int show_file(char *name)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        printf("Файл не найден.\n");
        return 1;
    }
    Queue a = {0}, b = {0};
    if (read_queue(file, &a) == 1 && read_queue(file, &b) == 1 && a.size == b.size) {
        printf("Исходный ряд: ");
        print_queue(stdout, &a);
        printf("Отсортированный ряд: ");
        print_queue(stdout, &b);
    } else {
        printf("Неверное содержимое файла.\n");
        fclose(file);
        clear_queue(&a);
        clear_queue(&b);
        return 1;
    }
    fclose(file);
    clear_queue(&a);
    clear_queue(&b);
    return 0;
}

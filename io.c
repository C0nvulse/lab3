#include "io.h"
#include "sort.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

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

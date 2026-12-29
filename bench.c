#include "bench.h"
#include "io.h"
#include "sort.h"

#define RUNS 10

static double mean(double times[])
{
    double sum = 0;
    for (int i = 0; i < RUNS; i++)
        sum += times[i];
    return sum / RUNS;
}

static int measure_size(int n, double selection[], double hoare[])
{
    char name[40];
    sprintf(name, "data/%d.txt", n);
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        printf("Не удалось открыть %s\n", name);
        return 0;
    }

    for (int i = 0; i < RUNS; i++) {
        Queue a = {0}, b = {0};

        // Для каждой пары замеров берём новую строку и копируем её для Хоара.
        if (read_queue(file, &a) != 1 || a.size != n || !copy_queue(&a, &b)) {
            printf("Ошибка подготовки очередей: %s, строка %d.\n", name, i + 1);
            clear_queue(&a);
            clear_queue(&b);
            fclose(file);
            return 0;
        }

        double start = now_ms();
        selection_sort(&a);
        selection[i] = now_ms() - start;

        start = now_ms();
        quick_sort(b.first, b.last, b.size);
        hoare[i] = now_ms() - start;

        clear_queue(&a);
        clear_queue(&b);
    }

    fclose(file);
    return 1;
}

static void write_header(FILE *out)
{
    fprintf(out, "%c%c%c", 239, 187, 191); // Метка UTF-8 для Excel.
    fprintf(out, "Размер;Среднее выбора, мс;Среднее Хоара, мс");
    for (int i = 1; i <= RUNS; i++)
        fprintf(out, ";Выбор %d", i);
    for (int i = 1; i <= RUNS; i++)
        fprintf(out, ";Хоар %d", i);
    fprintf(out, "\n");
}

static void write_row(FILE *out, int n, double selection[], double hoare[])
{
    fprintf(out, "%d;%.9f;%.9f", n, mean(selection), mean(hoare));
    for (int i = 0; i < RUNS; i++)
        fprintf(out, ";%.9f", selection[i]);
    for (int i = 0; i < RUNS; i++)
        fprintf(out, ";%.9f", hoare[i]);
    fprintf(out, "\n");
}

int benchmark(void)
{
    FILE *out = fopen("times.csv", "w");
    if (out == NULL)
        return 1;

    write_header(out);
    double selection[RUNS], hoare[RUNS];
    int n = 100;
    while (n <= 15000) {
        if (!measure_size(n, selection, hoare)) {
            fclose(out);
            return 1;
        }

        write_row(out, n, selection, hoare);
        printf("Размер: %d, замеры готовы.\n", n);

        if (n < 500)
            n += 100;
        else
            n += 500;
    }

    fclose(out);
    printf("Таблица сохранена в times.csv.\n");
    return 0;
}

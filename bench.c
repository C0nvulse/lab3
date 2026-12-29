#include "bench.h"
#include "io.h"
#include "sort.h"
#include <math.h>

#define RUNS 10

static double mean(double times[])
{
    double sum = 0;
    for (int i = 0; i < RUNS; i++)
        sum += times[i];
    return sum / RUNS;
}

static double error(double times[], double avg)
{
    double sum = 0;
    for (int i = 0; i < RUNS; i++) {
        double d = times[i] - avg;
        sum += d * d;
    }
    return 2.262157 * sqrt(sum / (RUNS - 1) / RUNS);
}

int benchmark(void)
{
    int sizes[] = {500, 1000, 1500, 2000, 3000, 4000, 6000, 8000};
    FILE *out = fopen("times.csv", "w");
    if (out == NULL)
        return 1;

    fprintf(out, "%c%c%c", 239, 187, 191);
    fprintf(out, "Размер;Прямой выбор, мс;Хоар, мс;Выбор, интервал;Хоар, интервал");
    for (int i = 1; i <= RUNS; i++)
        fprintf(out, ";Выбор %d", i);
    for (int i = 1; i <= RUNS; i++)
        fprintf(out, ";Хоар %d", i);
    fprintf(out, "\n");

    for (int i = 0; i < 8; i++) {
        char name[40];
        sprintf(name, "data/%d.txt", sizes[i]);
        FILE *file = fopen(name, "r");
        if (file == NULL) {
            fclose(out);
            printf("Не удалось открыть %s\n", name);
            return 1;
        }

        double selection[RUNS], hoare[RUNS];
        for (int run = 0; run < RUNS; run++) {
            Queue a = {0}, b = {0};
            if (read_queue(file, &a) != 1 || a.size != sizes[i] || !copy_queue(&a, &b)) {
                clear_queue(&a);
                clear_queue(&b);
                fclose(file);
                fclose(out);
                return 1;
            }

            double start = now_ms();
            selection_sort(&a);
            selection[run] = now_ms() - start;

            start = now_ms();
            quick_sort(b.first, b.last, b.size);
            hoare[run] = now_ms() - start;

            clear_queue(&a);
            clear_queue(&b);
        }
        fclose(file);

        double a = mean(selection);
        double b = mean(hoare);
        fprintf(out, "%d;%.9f;%.9f;%.9f;%.9f", sizes[i], a, b,
                error(selection, a), error(hoare, b));
        for (int run = 0; run < RUNS; run++)
            fprintf(out, ";%.9f", selection[run]);
        for (int run = 0; run < RUNS; run++)
            fprintf(out, ";%.9f", hoare[run]);
        fprintf(out, "\n");
        printf("Размер: %d, замеры готовы.\n", sizes[i]);
    }

    fclose(out);
    printf("Таблица сохранена в times.csv.\n");
    return 0;
}

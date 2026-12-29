#include "bench.h"
#include "io.h"
#include "sort.h"

int benchmark(void)
{
    int sizes[] = {500, 1000, 1500, 2000, 3000, 4000, 6000, 8000};
    FILE *out = fopen("times.csv", "w");
    if (out == NULL)
        return 1;
    fprintf(out, "%c%c%c", 239, 187, 191);
    fprintf(out, "Размер;Прямой выбор, мс;Хоар, мс\n");

    for (int i = 0; i < 8; i++) {
        char name[40];
        sprintf(name, "data/%d.txt", sizes[i]);
        FILE *file = fopen(name, "r");
        if (file == NULL) {
            fclose(out);
            printf("Не удалось открыть %s\n", name);
            return 1;
        }
        double selection = 0, hoare = 0;
        for (int run = 0; run < 10; run++) {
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
            selection += now_ms() - start;
            start = now_ms();
            quick_sort(b.first, b.last, b.size);
            hoare += now_ms() - start;
            clear_queue(&a);
            clear_queue(&b);
        }
        fclose(file);
        fprintf(out, "%d;%.6f;%.6f\n", sizes[i], selection / 10, hoare / 10);
        printf("Размер: %d, замеры готовы.\n", sizes[i]);
    }
    fclose(out);
    printf("Таблица сохранена в times.csv.\n");
    return 0;
}

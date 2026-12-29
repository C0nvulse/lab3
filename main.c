#include "io.h"
#include "bench.h"
#include <string.h>
#include <windows.h>

int main(int argc, char *argv[])
{
    SetConsoleOutputCP(CP_UTF8);

    if (argc == 3 && strcmp(argv[1], "--file") == 0)
        return show_file(argv[2]);

    if (argc == 2 && strcmp(argv[1], "--bench") == 0)
        return benchmark();

    if (argc != 1) {
        printf("Неверные аргументы запуска.\n");
        return 1;
    }

    while (1) {
        Queue q = {0};
        printf("Введите числа через пробел: ");
        int status = read_queue(stdin, &q);
        if (status == 0)
            return 0;
        if (status == -1) {
            printf("Ошибка ввода. Попробуйте снова.\n");
            if (ferror(stdin))
                return 1;
            continue;
        }

        int ok = sort_and_save(&q);
        clear_queue(&q);
        if (!ok) {
            printf("Ошибка обработки ряда.\n");
            return 1;
        }

        char answer[20];
        printf("Повторить? 1 - да, 0 - нет: ");
        if (!fgets(answer, sizeof answer, stdin) || answer[0] != '1')
            return 0;
    }
}

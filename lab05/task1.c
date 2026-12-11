#include <stdio.h>
#include <windows.h>

int divide_integers(const int *a, const int *b, int *quotient, int *remainder) {
    if (a == NULL || b == NULL || quotient == NULL || remainder == NULL) {
        return 1;
    }

    if (*b == 0) {
        return 1;
    }

    *quotient = *a / *b;
    *remainder = *a % *b;

    return 0;
}

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int a = 0;
    int b = 0;
    int quotient = 0;
    int remainder = 0;

    printf("Введіть два цілих числа (A та B): ");
    if (scanf("%d %d", &a, &b) != 2) {
        printf("Помилка: некоректне введення.\n");
        return 1;
    }

    if (divide_integers(&a, &b, &quotient, &remainder) == 0) {
        printf("Результат ділення %d на %d:\n", a, b);
        printf("  Частка:  %d\n", quotient);
        printf("  Залишок: %d\n", remainder);
    } else {
        printf("Помилка: ділення на нуль або передано NULL-покажчик.\n");
    }

    if (divide_integers(&a, &b, NULL, &remainder) != 0) {
        printf("Тест захисту (NULL): функція коректно повернула код помилки 1.\n");
    }

    return 0;
}
#include <stddef.h>
#include <stdio.h>
#include <windows.h>

void print_array(const int *arr, size_t size) {
    if (arr == NULL) {
        return;
    }

    for (size_t i = 0; i < size; i++) {
        printf("%d ", *(arr + i));
    }
    printf("\n");
}

int reverse_array(int *arr, size_t size) {
    if (arr == NULL || size == 0) {
        return 1;
    }

    int *left_ptr = arr;
    int *right_ptr = arr + (size - 1);

    while (left_ptr < right_ptr) {
        ptrdiff_t distance = right_ptr - left_ptr;
        printf("Обмін елементів на відстані %td: %d <-> %d\n",
               distance, *left_ptr, *right_ptr);

        int temp = *left_ptr;
        *left_ptr = *right_ptr;
        *right_ptr = temp;

        left_ptr++;
        right_ptr--;
    }

    return 0;
}

int main(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int buffer[] = {10, 20, 30, 40, 50, 60, 70};
    size_t size = sizeof(buffer) / sizeof(*buffer);

    printf("Початковий масив: ");
    print_array(buffer, size);

    if (reverse_array(buffer, size) == 0) {
        printf("Реверсований масив: ");
        print_array(buffer, size);
    } else {
        printf("Помилка обробки буфера.\n");
    }

    return 0;
}
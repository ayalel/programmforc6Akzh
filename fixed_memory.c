#include <stdio.h>
#include <stdlib.h>

#define ELEMENT_COUNT 10

int main(void) {
    size_t bytes = ELEMENT_COUNT * sizeof(int);
    int *numbers = malloc(bytes);

    if (numbers == NULL) {
        perror("Ошибка malloc");
        return EXIT_FAILURE;
    }

    printf("Исправленная программа без утечки памяти\n");
    printf("Выделено памяти: %zu байт\n", bytes);
    printf("Адрес выделенной памяти: %p\n", (void *)numbers);

    for (size_t i = 0; i < ELEMENT_COUNT; ++i) {
        numbers[i] = (int)(i + 1) * 10;
    }

    printf("Первый элемент массива: %d\n", numbers[0]);
    printf("Последний элемент массива: %d\n", numbers[ELEMENT_COUNT - 1]);

    /* Безопасная практика: освобождаем память после завершения работы с ней. */
    free(numbers);
    numbers = NULL;

    printf("Память успешно освобождена с помощью free().\n");

    return EXIT_SUCCESS;
}

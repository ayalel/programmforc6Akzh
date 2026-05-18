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

    printf("Пример программы с утечкой памяти\n");
    printf("Выделено памяти: %zu байт\n", bytes);
    printf("Адрес выделенной памяти: %p\n", (void *)numbers);

    for (size_t i = 0; i < ELEMENT_COUNT; ++i) {
        numbers[i] = (int)(i + 1) * 10;
    }

    printf("Первый элемент массива: %d\n", numbers[0]);
    printf("Последний элемент массива: %d\n", numbers[ELEMENT_COUNT - 1]);

    /*
     * Уязвимость сделана специально:
     * память была выделена через malloc(), но free() не вызывается.
     */
    printf("Программа завершается без free(). Это намеренная утечка памяти.\n");

    return EXIT_SUCCESS;
}

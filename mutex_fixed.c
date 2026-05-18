#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define THREAD_COUNT 2
#define ITERATIONS 1000000L

static long long shared_counter = 0;
static pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;
static char thread_error_marker;

static int print_pthread_error(int error_code, const char *message) {
    if (error_code != 0) {
        fprintf(stderr, "%s: %s\n", message, strerror(error_code));
        return 1;
    }

    return 0;
}

static void *increase_counter(void *arg) {
    long thread_number = *(long *)arg;

    printf("Поток %ld запущен. pthread ID: %lu\n",
           thread_number,
           (unsigned long)pthread_self());

    for (long i = 0; i < ITERATIONS; ++i) {
        int error_code = pthread_mutex_lock(&counter_mutex);
        if (error_code != 0) {
            fprintf(stderr, "Ошибка pthread_mutex_lock: %s\n", strerror(error_code));
            return &thread_error_marker;
        }

        shared_counter++;

        error_code = pthread_mutex_unlock(&counter_mutex);
        if (error_code != 0) {
            fprintf(stderr, "Ошибка pthread_mutex_unlock: %s\n", strerror(error_code));
            return &thread_error_marker;
        }
    }

    printf("Поток %ld завершил работу.\n", thread_number);
    return NULL;
}

int main(void) {
    pthread_t threads[THREAD_COUNT];
    long thread_numbers[THREAD_COUNT];
    int created_threads = 0;
    int result = EXIT_SUCCESS;

    printf("Исправленная программа с pthread_mutex_t\n");
    printf("Ожидаемое значение счетчика: %ld\n", THREAD_COUNT * ITERATIONS);

    for (long i = 0; i < THREAD_COUNT; ++i) {
        thread_numbers[i] = i + 1;

        int error_code = pthread_create(&threads[i], NULL, increase_counter, &thread_numbers[i]);
        if (print_pthread_error(error_code, "Ошибка pthread_create")) {
            result = EXIT_FAILURE;
            break;
        }

        created_threads++;
    }

    for (int i = 0; i < created_threads; ++i) {
        void *thread_result = NULL;
        int error_code = pthread_join(threads[i], &thread_result);

        if (print_pthread_error(error_code, "Ошибка pthread_join")) {
            result = EXIT_FAILURE;
        }

        if (thread_result != NULL) {
            result = EXIT_FAILURE;
        }
    }

    int error_code = pthread_mutex_destroy(&counter_mutex);
    if (print_pthread_error(error_code, "Ошибка pthread_mutex_destroy")) {
        result = EXIT_FAILURE;
    }

    printf("Фактическое значение счетчика: %lld\n", shared_counter);

    if (shared_counter == THREAD_COUNT * ITERATIONS) {
        printf("Результат корректный: mutex защитил общий счетчик.\n");
    } else {
        printf("Результат неверный: требуется проверить синхронизацию.\n");
        result = EXIT_FAILURE;
    }

    return result;
}

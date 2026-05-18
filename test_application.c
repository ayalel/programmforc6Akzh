#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ptrace.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

static void try_read_file(const char *path) {
    char buffer[64];
    int fd = open(path, O_RDONLY);

    if (fd == -1) {
        printf("Чтение файла %s запрещено или недоступно: %s\n", path, strerror(errno));
        return;
    }

    ssize_t bytes_read = read(fd, buffer, sizeof(buffer));
    if (bytes_read == -1) {
        printf("Ошибка чтения файла %s: %s\n", path, strerror(errno));
    } else {
        printf("Чтение файла %s разрешено, прочитано байт: %zd\n", path, bytes_read);
    }

    if (close(fd) == -1) {
        printf("Ошибка close для %s: %s\n", path, strerror(errno));
    }
}

static void try_write_tmp_file(void) {
    const char *path = "/tmp/security_project_test.txt";
    const char *message = "Тестовая запись из test_application\n";
    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0600);

    if (fd == -1) {
        printf("Запись во временный файл запрещена или недоступна: %s\n", strerror(errno));
        return;
    }

    ssize_t bytes_written = write(fd, message, strlen(message));
    if (bytes_written == -1) {
        printf("Ошибка записи во временный файл: %s\n", strerror(errno));
    } else {
        printf("Запись во временный файл разрешена, записано байт: %zd\n", bytes_written);
    }

    if (close(fd) == -1) {
        printf("Ошибка close для временного файла: %s\n", strerror(errno));
    }
}

static void try_network_access(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Создание сетевого сокета запрещено или завершилось ошибкой: %s\n", strerror(errno));
        return;
    }

    printf("Сетевой сокет создан. Если профиль активен, это действие должно быть запрещено.\n");

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(80);

    if (inet_pton(AF_INET, "127.0.0.1", &address.sin_addr) != 1) {
        printf("Ошибка преобразования IP-адреса.\n");
        close(sock);
        return;
    }

    if (connect(sock, (struct sockaddr *)&address, sizeof(address)) == -1) {
        printf("Подключение к 127.0.0.1:80 не выполнено: %s\n", strerror(errno));
    } else {
        printf("Подключение к 127.0.0.1:80 выполнено.\n");
    }

    if (close(sock) == -1) {
        printf("Ошибка close для сокета: %s\n", strerror(errno));
    }
}

static void try_ptrace_syscall(void) {
    errno = 0;

    if (ptrace(PTRACE_TRACEME, 0, NULL, NULL) == -1) {
        printf("Системный вызов ptrace запрещен или завершился ошибкой: %s\n", strerror(errno));
        return;
    }

    printf("Системный вызов ptrace разрешен. Если профиль активен, он должен быть запрещен.\n");
}

int main(void) {
    char home_file[1024];
    const char *home = getenv("HOME");

    printf("Тестовое приложение для проверки профиля безопасности\n");
    printf("PID процесса: %d\n", getpid());

    try_write_tmp_file();
    try_read_file("/etc/passwd");

    if (home != NULL && strncmp(home, "/home/", 6) == 0) {
        snprintf(home_file, sizeof(home_file), "%s/security_project_secret.txt", home);
        try_read_file(home_file);
    } else {
        try_read_file("/home/security_project_secret.txt");
    }

    try_network_access();
    try_ptrace_syscall();

    printf("Проверка ограничений завершена.\n");
    return EXIT_SUCCESS;
}

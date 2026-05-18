# Практическая работа: безопасность системного программирования

Проект демонстрирует три темы: утечки памяти, гонки данных в потоках и ограничение приложения через профиль безопасности Linux.

## Структура

```text
security_project/
├── memory/
│   ├── leak_example.c
│   └── fixed_memory.c
├── threads/
│   ├── race_condition.c
│   └── mutex_fixed.c
├── security/
│   ├── test_application.c
│   ├── apparmor_profile.txt
│   └── selinux_policy.te
├── Makefile
└── README.md
```

## Сборка

Сборку нужно выполнять в Linux или WSL:

```bash
cd security_project
make
```

После сборки исполняемые файлы появятся в каталоге `build/`.

Полезные цели Makefile:

```bash
make memory
make threads
make security
make asan
make clean
```

## Часть 1. Утечки памяти

Запуск программы с намеренной утечкой:

```bash
./build/leak_example
```

Запуск исправленной версии:

```bash
./build/fixed_memory
```

Проверка через Valgrind:

```bash
sudo apt install valgrind
valgrind --leak-check=full --show-leak-kinds=all ./build/leak_example
```

Ожидаемый фрагмент результата для `leak_example`:

```text
LEAK SUMMARY:
   definitely lost: 40 bytes in 1 blocks
```

Проверка исправленной версии:

```bash
valgrind --leak-check=full --show-leak-kinds=all ./build/fixed_memory
```

Ожидаемый фрагмент результата для `fixed_memory`:

```text
All heap blocks were freed -- no leaks are possible
```

Проверка через AddressSanitizer:

```bash
make asan
ASAN_OPTIONS=detect_leaks=1 ./build/leak_example_asan
ASAN_OPTIONS=detect_leaks=1 ./build/fixed_memory_asan
```

Для `leak_example_asan` ожидается сообщение LeakSanitizer об утечке памяти. Для `fixed_memory_asan` сообщение об утечке появляться не должно.

## Часть 2. Race condition и mutex

Запуск программы с гонкой данных:

```bash
./build/race_condition
```

Ожидаемое значение счетчика: `2000000`. Фактическое значение обычно меньше, потому что два потока одновременно изменяют общую переменную без синхронизации.

Запуск исправленной версии:

```bash
./build/mutex_fixed
```

В исправленной версии используется `pthread_mutex_lock()` и `pthread_mutex_unlock()`, поэтому итоговый счетчик должен быть равен `2000000`.

## Часть 3. AppArmor

Файл `security/apparmor_profile.txt` содержит учебный профиль AppArmor. Он ограничивает:

- чтение чувствительных файлов в `/etc`;
- доступ к `/home`;
- сетевые ресурсы;
- опасные действия вроде `ptrace`, `mount` и некоторых capabilities.

Подготовка тестового файла в домашнем каталоге:

```bash
echo "secret" > ~/security_project_secret.txt
```

Если `$HOME` не находится внутри `/home`, создайте отдельный файл для проверки ограничения `/home`:

```bash
sudo sh -c 'echo "secret" > /home/security_project_secret.txt'
```

Запуск без профиля:

```bash
./build/test_application
```

Установка профиля AppArmor:

```bash
sudo cp build/test_application /usr/local/bin/test_application
sudo cp security/apparmor_profile.txt /etc/apparmor.d/usr.local.bin.test_application
sudo apparmor_parser -r /etc/apparmor.d/usr.local.bin.test_application
sudo aa-enforce /etc/apparmor.d/usr.local.bin.test_application
```

Запуск с профилем:

```bash
/usr/local/bin/test_application
```

Ожидаемый результат после включения профиля:

```text
Запись во временный файл разрешена
Чтение файла /etc/passwd запрещено или недоступно
Чтение файла /home/.../security_project_secret.txt запрещено или недоступно
Создание сетевого сокета запрещено или завершилось ошибкой
Системный вызов ptrace запрещен или завершился ошибкой
```

Отключение профиля:

```bash
sudo aa-disable /etc/apparmor.d/usr.local.bin.test_application
```

Если система не поддерживает AppArmor, например некоторые конфигурации WSL, эту часть нужно выполнять в обычной Linux-системе или виртуальной машине с AppArmor.

## Альтернатива: SELinux

Файл `security/selinux_policy.te` содержит учебный пример SELinux policy module. В SELinux ограничения обычно задаются через отсутствие разрешений: если домену не выдан доступ к файлам, сети или capabilities, действие запрещается.

Пример сборки модуля на системе с SELinux development tools:

```bash
cd security
make -f /usr/share/selinux/devel/Makefile selinux_policy.pp
sudo semodule -i selinux_policy.pp
```

Основной рабочий вариант в этой практической работе — AppArmor, потому что профиль проще проверить вручную.

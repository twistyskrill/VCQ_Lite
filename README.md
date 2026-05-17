# VCS Lite

VCS Lite — легковесная CLI-утилита для локального версионирования файлов проекта.

Поддерживаемые команды:

- `init [path]` — инициализация репозитория (`.vcs-lite`).
- `commit -m "message"` — создание снимка текущего состояния файлов.
- `log` — просмотр истории коммитов.
- `checkout <commit-id>` — восстановление состояния проекта по коммиту.
- `status` — проверка изменений относительно текущего `HEAD`.

## Структура проекта

- `src/` — исходный код модулей.
- `include/` — публичные заголовочные файлы.
- `CMakeLists.txt` — конфигурация сборки CMake.

Основные классы (по UML):

- `CLI`
- `Repository`
- `Commit`
- `Snapshot`
- `StorageManager`
- `FileStatus`

## Сборка (out-of-source)

```bash
cmake -S . -B build
cmake --build build
```

## Запуск

Linux/macOS:

```bash
./build/target_exec init
./build/target_exec commit -m "initial"
./build/target_exec log
./build/target_exec checkout <commit-id>
./build/target_exec status
```

Windows (PowerShell):

```powershell
.\build\target_exec.exe init
.\build\target_exec.exe commit -m "initial"
.\build\target_exec.exe log
.\build\target_exec.exe checkout <commit-id>
.\build\target_exec.exe status
```

## Тестирование

В проект подключён Catch2. Unit-тесты и сценарные мини-программы собираются в отдельную директорию `build/tests`.

Сборка и запуск:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Основные артефакты:

- `build/tests/vcs_lite_tests` — unit-тесты для классов `CLI`, `Repository`, `Commit`, `Snapshot`, `StorageManager`, `FileStatus`.
- `build/tests/scenario_init_commit_log` — сценарий инициализации репозитория, нескольких коммитов и просмотра истории.
- `build/tests/scenario_status_workflow` — сценарий проверки статусов `modified`, `deleted`, `untracked`.
- `build/tests/scenario_checkout_restore` — сценарий восстановления файлов через `checkout`.

## Использованные сторонние библиотеки

Для тестирования используется Catch2.
Основная функциональность приложения по-прежнему использует только стандартные библиотеки C++17 (`<filesystem>`, `<chrono>`, `<fstream>`, и т.д.).

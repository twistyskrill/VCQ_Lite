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

## Использованные сторонние библиотеки

Сторонние библиотеки не используются.
Применяются только стандартные библиотеки C++17 (`<filesystem>`, `<chrono>`, `<fstream>`, и т.д.).

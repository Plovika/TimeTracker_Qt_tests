# Docker для Windows

Этот проект собирается и запускается через `Docker Desktop` на Windows, но сам контейнер остаётся **Linux-контейнером**, как требует задание.

## Что уже подготовлено

- `Dockerfile` с многостадийной сборкой.
- Автоматическая Linux-сборка Qt-проекта.
- Прогон всех unit-тестов внутри контейнера.
- Отдельный CLI-режим `TimeTrackerCli` для запуска без GUI.
- Команда `tests` для повтора тестов в уже собранном контейнере.

## 1. Сборка образа

Откройте `PowerShell` в корне проекта:

```powershell
docker build -t timetracker-qt .
```

Если сборка завершилась успешно, это значит, что:

- проект собрался в чистом Linux-окружении;
- все зависимости были установлены в Dockerfile;
- unit-тесты прошли внутри контейнера.

## 2. Повторный запуск тестов в контейнере

```powershell
docker run --rm timetracker-qt tests
```

## 3. Демонстрация работы контейнера

По умолчанию контейнер запускает CLI-демо:

```powershell
docker run --rm timetracker-qt
```

Это выполняет все 4 сценария:

- создание и завершение задачи;
- конфликт двух таймеров;
- статистика и дневной отчёт;
- сохранение и загрузка JSON.

## 4. Запуск отдельных сценариев

```powershell
docker run --rm timetracker-qt scenario create-and-complete
docker run --rm timetracker-qt scenario timer-conflict
docker run --rm timetracker-qt scenario statistics-and-report
docker run --rm timetracker-qt scenario save-and-load
```

## 5. Экспорт PDF из контейнера

Чтобы файл сохранился на Windows-хосте, примонтируйте папку:

```powershell
New-Item -ItemType Directory -Force out | Out-Null
docker run --rm -v "$(Get-Location)\\out:/workspace/out" timetracker-qt export-pdf day /workspace/out/day-report.pdf
```

Недельный отчёт:

```powershell
docker run --rm -v "$(Get-Location)\\out:/workspace/out" timetracker-qt export-pdf week /workspace/out/week-report.pdf
```

## 6. Работа с JSON-хранилищем через аргументы

Можно явно передать путь к файлу задач:

```powershell
docker run --rm -v "$(Get-Location)\\out:/workspace/out" timetracker-qt --storage /workspace/out/tasks.json scenario save-and-load
docker run --rm -v "$(Get-Location)\\out:/workspace/out" timetracker-qt --storage /workspace/out/tasks.json list
docker run --rm -v "$(Get-Location)\\out:/workspace/out" timetracker-qt --storage /workspace/out/tasks.json stats
docker run --rm -v "$(Get-Location)\\out:/workspace/out" timetracker-qt --storage /workspace/out/tasks.json report day
```

## 7. GUI-режим

Для задания достаточно CLI-режима, потому что проект на Qt уже запускается и выполняет свою основную функцию внутри контейнера.  
GUI-файл `TimeTrackerQt` тоже собирается в образе, но для реального показа окна из Linux-контейнера на Windows обычно нужен отдельно настроенный X-server.

Если захотите попробовать GUI, запуск будет таким:

```powershell
docker run --rm -e DISPLAY=host.docker.internal:0.0 -e QT_QPA_PLATFORM=xcb timetracker-qt gui
```

Этот режим зависит от вашей локальной графической настройки Windows и не обязателен для сдачи работы.

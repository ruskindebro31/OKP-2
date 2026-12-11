# ObjectTreeDemo — дерево объектов Qt и автоматическое удаление виджетов

Лабораторная работа №2 по дисциплине «Основы конструирования программ».
Тема: дерево объектов `QObject`, владение через родителя, автоматическое удаление дочерних виджетов и поведение `setParent()`.

## Что демонстрирует программа

Окно содержит более пяти виджетов и позволяет в интерактивном режиме проверить механизм владения:

| Кнопка | Что делает |
|---|---|
| «Добавить метку в панель» | создаёт `LogLabel` с родителем-панелью и добавляет его в layout панели |
| «Переместить виджет: панель <-> окно» | переносит кнопку между панелью и главным окном через `setParent()` с обновлением layout |
| «Удалить панель (deleteLater)» | удаляет панель; все её дети уничтожаются автоматически |
| «Демо setParent(nullptr)» | создаёт временного владельца с двумя метками, одну отвязывает и показывает разницу |
| «Демо: висячий указатель и QPointer» | удаляет родителя и показывает, что `QPointer` обнуляется, а обычный указатель становится висячим |
| «Показать дерево объектов» | рекурсивно печатает дерево `QObject` в консоль |
| «Восстановить панель» | создаёт панель заново после удаления |

Каждый класс виджетов (`LogLabel`, `LogButton`, `LogLineEdit`, `LogPanel`) печатает `[CREATE]` в конструкторе и `[DESTROY]` в деструкторе, поэтому в консоли видно, когда и в каком порядке Qt удаляет объекты.

## Структура проекта

```
object-tree-demo/
├── .gitignore
├── README.md
├── ObjectTreeDemo.pro
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
├── widgets.h
├── objecttree.h
├── objecttree.cpp
└── tests/
    ├── tests.pro
    └── tst_objecttree.cpp
```

- `widgets.h` — производные классы виджетов с отладочными деструкторами.
- `mainwindow.*` — главное окно и все демонстрации.
- `objecttree.*` — рекурсивный обход дерева `QObject`.
- `main.cpp` — запуск приложения, режимы `--auto-demo` и `--screenshot`.

## Сборка и запуск

Требуется Qt 6 (проверено на Qt 6.8.3, MSVC 2022) и компилятор C++17.

### Qt Creator

1. Открыть `ObjectTreeDemo.pro`.
2. Выбрать комплект Qt с компилятором.
3. Собрать и запустить.

### Командная строка (Windows, MSVC)

```bat
call "C:\Qt\6.8.3\msvc2022_64\bin\qtenv2.bat"
qmake ObjectTreeDemo.pro
nmake
release\ObjectTreeDemo.exe
```

### Командная строка (MinGW)

```bash
qmake ObjectTreeDemo.pro
mingw32-make
release/ObjectTreeDemo
```

Для вывода `qDebug()` в отдельную консоль в `.pro` включён `CONFIG += console`.

## Режимы командной строки

- `--auto-demo` — автоматически выполняет все демонстрации и завершает работу (удобно для записи консольной сессии).
- `--screenshot <файл> [--state initial|moved|deleted]` — сохраняет снимок окна в PNG.

Примеры:

```bat
release\ObjectTreeDemo.exe --auto-demo > demo.log 2>&1
release\ObjectTreeDemo.exe --screenshot shot_initial.png
release\ObjectTreeDemo.exe --screenshot shot_moved.png --state moved
release\ObjectTreeDemo.exe --screenshot shot_deleted.png --state deleted
```

## Тесты

```bash
cd tests
qmake tests.pro
nmake
release\tst_objecttree.exe
```

Тесты проверяют, что в окне не меньше пяти виджетов, панель является ребёнком окна, `setParent()` меняет владельца, удаление панели уничтожает детей, а `QPointer` обнуляется после удаления родителя.

## Отчёт

- `Отчет_ЛР2_ОКП.docx` — отчёт по лабораторной работе в формате Word;
- `docs/Отчет_ЛР2_ОКП.pdf` — PDF-версия отчёта;
- `docs/initial.png`, `docs/moved.png`, `docs/deleted.png` — скриншоты окна;
- `docs/demo_session.log` — консольная сессия автоматической демонстрации.

## Ссылка на репозиторий

<https://github.com/ruskindebro31/OKP-2>

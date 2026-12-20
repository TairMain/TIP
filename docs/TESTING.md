# Протокол проверки sqlcsv 1.1.0

Среда — Debian 13 x86_64, GCC 14.2.0, CMake 4.5.1, Python 3.12.16. Проверялся модульный проект из tip-main.zip после изменений. Идентификаторы сценариев приведены в [реестре](ACCEPTANCE.md).

| Уровень | Что проверено | Результат |
|---|---|---|
| C++ · sqlcsv_tests | CSV 7, парсер 13, движок 14 проверок CHECK | 34 из 34 в Release и Debug |
| Консоль · acceptance | 26 успешных и 23 отрицательных сценария | 49 из 49 в каждой сборке |
| Дистрибутив · package.py | 4 запроса после распаковки Linux ZIP | 4 из 4 в Release |
| Установка | cmake --install и запуск из dist | [Вывод четырёх примеров](DEMO.txt) |

CTest регистрирует две группы. Число сравнений CHECK внутри C++ и число самостоятельных процессов в Python считаются отдельно. В Release проверки сохраняются благодаря tests/check.hpp. Нечётные сценарии T используют stdin, чётные передают текст одним аргументом. Каждый процесс работает во временном каталоге с лимитом 5 секунд. Сравниваются заголовки, значения, порядок, ширина строк, итоговый счётчик, неизменность grades.csv, код завершения и сообщения об ошибках.

[Журнал Release](release.log.txt) · [Журнал Debug](debug.log.txt) · [Журнал распаковки](package.log.txt)

## Повторение

Для Release используйте [команды README](../README.md) и [проверку ZIP](DEPLOYMENT.md). Для дополнительного прогона на Linux с GCC выполните

```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_FLAGS="-fsanitize=undefined -fno-sanitize-recover=all -D_GLIBCXX_ASSERTIONS"
cmake --build build-debug --parallel
ctest --test-dir build-debug -V
```

## Границы проверки

На Linux прошли AC-01…AC-08. Windows x64 собран кросс-компилятором Zig 0.13.0 для x86_64-windows-gnu. Проверен формат PE32+, запуск Windows, MSVC и удалённые GitHub Actions не проверялись. Для приёмки на Windows требуется успешный прогон на этой ОС. Нагрузочные испытания не проводились.

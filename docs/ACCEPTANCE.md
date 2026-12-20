# Критерии приёмки и тестовые случаи

В таблице ниже AC-01…05 и AC-07 используют тестовую выборку tests/data/grades.csv или временные файлы из tests/run.py. В поставке используется examples/students.csv.

## AC-01 · Выбрать поля отчёта

Запрос grade, name сохраняет этот порядок. SELECT * возвращает все поля. Для пути с пробелами допустимы кавычки.

Компоненты — query, printer. Проверки — T01–04.

## AC-02 · Отобрать записи

Для grade >= 4 остаются 4 из 6 записей. Все шесть сравнений дают заданные количества. При grade > 5 видны заголовки и 0 строк.

Компоненты — engine. Проверки — T05–12.

## AC-03 · Рассчитать показатели

Средние Anna, Nikita и Oleg равны 3, 4,5 и 4. Для всей выборки COUNT = 6, SUM = 23, MIN = 2, MAX = 5.

Компоненты — aggregate, engine. Проверки — T13–17.

## AC-04 · Упорядочить отчёт

При сортировке чисел 2 идёт перед 10. Из двух пятёрок первой идёт Nikita при втором ключе name ASC. LIMIT 0 и OFFSET 6 дают 0 строк.

Компоненты — engine. Проверки — T18–22.

## AC-05 · Прочитать CSV

Вложенная запятая не делит имя. Удвоенные кавычки дают один символ. Заголовок с BOM читается. Короткая строка дополнена, лишнее поле отброшено.

Компоненты — csv, utils, printer. Проверки — T23–26.

## AC-06 · Распознать ошибку файла

Отсутствующий файл, пустой файл, пустое или повторное имя и незакрытые кавычки дают код 1 с причиной в stderr. Итоговая таблица не выводится.

Компоненты — csv, main. Проверки — T27–31.

## AC-07 · Исправить запрос

При неизвестном поле, функции, неверной группе или LIMIT -1 программа возвращает 1. Сообщение указывает на причину, включая случай без данных.

Компоненты — query, engine, aggregate. Проверки — T32–49.

## AC-08 · Запустить дистрибутив

В распакованном ZIP есть START.txt, программа и примеры. Все четыре запроса дают ожидаемые строки с кодом 0 и пустым stderr.

Компоненты — CPack, package.py. Проверки — P01–04.

## Реестр консольных проверок

Успех — код 0 и точное совпадение заголовка и строк. Ошибка — код 1 и указанный фрагмент stderr. Вложенный список обозначает отдельные поля строки.

| ID | AC | Вход | Ожидаемый результат |
|---|---|---|---|
| T01 | AC-01 | `SELECT * FROM grades.csv LIMIT 1` | name subject grade / Nikita Math 5 |
| T02 | AC-01 | `select GRADE, NAME from grades.csv limit 2;` | grade name / 5 Nikita / 4 Anna |
| T03 | AC-01 | `SELECT name FROM "my file.csv" LIMIT 1` | name / Nikita |
| T04 | AC-01 | `SELECT name FROM grades.csv` | name / Nikita / Anna / Nikita / Anna / Oleg / Oleg |
| T05 | AC-02 | `SELECT count(*) FROM grades.csv WHERE grade = 4` | count(*) / 2 |
| T06 | AC-02 | `SELECT count(*) FROM grades.csv WHERE grade != 4` | count(*) / 4 |
| T07 | AC-02 | `SELECT count(*) FROM grades.csv WHERE grade > 4` | count(*) / 2 |
| T08 | AC-02 | `SELECT count(*) FROM grades.csv WHERE grade < 4` | count(*) / 2 |
| T09 | AC-02 | `SELECT count(*) FROM grades.csv WHERE grade >= 4` | count(*) / 4 |
| T10 | AC-02 | `SELECT count(*) FROM grades.csv WHERE grade <= 4` | count(*) / 4 |
| T11 | AC-02 | `SELECT grade FROM grades.csv WHERE name = 'Anna'` | grade / 4 / 2 |
| T12 | AC-02 | `SELECT * FROM grades.csv WHERE grade>5` | name subject grade |
| T13 | AC-03 | `SELECT name, avg(grade) FROM grades.csv GROUP BY name` | name avg(grade) / Anna 3.000000 / Nikita 4.500000 / Oleg 4.000000 |
| T14 | AC-03 | `SELECT count(*),sum(grade),avg(grade),min(grade),max(grade) FROM grades.csv` | count(*) sum(grade) avg(grade) min(grade) max(grade) / 6 23.000000 3.833333 2 5 |
| T15 | AC-03 | `SELECT subject,count(*) FROM grades.csv GROUP BY subject` | subject count(*) / Math 3 / SQL 3 |
| T16 | AC-03 | `SELECT count(*) FROM headers.csv` | count(*) / 0 |
| T17 | AC-03 | `SELECT count(x),sum(x),avg(x) FROM numbers.csv` | count(x) sum(x) avg(x) / 2 12.000000 6.000000 |
| T18 | AC-04 | `SELECT x FROM numbers.csv WHERE x>0 ORDER BY x ASC` | x / 2 / 10 |
| T19 | AC-04 | `SELECT grade,name FROM grades.csv ORDER BY grade DESC,name ASC LIMIT 2` | grade name / 5 Nikita / 5 Oleg |
| T20 | AC-04 | `SELECT name,avg(grade) FROM grades.csv WHERE grade>=3 GROUP BY name ORDER BY avg(grade) DESC,name LIMIT 1 OFFSET 1` | name avg(grade) / Anna 4.000000 |
| T21 | AC-04 | `SELECT name FROM grades.csv LIMIT 0` | name |
| T22 | AC-04 | `SELECT name FROM grades.csv OFFSET 6` | name |
| T23 | AC-05 | `SELECT * FROM quote.csv LIMIT 1` | name grade / ['Иван, "И."', '5'] |
| T24 | AC-05 | `SELECT grade FROM quote.csv WHERE name='ORDER BY'` | grade / 4 |
| T25 | AC-05 | `SELECT * FROM headers.csv` | name |
| T26 | AC-05 | `SELECT * FROM short.csv` | name grade / ['Anna', ''] / Ivan 5 |
| T27 | AC-06 | `SELECT * FROM missing.csv` | Ошибка · Не удалось открыть |
| T28 | AC-06 | `SELECT * FROM bad.csv` | Ошибка · Повторяется |
| T29 | AC-06 | `SELECT * FROM empty.csv` | Ошибка · нет заголовков |
| T30 | AC-06 | `SELECT * FROM broken.csv` | Ошибка · кавычки |
| T31 | AC-06 | `SELECT * FROM blank.csv` | Ошибка · Пустое имя |
| T32 | AC-07 | `(пустая строка)` | Ошибка · Ожидается |
| T33 | AC-07 | `SELECT name` | Ошибка · FROM |
| T34 | AC-07 | `SELECT FROM grades.csv` | Ошибка · столбец |
| T35 | AC-07 | `SELECT * FROM` | Ошибка · имя CSV |
| T36 | AC-07 | `SELECT x FROM headers.csv` | Ошибка · Колонка |
| T37 | AC-07 | `SELECT * FROM headers.csv WHERE x=2` | Ошибка · Колонка |
| T38 | AC-07 | `SELECT * FROM grades.csv WHERE grade=` | Ошибка · условие |
| T39 | AC-07 | `SELECT * FROM grades.csv WHERE grade==2` | Ошибка · одно условие |
| T40 | AC-07 | `SELECT * FROM grades.csv WHERE name="Anna` | Ошибка · кавычки |
| T41 | AC-07 | `SELECT * FROM grades.csv LIMIT -1` | Ошибка · целого числа |
| T42 | AC-07 | `SELECT * FROM grades.csv LIMIT 1a` | Ошибка · целого числа |
| T43 | AC-07 | `SELECT * FROM grades.csv OFFSET 99999999999` | Ошибка · целого числа |
| T44 | AC-07 | `SELECT * FROM grades.csv LIMIT` | Ошибка · секцию |
| T45 | AC-07 | `SELECT * FROM grades.csv ORDER BY x` | Ошибка · ORDER BY |
| T46 | AC-07 | `SELECT name,count(*) FROM grades.csv` | Ошибка · GROUP BY |
| T47 | AC-07 | `SELECT sum(*) FROM grades.csv` | Ошибка · аргумент |
| T48 | AC-07 | `SELECT foo(grade) FROM grades.csv` | Ошибка · функция |
| T49 | AC-07 | `SELECT count(*) FROM grades.csv GROUP BY x` | Ошибка · GROUP BY |

## Проверки готового пакета

- P01 · `SELECT name, avg(grade) FROM examples/students.csv GROUP BY name;` → Alice 4, Bob 4,5 и Dream 2
- P02 · `SELECT * FROM examples/students.csv WHERE grade >= 4 ORDER BY grade DESC;` → Alice 5, Bob 5 и Bob 4
- P03 · `SELECT count(*) FROM examples/students.csv;` → 5 записей
- P04 · `SELECT name FROM examples/students.csv ORDER BY name ASC LIMIT 2 OFFSET 1;` → Alice и Bob

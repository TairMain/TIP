"""Каждый сценарий запускает настоящий исполняемый файл в отдельной папке."""
from pathlib import Path
import tempfile, subprocess, sys, shutil

# ID критерия, запрос, ожидаемые заголовки и строки либо фрагмент ошибки
cases = []
def add(ac, query, expected):
    cases.append((ac, query, expected))

add(1, 'SELECT * FROM grades.csv LIMIT 1', ['name subject grade','Nikita Math 5'])
add(1, 'select GRADE, NAME from grades.csv limit 2;', ['grade name','5 Nikita','4 Anna'])
add(1, 'SELECT name FROM "my file.csv" LIMIT 1', ['name','Nikita'])
add(1, 'SELECT name FROM grades.csv', ['name','Nikita','Anna','Nikita','Anna','Oleg','Oleg'])
for op, n in [('=',2),('!=',4),('>',2),('<',2),('>=',4),('<=',4)]:
    add(2, 'SELECT count(*) FROM grades.csv WHERE grade '+op+' 4', ['count(*)',str(n)])
add(2, "SELECT grade FROM grades.csv WHERE name = 'Anna'", ['grade','4','2'])
add(2, 'SELECT * FROM grades.csv WHERE grade>5', ['name subject grade'])
add(3, 'SELECT name, avg(grade) FROM grades.csv GROUP BY name', ['name avg(grade)','Anna 3.000000','Nikita 4.500000','Oleg 4.000000'])
add(3, 'SELECT count(*),sum(grade),avg(grade),min(grade),max(grade) FROM grades.csv', ['count(*) sum(grade) avg(grade) min(grade) max(grade)','6 23.000000 3.833333 2 5'])
add(3, 'SELECT subject,count(*) FROM grades.csv GROUP BY subject', ['subject count(*)','Math 3','SQL 3'])
add(3, 'SELECT count(*) FROM headers.csv', ['count(*)','0'])
add(3, 'SELECT count(x),sum(x),avg(x) FROM numbers.csv', ['count(x) sum(x) avg(x)','2 12.000000 6.000000'])
add(4, 'SELECT x FROM numbers.csv WHERE x>0 ORDER BY x ASC', ['x','2','10'])
add(4, 'SELECT grade,name FROM grades.csv ORDER BY grade DESC,name ASC LIMIT 2', ['grade name','5 Nikita','5 Oleg'])
add(4, 'SELECT name,avg(grade) FROM grades.csv WHERE grade>=3 GROUP BY name ORDER BY avg(grade) DESC,name LIMIT 1 OFFSET 1', ['name avg(grade)','Anna 4.000000'])
add(4, 'SELECT name FROM grades.csv LIMIT 0', ['name'])
add(4, 'SELECT name FROM grades.csv OFFSET 6', ['name'])
add(5, 'SELECT * FROM quote.csv LIMIT 1', ['name grade',['Иван, "И."','5']])
add(5, "SELECT grade FROM quote.csv WHERE name='ORDER BY'", ['grade','4'])
add(5, 'SELECT * FROM headers.csv', ['name'])
add(5, 'SELECT * FROM short.csv', ['name grade',['Anna',''], 'Ivan 5'])
for file,err in [('missing','Не удалось открыть'),('bad','Повторяется'),('empty','нет заголовков'),('broken','кавычки'),('blank','Пустое имя')]:
    add(6,'SELECT * FROM '+file+'.csv',err)
for sql,err in [
    ('','Ожидается'),('SELECT name','FROM'),('SELECT FROM grades.csv','столбец'),
    ('SELECT * FROM','имя CSV'),('SELECT x FROM headers.csv','Колонка'),
    ('SELECT * FROM headers.csv WHERE x=2','Колонка'),
    ('SELECT * FROM grades.csv WHERE grade=','условие'),
    ('SELECT * FROM grades.csv WHERE grade==2','одно условие'),
    ('SELECT * FROM grades.csv WHERE name="Anna','кавычки'),
    ('SELECT * FROM grades.csv LIMIT -1','целого числа'),
    ('SELECT * FROM grades.csv LIMIT 1a','целого числа'),
    ('SELECT * FROM grades.csv OFFSET 99999999999','целого числа'),
    ('SELECT * FROM grades.csv LIMIT','секцию'),
    ('SELECT * FROM grades.csv ORDER BY x','ORDER BY'),
    ('SELECT name,count(*) FROM grades.csv','GROUP BY'),
    ('SELECT sum(*) FROM grades.csv','аргумент'),
    ('SELECT foo(grade) FROM grades.csv','функция'),
    ('SELECT count(*) FROM grades.csv GROUP BY x','GROUP BY')]:
    add(7,sql,err)

def check(condition, info):
    if not condition:
        raise AssertionError(info)

def run(exe, query, expected, interactive):
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        sample = Path(__file__).resolve().parent / 'data' / 'grades.csv'
        for name in ['grades.csv','my file.csv']:
            shutil.copyfile(sample,folder/name)
        for name,data in {'headers':'name\n','bad':'x,X\n','empty':'','broken':'name\n"abc',
            'blank':'a,,b','short':'name,grade\nAnna\nIvan,5,extra',
            'numbers':'id,x\n1,10\n2,\n3,2','quote':'\ufeffname,grade\n"Иван, ""И.""",5\nORDER BY,4'}.items():
            (folder/(name+'.csv')).write_text(data,encoding='utf-8')
        p = subprocess.run([exe] if interactive else [exe,query], cwd=tmp,
            input=query+'\n' if interactive else '',capture_output=True,encoding='utf-8',timeout=5)
        check((folder/'grades.csv').read_bytes()==sample.read_bytes(),'CSV изменился')
        if isinstance(expected,str):
            check(p.returncode==1 and p.stderr.startswith('Ошибка: ') and expected in p.stderr and 'Получено строк' not in p.stdout,p)
            return
        check(p.returncode==0 and not p.stderr,p)
        rows=[[v.strip() for v in line[1:-1].split('|')] for line in p.stdout.splitlines() if line.startswith('|')]
        check(rows==[r.split() if isinstance(r,str) else r for r in expected],p)
        check(p.stdout.strip().endswith('Получено строк: '+str(len(expected)-1)),p)
        check(('Нет данных по запросу' in p.stdout)==(len(expected)==1),p)
        borders=[line for line in p.stdout.splitlines() if line.startswith(('+','|'))]
        check(borders[0].startswith('+') and len(set(map(len,borders)))==1,p)

if __name__=='__main__':
    failed=0
    for i,(ac,sql,expect) in enumerate(cases,1):
        try:
            run(str(Path(sys.argv[1]).resolve()),sql,expect,i%2==1)
            print(f'T{i:02} AC-{ac:02} PASS')
        except Exception as exc:
            failed+=1
            print(f'T{i:02} AC-{ac:02} FAIL {sql!a} {exc!a}')
    print(f'{len(cases)-failed}/{len(cases)} PASS')
    sys.exit(int(failed>0))

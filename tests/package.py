"""Проверка локального дистрибутива после распаковки без дерева исходников."""
import sys, tempfile, subprocess, zipfile, os
from pathlib import Path

with tempfile.TemporaryDirectory() as tmp:
    with zipfile.ZipFile(sys.argv[1]) as archive:
        archive.extractall(tmp)
    exe, = Path(tmp).rglob('sqlcsv.exe' if os.name=='nt' else 'sqlcsv')
    exe.chmod(0o755)
    root = exe.parent
    if not (root/'START.txt').is_file():
        raise RuntimeError('Missing START.txt')
    queries=(root/'examples/queries.txt').read_text(encoding='utf-8').splitlines()
    expected=[['Alice 4.000000','Bob 4.500000','Dream 2.000000'],
              ['Alice 5','Bob 5','Bob 4'],['5'],['Alice','Bob']]
    if len(queries)!=len(expected):
        raise RuntimeError('Unexpected number of queries')
    for i,(query,rows) in enumerate(zip(queries,expected),1):
        p=subprocess.run([exe],cwd=root,input=query+'\n',encoding='utf-8',
                         capture_output=True,timeout=10)
        values=[' '.join(x.strip() for x in line[1:-1].split('|'))
                for line in p.stdout.splitlines() if line.startswith('|')][1:]
        if p.returncode or p.stderr or rows!=values:
            raise RuntimeError(ascii(p))
        print(f'P{i:02} AC-08 PASS')

# s-bash — Simple Bash Utils

Собственная реализация утилит `cat` и `grep` на C (учебный проект, стандарт C11).

## Структура
- `src/cat/` — `s21_cat` (флаги `-b -e -E -n -s -t -T -v`, `--number-nonblank`, `--number`, `--squeeze-blank`)
- `src/grep/` — `s21_grep` (флаги `-e -i -v -c -l -n -h -s -f -o`)

## Сборка и тесты
```bash
cd src/cat && make        # собрать s21_cat
make test                 # сравнение с системным cat
cd ../grep && make && make test
```

Полное задание — в [README_RUS.md](README_RUS.md).

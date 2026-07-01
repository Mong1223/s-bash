FLAGS = -Wall -Werror -Wextra -std=c11 -pedantic

all: s21_grep

s21_grep: grep.c
	gcc $(FLAGS) grep.c grep.h -o s21_grep

test: s21_grep grep_test.c
	gcc grep_test.c -o s21_grep_test

check:
	clang-format -style=Google -i *.c
	clang-format -style=Google -n *.c
	clang-format -style=Google -i *.h
	clang-format -style=Google -n *.h

rebuild:
	make clean
	make all

clean:
	rm -f s21_grep*

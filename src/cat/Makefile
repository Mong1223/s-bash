FLAGS = -Wall -Werror -Wextra -std=c11 -pedantic

all: s21_cat

s21_cat: cat.c
	gcc $(FLAGS) cat.c cat.h -o s21_cat

test: s21_cat cat_test.c
	gcc cat_test.c -o s21_cat_test

check:

	clang-format -style=Google -i *.c
	clang-format -style=Google -n *.c
	clang-format -style=Google -i *.h
	clang-format -style=Google -n *.h

rebuild:
	make clean
	make all

clean:
	rm -f s21_*
FLAGS=-Wall -Werror -Wextra -std=c11

all: s21_grep

s21_grep: grep.c
	gcc $(FLAGS) grep.c -o s21_grep

clean:
	rm -rf s21_grep

test:
	./grep_test.sh

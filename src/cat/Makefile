FLAGS=-Wall -Werror -Wextra -std=c11

all: s21_cat

s21_cat: cat.c
	gcc $(FLAGS) cat.c -o s21_cat

clean:
	rm -rf s21_cat

test:
	./test_cat.sh

CC = gcc -Wall -Werror -Wextra -std=c11
OBJ = ./s21_cat

all: s21_cat

s21_cat: ./s21_cat.c
	$(CC) ./s21_cat.c -o $(OBJ)

clean:
	rm -rf $(OBJ)

test_mac:
	sh ./test_for_cat.sh

test_linux:
	chmod 777 ./test_for_cat.sh
	./test_for_cat.sh

style:
	clang-format -n -style=Google *.c *.h
	clang-format -i -style=Google *.c *.h 

rebuild: clean all
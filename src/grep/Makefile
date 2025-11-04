CC = gcc -Wall -Werror -Wextra
FLAGS = -Wall -Werror -Wextra
OBJ = ./s21_grep

all: s21_grep

s21_grep: ./s21_grep.c
	$(CC) ./s21_grep.c -o $(OBJ)

clean:
	rm -rf $(CC)

test_mac:
	sh ./test_for_grep.sh

test_linux:
	chmod 777 ./test_for_grep.sh
	./test_for_grep.sh

style:
	clang-format -n -style=Google *.c *.h
	clang-format -i -style=Google *.c *.h 

rebuild: clean all
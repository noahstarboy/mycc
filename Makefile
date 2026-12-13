CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c99 -pedantic -g

SRC := main.c

mycc: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o mycc
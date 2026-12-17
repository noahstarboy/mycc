CC := cc
CFLAGS := -Wall -Wextra -Werror -std=c11 -pedantic -g
LIBS :=
BIN := mycc

SRC := main.c lexer.c parser.c
OBJ := ${SRC:.c=.o}

all: ${OBJ}
	${CC} ${LIBS} ${OBJ} -o ${BIN}

%.o: %.c
	${CC} ${CFLAGS} -c $< -o $@
.PHONY: clean
clean:
	rm -f ${OBJ} ${BIN}																					
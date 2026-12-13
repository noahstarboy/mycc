#include <stdio.h>
#include "lexer.h"

static const char *SOURCE = "1 + 2";

int main(void)
{
    token_t *list = lexer_parse(SOURCE);

    while (list != NULL) {
        if (list->lexeme != NULL)
            printf("token: %s\n", list->lexeme);
        list = list->next;
    }
    return 0;
}
#include "lexer.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

token_t *list;
token_t *head;

void lexer_push(token_type_t ty, char *lexeme)
{
    list->next = (token_t *) calloc(1, sizeof(token_t));
    list->next->ty = ty;
    list->next->lexeme = lexeme;

    list = list->next;
}

token_t *lexer_parse(const char *source)
{
    list = (token_t *) calloc(1, sizeof(token_t));
    head = list;

    for (size_t i = 0; i < strlen(source); i++) {
        char current = source[i];

        switch (current) {
            case '+':
                lexer_push(PLUS, "+");
                break;
            case '-':
                lexer_push(MINUS, "-");
                break;
            case '*':
                lexer_push(STAR, "*");
                break;
            case '/':
                lexer_push(SLASH, "/");
                break;
            case '(':
                lexer_push(LPAREN, "(");
                break;
            case ')':
                lexer_push(RPAREN, ")");
                break;
        }

        if (isdigit(current)) {
            const char *ptr = &source[i];
            size_t len = i;
            i++;
            current = source[i];

            while (isdigit(current)) {
                i++;
                current = source[i];
            }

            len = i - len;
            char *lexeme = malloc(len + 1);
            strncpy(lexeme, ptr, len);
            lexeme[len] = '\0';
            lexer_push(NUMBER, lexeme);
            i--;
        }
    }

    return head;
}
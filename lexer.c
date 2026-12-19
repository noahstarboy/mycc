#include "lexer.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>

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
                if (source[i + 1] == '/') {          // comment: skip the line
                    while (source[i + 1] && source[i + 1] != '\n') i++;
                } else {
                    lexer_push(SLASH, "/");
                }
                break;
            case '(':
                lexer_push(LPAREN, "(");
                break;
            case ')':
                lexer_push(RPAREN, ")");
                break;
            case ';':
                lexer_push(SEMICOLON, ";");
                break;
            case '=':
                if (source[i + 1] == '=') { lexer_push(EQUAL, "=="); i++; }
                else lexer_push(ASSIGN, "=");
                break;
            case '>':
                if (source[i + 1] == '=') { lexer_push(GREATER_EQ, ">="); i++; }
                else lexer_push(GREATER, ">");
                break;
            case '<':
                if (source[i + 1] == '=') { lexer_push(LESS_EQ, "<="); i++; }
                else lexer_push(LESS, "<");
                break;
            case '!':
                if (source[i + 1] == '=') { lexer_push(NOT_EQ, "!="); i++; }
                else lexer_push(NOT, "!");
                break;
            case '{':
                lexer_push(LBRACE, "{");
                break;
            case '}':
                lexer_push(RBRACE, "}");
                break;
            case ',':
                lexer_push(COMMA, ",");
                break;
            case '#':                                /* skip lines like #include */
                while (source[i + 1] && source[i + 1] != '\n') i++;
                break;
            case '"': {                              /* string literal */
                char *text = malloc(strlen(&source[i]) + 1);
                size_t n = 0;
                i++;
                while (source[i] && source[i] != '"') {
                    if (source[i] == '\\') {
                        i++;
                        switch (source[i]) {
                            case 'n':  text[n++] = '\n'; break;
                            case 't':  text[n++] = '\t'; break;
                            case '\\': text[n++] = '\\'; break;
                            case '"':  text[n++] = '"';  break;
                            default:   text[n++] = source[i]; break;
                        }
                    } else {
                        text[n++] = source[i];
                    }
                    i++;
                }
                if (source[i] != '"') {
                    fprintf(stderr, "error: unterminated string\n");
                    exit(1);
                }
                text[n] = '\0';
                lexer_push(STRING, text);
                break;
            }
            case '&':
                if (source[i + 1] == '&') { lexer_push(LOG_AND, "&&"); i++; }
                else lexer_push(AND, "&");
                break;
            case '|':
                if (source[i + 1] == '|') { lexer_push(LOG_OR, "||"); i++; }
                else lexer_push(OR, "|");
                break;
            case '[':
                lexer_push(LBRACKET, "[");
                break;
            case ']':
                lexer_push(RBRACKET, "]");
                break;
        }

              if (isalpha(current) || current == '_') {
            size_t start = i;
            while (isalnum(source[i]) || source[i] == '_') i++;

            size_t len = i - start;
            char *word = malloc(len + 1);
            strncpy(word, &source[start], len);
            word[len] = '\0';

            if (strcmp(word, "return") == 0) {
                lexer_push(RETURN, word);
            } else if (strcmp(word, "int") == 0) {
                lexer_push(INT_KW, word);
            } else if (strcmp(word, "if") == 0) {
                lexer_push(IF, word);
            } else if (strcmp(word, "while") == 0) {
                lexer_push(WHILE, word);  
            } else if (strcmp(word, "else") == 0) {
                lexer_push(ELSE, word);
            } else if (strcmp(word, "for") == 0) {
                lexer_push(FOR, word);
            } else {
                lexer_push(IDENTIFIER, word);
            }
            i--;
            continue;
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
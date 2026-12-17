#include "parser.h"
#include <stdlib.h>
#include <stdio.h>

extern token_t *list;
extern token_t *head;

token_t *next(void)
{
    list = list->next;
    return list;
}

uint8_t check_consume(token_type_t ty)
{
    if (!(list->next)) return 0;
    if (list->next->ty == ty) {
        list = list->next;
        return 1;
    }

    return 0;
}

uint8_t check_next(token_type_t ty)
{
    if (!(list->next)) return 0;
    return list->next->ty == ty;
}

uint8_t check_token(token_type_t ty)
{
    if (!list) return 0;
    return list->ty == ty;
}

ast_node_t *ast_parse(void)
{
    list = head->next;

    if (!check_token(RETURN)) {
        fprintf(stderr, "error: expected return\n");
        exit(1);
    }
    next();

    ast_node_t *node = expression();

    if (!check_token(SEMICOLON)) {
        fprintf(stderr, "error: expected ;\n");
        exit(1);
    }

    return node;
}

ast_node_t *expression(void)
{
    ast_node_t *t = term();

    while (check_token(PLUS) || check_token(MINUS)) {
        ast_node_t *b = malloc(sizeof(ast_node_t));
        b->ty = BINARY;
        b->binary.op = check_token(PLUS) ? OP_PLUS : OP_MINUS;
        next();
        b->binary.left = t;
        b->binary.right = term();

        t = b;
    }

    return t;

}

ast_node_t *term(void)
{
    ast_node_t *t = factor();

    while (check_token(STAR) || check_token(SLASH)) {
        ast_node_t *b = malloc(sizeof(ast_node_t));
        b->ty = BINARY;
        b->binary.op = check_token(STAR) ? OP_STAR : OP_SLASH;
        next();
        b->binary.left = t;
        b->binary.right = factor();

        t = b;
    }

    return t;

}

ast_node_t *factor(void)
{
    if (check_token(NUMBER)) {
        ast_node_t *node = malloc(sizeof(ast_node_t));
        node->integer = atoi(list->lexeme);
        node->ty = INTEGER;
        next();

        return node;
    }

    if (check_token(LPAREN)) {
        next();                          // skip (
        ast_node_t *node = expression(); // parse what's inside
        next();                          // skip )
        return node;
    }

    return NULL;
}

void ast_walk(ast_node_t *ast)
{
    if (!ast) return;


    if (ast->ty == INTEGER) {
        printf("%lu", (unsigned long)ast->integer);
    } else if (ast->ty == BINARY) {
        printf("(");
        ast_walk(ast->binary.left);
        printf(" %c ", "+-*/"[ast->binary.op]);
        ast_walk(ast->binary.right);
        printf(")\n");
    }
}
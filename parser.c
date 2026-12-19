#include "parser.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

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

static char *names[100];
static int count = 0;

static int find_var(const char *name)
{
    for (int i = 0; i < count; i++)
        if (strcmp(names[i], name) == 0) return (i + 1) * 8;
    return 0;
}

static void fail(const char *msg)
{
    fprintf(stderr, "error: %s\n", msg);
    exit(1);
}

static void expect(token_type_t ty, const char *msg)
{
    if (!check_token(ty)) fail(msg);
    next();
}

static ast_node_t *assignment(void)
{
    ast_node_t *node = calloc(1, sizeof(ast_node_t));
    node->ty = SET;
    node->offset = find_var(list->lexeme);
    if (!node->offset) fail("unknown variable");
    next();
    expect(ASSIGN, "expected =");
    node->value = expression();
    return node;
}

static ast_node_t *statement(void)
{
    ast_node_t *node = calloc(1, sizeof(ast_node_t));

    if (check_token(IF)) {
        next();
        expect(LPAREN, "expected (");
        node->ty = IF_STMT;
        node->value = expression();
        expect(RPAREN, "expected )");
        node->body = statement();
        if (check_token(ELSE)) {
            next();
            node->else_body = statement();
        }
        return node;
    }

    if (check_token(LBRACE)) {
        int saved = count;
        next();
        node->ty = BLOCK;
        ast_node_t **tail = &node->body;
        while (list && !check_token(RBRACE)) {
            *tail = statement();
            tail = &(*tail)->next;
        }
        expect(RBRACE, "expected }");
        count = saved;
        return node;
    }

    if (check_token(WHILE)) {
        next();
        expect(LPAREN, "expected (");
        node->ty = LOOP;
        node->value = expression();
        expect(RPAREN, "expected )");
        node->body = statement();
        return node;
    }

    if (check_token(STAR)) {                 // *p = value;
        next();
        node->ty = STORE;
        node->body = unary();                // which address to write to
        expect(ASSIGN, "expected =");
        node->value = expression();
        expect(SEMICOLON, "expected ;");
        return node;
    }

    if (check_token(IDENTIFIER) && check_next(LPAREN)) {
        free(node);
        node = factor();                     // a call used as a statement
        expect(SEMICOLON, "expected ;");
        return node;
    }

    if (check_token(IDENTIFIER)) {
        free(node);
        node = assignment();
        expect(SEMICOLON, "expected ;");
        return node;
    }

    if (check_token(FOR)) {
        int saved = count;
        next();
        expect(LPAREN, "expected (");
        ast_node_t *init = statement();      // eats its own ;
        ast_node_t *cond = expression();
        expect(SEMICOLON, "expected ;");
        ast_node_t *step = assignment();
        expect(RPAREN, "expected )");
        ast_node_t *body = statement();

        ast_node_t *inner = calloc(1, sizeof(ast_node_t));
        inner->ty = BLOCK;                   // { body; step }
        inner->body = body;
        body->next = step;

        ast_node_t *loop = calloc(1, sizeof(ast_node_t));
        loop->ty = LOOP;                     // while (cond) inner
        loop->value = cond;
        loop->body = inner;

        node->ty = BLOCK;                    // { init; loop }
        node->body = init;
        init->next = loop;
        count = saved;
        return node;
    }

    if (check_token(INT_KW)) {
        next();
        while (check_token(STAR)) next();    // pointer declaration
        if (!check_token(IDENTIFIER)) fail("expected name");
        char *name = list->lexeme;
        next();
        expect(ASSIGN, "expected =");

        node->ty = DECL;
        node->identifier = name;
        node->value = expression();

        if (find_var(name)) fail("variable already declared");
        if (count == 100) fail("too many variables");
        names[count++] = name;
        node->offset = count * 8;
    } else if (check_token(RETURN)) {
        next();
        node->ty = RET;
        node->value = expression();
    } else {
        fail("expected int or return");
    }

    expect(SEMICOLON, "expected ;");
    return node;
}

static ast_node_t *function(void)
{
    if (!check_token(INT_KW)) fail("expected int");
    next();
    while (check_token(STAR)) next();        // pointer return type
    if (!check_token(IDENTIFIER)) fail("expected function name");

    ast_node_t *fn = calloc(1, sizeof(ast_node_t));
    fn->ty = FUNC;
    fn->identifier = list->lexeme;
    next();

    count = 0;                               // each function starts with no variables
    expect(LPAREN, "expected (");
    while (!check_token(RPAREN)) {
        if (fn->nargs == 6) fail("too many parameters");
        if (!check_token(INT_KW)) fail("expected int");
        next();
        while (check_token(STAR)) next();    // pointer parameter
        if (!check_token(IDENTIFIER)) fail("expected parameter name");
        names[count++] = list->lexeme;       // parameters are variables too
        fn->nargs++;
        next();
        if (check_token(COMMA)) next(); else break;
    }
    expect(RPAREN, "expected )");

    if (!check_token(LBRACE)) fail("expected {");
    fn->body = statement();
    return fn;
}

ast_node_t *ast_parse(void)
{
    list = head->next;

    ast_node_t *first = NULL;
    ast_node_t **tail = &first;

    while (list) {
        *tail = function();
        tail = &(*tail)->next;
    }
    return first;
}

ast_node_t *expression(void)               // handles ||
{
    ast_node_t *t = logical_and();

    while (check_token(LOG_OR)) {
        next();
        ast_node_t *b = calloc(1, sizeof(ast_node_t));
        b->ty = BINARY;
        b->binary.op = OP_OR;
        b->binary.left = t;
        b->binary.right = logical_and();
        t = b;
    }

    return t;
}

ast_node_t *logical_and(void)              // handles &&
{
    ast_node_t *t = comparison();

    while (check_token(LOG_AND)) {
        next();
        ast_node_t *b = calloc(1, sizeof(ast_node_t));
        b->ty = BINARY;
        b->binary.op = OP_AND;
        b->binary.left = t;
        b->binary.right = comparison();
        t = b;
    }

    return t;
}

ast_node_t *unary(void)                    // handles -x, !x, &x and *p
{
    if (check_token(MINUS) || check_token(NOT)) {
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->ty = UNARY;
        node->unary.op = check_token(MINUS) ? OP_MINUS : OP_NOT;
        next();
        node->unary.node = unary();
        return node;
    }

    if (check_token(AND)) {                // &x: the address of x
        next();
        if (!check_token(IDENTIFIER)) fail("expected variable after &");
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->ty = ADDR;
        node->offset = find_var(list->lexeme);
        if (!node->offset) fail("unknown variable");
        next();
        return node;
    }

    if (check_token(STAR)) {               // *p: the value p points to
        next();
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->ty = DEREF;
        node->value = unary();
        return node;
    }

    return factor();
}

ast_node_t *comparison(void)
{
    ast_node_t *t = sum();

    while (check_token(GREATER) || check_token(LESS) ||
           check_token(GREATER_EQ) || check_token(LESS_EQ) ||
           check_token(EQUAL) || check_token(NOT_EQ)) {
        op_t op;
        if (check_token(GREATER))         op = OP_GREATER;
        else if (check_token(LESS))       op = OP_LESS;
        else if (check_token(GREATER_EQ)) op = OP_GREATER_EQ;
        else if (check_token(LESS_EQ))    op = OP_LESS_EQ;
        else if (check_token(EQUAL))      op = OP_EQUAL;
        else                              op = OP_NOT_EQ;
        next();

        ast_node_t *b = calloc(1, sizeof(ast_node_t));
        b->ty = BINARY;
        b->binary.op = op;
        b->binary.left = t;
        b->binary.right = sum();
        t = b;
    }

    return t;
}

ast_node_t *sum(void)
{
    ast_node_t *t = term();

    while (check_token(PLUS) || check_token(MINUS)) {
        ast_node_t *b = calloc(1, sizeof(ast_node_t));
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
    ast_node_t *t = unary();

    while (check_token(STAR) || check_token(SLASH)) {
        ast_node_t *b = calloc(1, sizeof(ast_node_t));
        b->ty = BINARY;
        b->binary.op = check_token(STAR) ? OP_STAR : OP_SLASH;
        next();
        b->binary.left = t;
        b->binary.right = unary();

        t = b;
    }

    return t;
}

ast_node_t *factor(void)
{
    if (check_token(NUMBER)) {
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->integer = atoi(list->lexeme);
        node->ty = INTEGER;
        next();

        return node;
    }

    if (check_token(STRING)) {
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->ty = STR;
        node->identifier = list->lexeme;
        next();
        return node;
    }

    if (check_token(LPAREN)) {
        next();                          // skip (
        ast_node_t *node = expression(); // parse what's inside
        next();                          // skip )
        return node;
    }

    if (check_token(IDENTIFIER) && check_next(LPAREN)) {
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->ty = CALL;
        node->identifier = list->lexeme;
        next();                          // skip the name
        next();                          // skip (
        while (!check_token(RPAREN)) {
            if (node->nargs == 6) fail("too many arguments");
            node->args[node->nargs++] = expression();
            if (check_token(COMMA)) next(); else break;
        }
        expect(RPAREN, "expected )");
        return node;
    }

    if (check_token(IDENTIFIER)) {
        ast_node_t *node = calloc(1, sizeof(ast_node_t));
        node->ty = ID;
        node->identifier = list->lexeme;
        node->offset = find_var(list->lexeme);
        if (!node->offset) fail("unknown variable");
        next();
        return node;
    }

    return NULL;
}

void ast_walk(ast_node_t *ast)
{
    if (!ast) return;
    if (ast->ty == ID) printf("%s", ast->identifier);
    if (ast->ty == DECL) {
        printf("int %s = ", ast->identifier);
        ast_walk(ast->value);
    }
    if (ast->ty == RET) {
        printf("return ");
        ast_walk(ast->value);
    }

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
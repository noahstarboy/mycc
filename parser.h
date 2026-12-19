#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include <stdint.h>
#include <stddef.h>

typedef enum op {
    OP_PLUS,
    OP_MINUS,
    OP_STAR,
    OP_SLASH,

    OP_GREATER,
    OP_GREATER_EQ,
    OP_LESS,
    OP_LESS_EQ,
    OP_EQUAL,
    OP_NOT_EQ,

    OP_NOT,
    OP_AND,
    OP_OR,
} op_t;

typedef enum ast_type {
    INTEGER,
    FLOAT,
    ID,
    UNARY,
    BINARY,
    DECL,
    RET,
    IF_STMT,
    BLOCK,
    SET,
    LOOP,
    FUNC,
    CALL,
    STR,
    ADDR,
    DEREF,
    STORE,
    INDEX,
    SET_INDEX,
} ast_type_t;

typedef enum expr_type {
    INT8,
    INT16,
    INT32,
    INT64,
    UINT8,
    UINT16,
    UINT32,
    UINT64,
    F32,
    F64,
    VOID,
    STRUCT,
    
} expr_type_t;

typedef struct ast_node {
    ast_type_t ty;
    expr_type_t expr_ty;
    struct ast_node *next;
    struct ast_node *value;
    struct ast_node *body;
    struct ast_node *else_body;
    int nargs;
    int is_array;
    struct ast_node *args[6];
    int offset;
    union {
    uint64_t integer;
    double fl;
    char *identifier;
    struct {
        op_t op;
        struct ast_node *node;
    } unary;
    struct {
        struct ast_node *left;
        struct ast_node *right;
        op_t op;
      } binary;
 };
} ast_node_t;

token_t *next(void);
uint8_t check_token(token_type_t ty);
ast_node_t *ast_parse(void);
ast_node_t *expression(void);
ast_node_t *sum(void);
ast_node_t *comparison(void);
ast_node_t *logical_and(void);
ast_node_t *unary(void);
ast_node_t *term(void);
ast_node_t *factor(void);
void ast_walk(ast_node_t *ast);

#endif
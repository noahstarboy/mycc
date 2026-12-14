#ifndef PARSER_H
#define PARSER_H

#include <lexer.h>
#include <stdint.h>
#include <stddef.h>

typedef enum op {
    OP_PLUS,
    OP_MINUS,
    OP_STAR
    OP_SLASH,

    OP_GREATER,
    OP_GREATER_EQ,
    OP_LESS,
    OP_LESS_EQ,
    OP_EQUAL,
    OP_NOT_EQ,

    OP_NOT,
} op_t;

typedef enum ast_type {
    INTEGER,
    FLOAT,
    ID,
    UNARY,
    BINARY,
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

union ast_node {
    ast_type_t ty;
    expr_type_t expr_ty;
    uint64_t integer;
    double fl;
    char *identifier;
    struct unary {


    };

};

#endif
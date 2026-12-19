#ifndef LEXER_H
#define LEXER_H

typedef enum token_type {
    // literals
    NUMBER,
    IDENTIFIER,
    STRING,

    // arithmetic operators
    PLUS,           
    MINUS,
    STAR,
    SLASH,
    MOD,
    
    PLUS_EQ,
    MINUS_EQ,
    STAR_EQ,
    SLASH_EQ,
    PLUS_PLUS,
    MINUS_MINUS,
    ASSIGN,
    LPAREN,
    RPAREN,
    SEMICOLON,
    INT_KW,
    LBRACE,
    RBRACE,
    LBRACKET,
    RBRACKET,
    COMMA,

    // logival operators
    GREATER,
    LESS,
    GREATER_EQ,
    LESS_EQ,
    EQUAL,
    NOT_EQ,
    LOG_OR,
    LOG_AND,

    // bit operators
    NOT,
    OR,
    OR_EQ,
    AND,
    AND_EQ,
    XOR,
    XOR_EQ,

    // kerywords
    TYPEDEF,
    IF,
    ELSE,
    WHILE,
    FOR,
    RETURN,

} token_type_t;

typedef struct token {
    token_type_t ty;
    char *lexeme;
    struct token *next;
} token_t;

token_t *lexer_parse(const char *source);
void lexer_push(token_type_t ty, char *lexeme);

#endif
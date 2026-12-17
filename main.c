#include <stdio.h>
#include "lexer.h"
#include "parser.h"

void codegen(ast_node_t *n)
{
    if (n->ty == INTEGER) {
        printf("  mov $%lu, %%rax\n", (unsigned long)n->integer);
        return;
    }

    codegen(n->binary.right);
    printf("  push %%rax\n");
    codegen(n->binary.left);
    printf("  pop %%rcx\n");

    if (n->binary.op == OP_PLUS)  printf("  add %%rcx, %%rax\n");
    if (n->binary.op == OP_MINUS) printf("  sub %%rcx, %%rax\n");
    if (n->binary.op == OP_STAR)  printf("  imul %%rcx, %%rax\n");
    if (n->binary.op == OP_SLASH) printf("  cqo\n  idiv %%rcx\n");
}

int main(void)
{
    lexer_parse("return (2 + 3) * 4 - 1;");
    ast_node_t *ast = ast_parse();

    printf(".globl main\nmain:\n");
    codegen(ast);
    printf("  ret\n");
    printf(".section .note.GNU-stack,\"\",@progbits\n");
    return 0;
}
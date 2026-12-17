#include <stdio.h>
#include "lexer.h"
#include "parser.h"

void codegen(ast_node_t *n)
{
    if (n->ty == INTEGER) {
        printf("  mov $%lu, %%rax\n", (unsigned long)n->integer);
    } else if (n->ty == ID) {
        printf("  mov -%d(%%rbp), %%rax\n", n->offset);       // read variable
    } else if (n->ty == DECL) {
        codegen(n->value);
        printf("  mov %%rax, -%d(%%rbp)\n", n->offset);       // store variable
    } else if (n->ty == RET) {
        codegen(n->value);
        printf("  leave\n  ret\n");
    } else if (n->ty == BINARY) {
        codegen(n->binary.right);
        printf("  push %%rax\n");
        codegen(n->binary.left);
        printf("  pop %%rcx\n");

        if (n->binary.op == OP_PLUS)  printf("  add %%rcx, %%rax\n");
        if (n->binary.op == OP_MINUS) printf("  sub %%rcx, %%rax\n");
        if (n->binary.op == OP_STAR)  printf("  imul %%rcx, %%rax\n");
        if (n->binary.op == OP_SLASH) printf("  cqo\n  idiv %%rcx\n");
    }
}

int main(void)
{
    lexer_parse("int a = 5; int b = 3; return a * b;");
    ast_node_t *ast = ast_parse();

    printf(".globl main\nmain:\n");
    printf("  push %%rbp\n  mov %%rsp, %%rbp\n");
    printf("  sub $800, %%rsp\n");                // room for 100 variables

    for (ast_node_t *n = ast; n; n = n->next) {
        codegen(n);
    }

    printf("  mov $0, %%rax\n  leave\n  ret\n");  // if there is no return
    printf(".section .note.GNU-stack,\"\",@progbits\n");
    return 0;
}
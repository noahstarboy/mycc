#include <stdio.h>
#include "lexer.h"
#include "parser.h"

static const char *regs[] = {"%rdi", "%rsi", "%rdx", "%rcx", "%r8", "%r9"};
static void emit_string(const char *s)
{
    putchar('"');
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') printf("\\%c", c);
        else if (c == '\n')        printf("\\n");
        else if (c == '\t')        printf("\\t");
        else if (c < 32 || c > 126) printf("\\%03o", c);
        else                       putchar(c);
    }
    putchar('"');
}

void codegen(ast_node_t *n)
{
    if (n->ty == INTEGER) {
        printf("  mov $%lu, %%rax\n", (unsigned long)n->integer);

    } else if (n->ty == ID) {
        printf("  mov -%d(%%rbp), %%rax\n", n->offset);

    } else if (n->ty == DECL) {
        codegen(n->value);
        printf("  mov %%rax, -%d(%%rbp)\n", n->offset);

    } else if (n->ty == RET) {
        codegen(n->value);
        printf("  leave\n  ret\n");

    } else if (n->ty == IF_STMT) {
        static int labels = 0;
        int label = labels++;
        codegen(n->value);
        printf("  cmp $0, %%rax\n  je .Lelse%d\n", label);
        codegen(n->body);
        printf("  jmp .Lend%d\n.Lelse%d:\n", label, label);
        if (n->else_body) codegen(n->else_body);
        printf(".Lend%d:\n", label);

    } else if (n->ty == BLOCK) {
        for (ast_node_t *s = n->body; s; s = s->next) {
            codegen(s);
        }

    } else if (n->ty == SET) {
        codegen(n->value);
        printf("  mov %%rax, -%d(%%rbp)\n", n->offset);

    } else if (n->ty == LOOP) {
        static int loops = 0;
        int label = loops++;
        printf(".Wstart%d:\n", label);
        codegen(n->value);
        printf("  cmp $0, %%rax\n  je .Wend%d\n", label);
        codegen(n->body);
        printf("  jmp .Wstart%d\n.Wend%d:\n", label, label);

    } else if (n->ty == FUNC) {
        printf(".globl %s\n%s:\n", n->identifier, n->identifier);
        printf("  push %%rbp\n  mov %%rsp, %%rbp\n  sub $800, %%rsp\n");
        for (int i = 0; i < n->nargs; i++) {                  
            printf("  mov %s, -%d(%%rbp)\n", regs[i], (i + 1) * 8);
        }
        codegen(n->body);
        printf("  mov $0, %%rax\n  leave\n  ret\n");

    } else if (n->ty == STR) {
        static int strs = 0;
        int label = strs++;
        printf(".section .rodata\n.LC%d:\n  .string ", label);
        emit_string(n->identifier);
        printf("\n.text\n  lea .LC%d(%%rip), %%rax\n", label);

    } else if (n->ty == CALL) {
        static int calls = 0;
        int label = calls++;
        for (int i = 0; i < n->nargs; i++) {              
            codegen(n->args[i]);
            printf("  push %%rax\n");
        }
        for (int i = n->nargs - 1; i >= 0; i--) {             
            printf("  pop %s\n", regs[i]);
        }
        printf("  mov %%rsp, %%rax\n  and $15, %%rax\n  jnz .Lcall%d\n", label);
        printf("  mov $0, %%rax\n  call %s\n  jmp .Lcallend%d\n", n->identifier, label);
        printf(".Lcall%d:\n  sub $8, %%rsp\n  mov $0, %%rax\n  call %s\n  add $8, %%rsp\n",
               label, n->identifier);
        printf(".Lcallend%d:\n", label);

    } else if (n->ty == ADDR) {
        printf("  lea -%d(%%rbp), %%rax\n", n->offset);

    } else if (n->ty == DEREF) {
        codegen(n->value);
        printf("  mov (%%rax), %%rax\n");

    } else if (n->ty == STORE) {
        codegen(n->body);                    
        printf("  push %%rax\n");
        codegen(n->value);                   
        printf("  pop %%rcx\n  mov %%rax, (%%rcx)\n");

    } else if (n->ty == INDEX) {                              
        codegen(n->value);                                    
        printf("  imul $8, %%rax\n");
        if (n->is_array) printf("  lea -%d(%%rbp), %%rcx\n", n->offset);
        else             printf("  mov -%d(%%rbp), %%rcx\n", n->offset);
        printf("  add %%rcx, %%rax\n  mov (%%rax), %%rax\n");

    } else if (n->ty == SET_INDEX) {                         
        codegen(n->value);                                    
        printf("  push %%rax\n");
        codegen(n->body);                                     
        printf("  imul $8, %%rax\n");
        if (n->is_array) printf("  lea -%d(%%rbp), %%rcx\n", n->offset);
        else             printf("  mov -%d(%%rbp), %%rcx\n", n->offset);
        printf("  add %%rcx, %%rax\n  pop %%rcx\n  mov %%rcx, (%%rax)\n");

    } else if (n->ty == UNARY) {
        codegen(n->unary.node);
        if (n->unary.op == OP_MINUS) printf("  neg %%rax\n");
        if (n->unary.op == OP_NOT)   printf("  cmp $0, %%rax\n  sete %%al\n  movzb %%al, %%rax\n");

    } else if (n->ty == BINARY && n->binary.op == OP_AND) {
        static int ands = 0;
        int label = ands++;
        codegen(n->binary.left);                           // stops early if false
        printf("  cmp $0, %%rax\n  je .Landf%d\n", label);
        codegen(n->binary.right);
        printf("  cmp $0, %%rax\n  je .Landf%d\n", label);
        printf("  mov $1, %%rax\n  jmp .Lande%d\n.Landf%d:\n  mov $0, %%rax\n.Lande%d:\n",
               label, label, label);

    } else if (n->ty == BINARY && n->binary.op == OP_OR) {
        static int ors = 0;
        int label = ors++;
        codegen(n->binary.left);                           // stops early if true
        printf("  cmp $0, %%rax\n  jne .Lort%d\n", label);
        codegen(n->binary.right);
        printf("  cmp $0, %%rax\n  jne .Lort%d\n", label);
        printf("  mov $0, %%rax\n  jmp .Lore%d\n.Lort%d:\n  mov $1, %%rax\n.Lore%d:\n",
               label, label, label);

    } else if (n->ty == BINARY) {
        codegen(n->binary.right);
        printf("  push %%rax\n");
        codegen(n->binary.left);
        printf("  pop %%rcx\n");

        if (n->binary.op == OP_PLUS)       printf("  add %%rcx, %%rax\n");
        if (n->binary.op == OP_MINUS)      printf("  sub %%rcx, %%rax\n");
        if (n->binary.op == OP_STAR)       printf("  imul %%rcx, %%rax\n");
        if (n->binary.op == OP_SLASH)      printf("  cqo\n  idiv %%rcx\n");
        if (n->binary.op == OP_GREATER)    printf("  cmp %%rcx, %%rax\n  setg %%al\n  movzb %%al, %%rax\n");
        if (n->binary.op == OP_LESS)       printf("  cmp %%rcx, %%rax\n  setl %%al\n  movzb %%al, %%rax\n");
        if (n->binary.op == OP_GREATER_EQ) printf("  cmp %%rcx, %%rax\n  setge %%al\n  movzb %%al, %%rax\n");
        if (n->binary.op == OP_LESS_EQ)    printf("  cmp %%rcx, %%rax\n  setle %%al\n  movzb %%al, %%rax\n");
        if (n->binary.op == OP_EQUAL)      printf("  cmp %%rcx, %%rax\n  sete %%al\n  movzb %%al, %%rax\n");
        if (n->binary.op == OP_NOT_EQ)     printf("  cmp %%rcx, %%rax\n  setne %%al\n  movzb %%al, %%rax\n");
    }
}

int main(int argc, char **argv)
{
    if (argc != 2) {
        fprintf(stderr, "usage: ./mycc file.c\n");
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror(argv[1]);
        return 1;
    }

    static char source[65536];               // files up to 64 KB
    size_t len = fread(source, 1, sizeof(source) - 1, f);
    source[len] = '\0';
    fclose(f);

    lexer_parse(source);
    ast_node_t *ast = ast_parse();

    for (ast_node_t *n = ast; n; n = n->next) {
        codegen(n);
    }

    printf(".section .note.GNU-stack,\"\",@progbits\n");
    return 0;
}
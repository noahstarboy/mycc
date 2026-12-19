# mycc

A small C compiler written in C. It reads a subset of C and generates
x86-64 assembly (AT&T syntax) for Linux.

## Features

- Integer arithmetic: `+ - * /` with correct precedence and brackets
- Comparisons: `> < >= <= == !=`
- Variables: `int x = 5;` and assignment `x = x + 1;`
- Control flow: `if` / `else`, `while`, `for`
- Blocks `{ }` with scoping
- `return`, `int main()` and `//` comments
- Functions with up to 6 parameters, calls and recursion
- `printf` with string literals, and `#include` lines are skipped
- Logical operators `&&` `||` `!` with short-circuiting, and unary minus

## How it works

```
source code -> lexer -> tokens -> parser -> AST -> code generator -> assembly
```

- `lexer.c`: turns text into tokens
- `parser.c`: recursive descent parser that builds the syntax tree
- `main.c`: walks the tree and prints assembly

## Build and run

```bash
make
./mycc test.c > out.s
cc out.s -o out
./out
echo $?
```

The result of `main` is the program's exit code.

## Example

```c
int main() {
    int s = 0;
    for (int i = 1; i <= 10; i = i + 1) {
        s = s + i;
    }
    return s;
}
```

This returns `55`.

## Tests

```bash
./run_tests.sh
```

Each file in `tests/` is compiled with mycc and with the system `cc`,
and the results are compared.

## Not supported yet

Pointers, arrays, `char`, string variables, global variables.

## Credits

Inspired by lolzdev's "I made a C compiler in C" video.
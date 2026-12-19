#include <stdio.h>

int fib(int n) {
    if (n < 2) { return n; }
    return fib(n - 1) + fib(n - 2);
}

int main() {
    printf("hello from mycc\n");
    for (int i = 1; i <= 10; i = i + 1) {
        printf("fib(%d) = %d\n", i, fib(i));
    }
    return 0;
}
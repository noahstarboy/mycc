#include <stdio.h>

int swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
    return 0;
}

int main() {
    int x = 3;
    int y = 9;
    int *p = &x;
    *p = *p + 4;
    swap(&x, &y);
    printf("x=%d y=%d\n", x, y);
    return x * 10 + y;
}

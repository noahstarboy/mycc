#include <stdio.h>

int sum(int *a, int n) {
    int s = 0;
    for (int i = 0; i < n; i = i + 1) {
        s = s + a[i];
    }
    return s;
}

int main() {
    int a[5];
    for (int i = 0; i < 5; i = i + 1) {
        a[i] = (i + 1) * (i + 1);
    }
    int b[3];
    b[0] = 1;
    b[1] = 2;
    b[2] = 3;
    printf("sum a = %d\n", sum(a, 5));
    return sum(a, 5) + sum(b, 3);
}

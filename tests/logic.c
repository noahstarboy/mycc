#include <stdio.h>

int boom() {
    printf("boom\n");
    return 1;
}

int main() {
    int a = -5;
    int b = 3;
    int r = 0;
    if (a < 0 && b > 2) { r = r + 1; }
    if (a > 0 || b == 3) { r = r + 2; }
    if (!(a == b)) { r = r + 4; }
    if (!0) { r = r + 8; }
    r = r + -a * 2;
    if (0 && boom()) { r = r + 100; }
    if (1 || boom()) { r = r + 16; }
    printf("r = %d\n", r);
    return r;
}

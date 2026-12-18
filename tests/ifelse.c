int main() {
    int a = 7;
    int r = 0;
    if (a >= 7) { r = r + 1; }
    if (a != 7) { r = r + 4; }
    if (a == 7) { r = r + 8; } else { r = r + 16; }
    return r;
}

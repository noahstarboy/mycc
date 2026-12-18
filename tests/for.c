int main() {
    // two loops with the same name
    int s = 0;
    for (int i = 0; i < 3; i = i + 1) { s = s + i; }
    for (int i = 0; i < 4; i = i + 1) { s = s + i; }
    return s;
}

int main() {
    int count = 0;
    for (int i = 0; i < 5; i = i + 1) {
        for (int j = 0; j < 5; j = j + 1) {
            if (i < j) { count = count + 1; }
        }
    }
    return count;
}

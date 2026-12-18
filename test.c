int five() { return 5; }

int double_it() {
    int x = five();
    return x * 2;
}

int main() { return double_it() + five(); }
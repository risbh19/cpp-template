// gen.cpp — adapt per problem; takes the seed as argv[1]
#include <bits/stdc++.h>
int main(int argc, char** argv) {
    if (argc != 2) return 1;
    std::mt19937 rng(atoi(argv[1]));
    auto R = [&](int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); };
    int n = R(1, 8);
    printf("1\n%d\n", n);                       // t = 1, then n
    for (int i = 0; i < n; i++) printf("%d ", R(1, 10));
    printf("\n");
}

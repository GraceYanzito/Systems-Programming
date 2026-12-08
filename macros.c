#include <stdio.h>

// ref: choice := (e and f) xor ((not e) and g)
// src: https://en.wikipedia.org/wiki/SHA-2

int _choice(int e, int f, int g) {
    if (e == 1) {
        return f;
    } else {
        return g;
    }
}

void choice(int e[8], int f[8], int g[8], int result[8]) {
    for (int i = 0; i < 8; i++) {
        result[i] = _choice(e[i], f[i], g[i]);
    }
}

// median is just majority vote for 3 bits
int _median(int e, int f, int g) {
    int sum = e + f + g;
    if (sum > 2) {
        return 1;
    }
    return 0;
}

void median(int e[8], int f[8], int g[8], int result[8]) {
    for (int i = 0; i < 8; i++) {
        result[i] = _median(e[i], f[i], g[i]);
    }
}

void rotleft(int a[8], int n, int result[8]) {
    for (int i = 0; i < 8; i++) {
        int new_index = (i + n) % 8;
        result[i] = a[new_index];
    }
}

void print_bits(int arr[8]) {
    for (int i = 0; i <= 8; i++) {
        printf("%d", arr[i]);
    }
}

int main() {
    // Hardcoded itertools.product([0, 1], repeat=3)
    int tester[8][3] = {
        {0, 0, 0},
        {0, 0, 1},
        {0, 1, 0},
        {0, 1, 1},
        {1, 0, 0},
        {1, 0, 1},
        {1, 1, 0},
        {1, 1, 1}
    };

    printf(" === Boolean Choice === \n");
    for (int i = 0; i < 8; i++) {
        int ans = _choice(tester[i][0], tester[i][1], tester[i][2]);
        printf("_choice(%d, %d, %d) -> %d\n", tester[i][0], tester[i][1], tester[i][2], ans);
    }

    // Transpose tester into 3 arrays of 8 bits (zip(*tester))
    int arrays[3][8];
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 3; j++) {
            arrays[j][i] = tester[i][j];
        }
    }

    int out[8];

    printf(" === Bitwise Choice === \n");
    choice(arrays[0], arrays[1], arrays[2], out);
    printf("choice('");
    print_bits(arrays[0]);
    printf("', '");
    print_bits(arrays[1]);
    printf("', '");
    print_bits(arrays[2]);
    printf("') -> '");
    print_bits(out);
    printf("'\n");

    printf(" === Boolean Median === \n");
    for (int i = 0; i < 8; i++) {
        int ans = _median(tester[i][0], tester[i][1], tester[i][2]);
        printf("_median(%d, %d, %d) -> %d\n", tester[i][0], tester[i][1], tester[i][2], ans);
    }

    printf(" === Bitwise Median === \n");
    median(arrays[0], arrays[1], arrays[2], out);
    printf("median('");
    print_bits(arrays[0]);
    printf("', '");
    print_bits(arrays[1]);
    printf("', '");
    print_bits(arrays[2]);
    printf("') -> '");
    print_bits(out);
    printf("'\n");

    printf(" === Bitwise Rotleft === \n");
    int array[8] = {0, 0, 1, 0, 1, 1, 0, 1};
    for (int n = 0; n <= 8; n++) {
        rotleft(array, n, out);
        printf("rotleft(");
        print_bits(array);
        printf(",%d) -> ", n);
        print_bits(out);
        printf("\n");
    }

    return 0;
}


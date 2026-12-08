#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static uint64_t modexp(uint64_t base, uint64_t exp, uint64_t mod) {
    uint64_t res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) {
            res = (res * base) % mod;
        }
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return res;
}

int main(int argc, char **argv) {
    FILE *fkey, *fin, *fout;
    unsigned long n_in = 0, exp_in = 0, d_unused = 0;
    uint32_t m = 0, c = 0;
    size_t bytes_read;

    if (argc != 4) {
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0) {
        fkey = fopen("unsafe.pub", "r");
        if (!fkey) return 1;
        fscanf(fkey, "-----BEGIN UNSAFE PUBLIC KEY-----\n%lx\n%lx\n-----END UNSAFE PUBLIC KEY-----\n", &n_in, &exp_in);
        fclose(fkey);
    } else if (strcmp(argv[1], "-d") == 0) {
        fkey = fopen("unsafe.bad", "r");
        if (!fkey) return 1;
        fscanf(fkey, "-----BEGIN UNSAFE PRIVATE KEY-----\n%lx\n%lx\n%lx\n-----END UNSAFE PRIVATE KEY-----\n", &n_in, &d_unused, &exp_in);
        fclose(fkey);
    } else {
        return 1;
    }

    fin = fopen(argv[2], "rb");
    if (!fin) return 1;
    bytes_read = fread(&m, 1, sizeof(uint32_t), fin);
    fclose(fin);
    if (bytes_read == 0) return 1;

    c = (uint32_t)modexp((uint64_t)m, (uint64_t)exp_in, (uint64_t)n_in);

    fout = fopen(argv[3], "wb");
    if (!fout) return 1;
    fwrite(&c, 1, sizeof(uint32_t), fout);
    fclose(fout);

    return 0;
}

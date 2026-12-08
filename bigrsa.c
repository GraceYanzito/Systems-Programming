#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "4096_t.h"

static void hex_to_big(const char *hex, uint64_t *n) {
    size_t len = strlen(hex);
    size_t word_idx = 0;
    char chunk[17];
    size_t pos = len;

    memset(n, 0, BYTES);
    while (pos > 0 && word_idx < S) {
        size_t take = (pos >= 16) ? 16 : pos;
        pos -= take;
        memcpy(chunk, hex + pos, take);
        chunk[take] = '\0';
        n[word_idx++] = (uint64_t)strtoull(chunk, NULL, 16);
    }
}

static void big_modexp(uint64_t *base, uint64_t *exp, uint64_t *mod, uint64_t *res) {
    uint64_t b[S], r[S], tmp[S];
    size_t i, bit;

    memset(r, 0, BYTES);
    r[0] = 1;
    memcpy(b, base, BYTES);
    bigrem(b, mod, b);

    for (i = 0; i < S; i++) {
        uint64_t word = exp[i];
        for (bit = 0; bit < 64; bit++) {
            if (word & 1ULL) {
                bigmul(r, b, tmp);
                bigrem(tmp, mod, r);
            }
            word >>= 1;
            bigmul(b, b, tmp);
            bigrem(tmp, mod, b);
        }
    }
    memcpy(res, r, BYTES);
}

static int read_key(const char *filename, int is_private, uint64_t *n, uint64_t *exp) {
    FILE *fp = fopen(filename, "r");
    char line[1100];
    char hex_n[1100], hex_e[1100], hex_d[1100];

    if (!fp) return 0;

    if (!fgets(line, sizeof(line), fp)) { fclose(fp); return 0; }
    if (!fgets(hex_n, sizeof(hex_n), fp)) { fclose(fp); return 0; }
    if (!fgets(hex_e, sizeof(hex_e), fp)) { fclose(fp); return 0; }

    hex_n[strcspn(hex_n, "\r\n")] = '\0';
    hex_e[strcspn(hex_e, "\r\n")] = '\0';
    hex_to_big(hex_n, n);

    if (is_private) {
        if (!fgets(hex_d, sizeof(hex_d), fp)) { fclose(fp); return 0; }
        hex_d[strcspn(hex_d, "\r\n")] = '\0';
        hex_to_big(hex_d, exp);
    } else {
        hex_to_big(hex_e, exp);
    }

    fclose(fp);
    return 1;
}

int main(int argc, char **argv) {
    uint64_t n[S], exp[S], m[S], c[S];
    FILE *fin, *fout;
    size_t nread;

    if (argc != 4) {
        return 1;
    }

    if (strcmp(argv[1], "-e") == 0) {
        if (!read_key("unsafe.pub", 0, n, exp)) return 1;
    } else if (strcmp(argv[1], "-d") == 0) {
        if (!read_key("unsafe.bad", 1, n, exp)) return 1;
    } else {
        return 1;
    }

    fin = fopen(argv[2], "rb");
    if (!fin) return 1;
    memset(m, 0, BYTES);
    nread = fread(m, 1, BYTES, fin);
    fclose(fin);
    if (nread == 0) return 1;

    big_modexp(m, exp, n, c);

    fout = fopen(argv[3], "wb");
    if (!fout) return 1;
    fwrite(c, 1, BYTES, fout);
    fclose(fout);

    return 0;
}

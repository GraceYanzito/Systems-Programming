#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <gmp.h>
#include "4096_t.h"

static void prigmp(uint64_t *big, uint8_t words) {
    mpz_t m;
    FILE *fp = fopen("/dev/urandom", "rb");
    if (!fp) {
        exit(1);
    }
    memset(big, 0, BYTES);
    if (fread(big, sizeof(uint64_t), words, fp) != words) {
        fclose(fp);
        exit(1);
    }
    fclose(fp);

    /* Ensure top bit is set so primes are full width */
    big[words - 1] |= (1ULL << 63);

    mpz_init(m);
    mpz_import(m, S, -1, sizeof(uint64_t), 0, 0, big);
    mpz_nextprime(m, m);
    memset(big, 0, BYTES);
    mpz_export(big, NULL, -1, sizeof(uint64_t), 0, 0, m);
    mpz_clear(m);
}

static void big_to_hex(const uint64_t *n, char *buf) {
    size_t i = S;
    int started = 0;
    char *ptr = buf;

    while (i > 0) {
        i--;
        if (!started) {
            if (n[i] != 0) {
                ptr += sprintf(ptr, "%lx", (unsigned long)n[i]);
                started = 1;
            }
        } else {
            ptr += sprintf(ptr, "%016lx", (unsigned long)n[i]);
        }
    }
    if (!started) {
        sprintf(ptr, "0");
    }
}

int main(void) {
    uint64_t p_arr[S], q_arr[S];
    mpz_t p, q, n, phi, p1, q1, e, d, g;
    char hex_n[1025], hex_e[1025], hex_d[1025];
    FILE *fbad, *fpub;

    mpz_inits(p, q, n, phi, p1, q1, e, d, g, NULL);
    mpz_set_ui(e, 65537UL);

    do {
        /* 32 words * 64 bits = 2048-bit primes -> 4096-bit n */
        prigmp(p_arr, 32);
        do {
            prigmp(q_arr, 32);
        } while (memcmp(p_arr, q_arr, BYTES) == 0);

        mpz_import(p, S, -1, sizeof(uint64_t), 0, 0, p_arr);
        mpz_import(q, S, -1, sizeof(uint64_t), 0, 0, q_arr);

        mpz_mul(n, p, q);
        mpz_sub_ui(p1, p, 1);
        mpz_sub_ui(q1, q, 1);
        mpz_mul(phi, p1, q1);
        mpz_gcd(g, e, phi);
    } while (mpz_cmp_ui(g, 1) != 0 || mpz_sizeinbase(n, 2) > 4096);

    if (mpz_invert(d, e, phi) == 0) {
        return 1;
    }

    memset(p_arr, 0, BYTES);
    mpz_export(p_arr, NULL, -1, sizeof(uint64_t), 0, 0, n);
    big_to_hex(p_arr, hex_n);

    memset(p_arr, 0, BYTES);
    mpz_export(p_arr, NULL, -1, sizeof(uint64_t), 0, 0, e);
    big_to_hex(p_arr, hex_e);

    memset(p_arr, 0, BYTES);
    mpz_export(p_arr, NULL, -1, sizeof(uint64_t), 0, 0, d);
    big_to_hex(p_arr, hex_d);

    fbad = fopen("unsafe.bad", "w");
    if (!fbad) return 1;
    fprintf(fbad, "-----BEGIN UNSAFE PRIVATE KEY-----\n");
    fprintf(fbad, "%s\n%s\n%s\n", hex_n, hex_e, hex_d);
    fprintf(fbad, "-----END UNSAFE PRIVATE KEY-----\n");
    fclose(fbad);

    fpub = fopen("unsafe.pub", "w");
    if (!fpub) return 1;
    fprintf(fpub, "-----BEGIN UNSAFE PUBLIC KEY-----\n");
    fprintf(fpub, "%s\n%s\n", hex_n, hex_e);
    fprintf(fpub, "-----END UNSAFE PUBLIC KEY-----\n");
    fclose(fpub);

    mpz_clears(p, q, n, phi, p1, q1, e, d, g, NULL);
    return 0;
}

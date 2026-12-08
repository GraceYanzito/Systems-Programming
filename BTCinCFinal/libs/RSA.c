#include <stdio.h>
#include <stdint.h>
#include "rsa.h"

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

uint32_t rsa_sign_u32(uint32_t msg_word, const char *priv_key_path) {
    unsigned long n_in = 0, e_unused = 0, d_in = 0;
    FILE *fkey = fopen(priv_key_path, "r");
    if (!fkey) return 0;
    fscanf(fkey, "-----BEGIN UNSAFE PRIVATE KEY-----\n%lx\n%lx\n%lx\n-----END UNSAFE PRIVATE KEY-----\n",
           &n_in, &e_unused, &d_in);
    fclose(fkey);
    return (uint32_t)modexp((uint64_t)msg_word, (uint64_t)d_in, (uint64_t)n_in);
}

uint32_t rsa_verify_u32(uint32_t sig_word, const char *pub_key_path) {
    unsigned long n_in = 0, e_in = 0;
    FILE *fkey = fopen(pub_key_path, "r");
    if (!fkey) return 0;
    fscanf(fkey, "-----BEGIN UNSAFE PUBLIC KEY-----\n%lx\n%lx\n-----END UNSAFE PUBLIC KEY-----\n",
           &n_in, &e_in);
    fclose(fkey);
    return (uint32_t)modexp((uint64_t)sig_word, (uint64_t)e_in, (uint64_t)n_in);
}

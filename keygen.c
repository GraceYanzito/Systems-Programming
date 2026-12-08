#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

static int is_prime(uint64_t n) {
    uint64_t i;
    if (n < 2) return 0;
    if (n % 2 == 0) return (n == 2);
    for (i = 3; i * i <= n; i += 2) {
        if (n % i == 0) return 0;
    }
    return 1;
}

static uint64_t gen_prime16(void) {
    uint64_t p;
    do {
        p = ((uint64_t)(rand() & 0x7FFF) << 1) | 0x8001ULL;
    } while (!is_prime(p));
    return p;
}

static uint64_t gcd(uint64_t a, uint64_t b) {
    uint64_t t;
    while (b != 0) {
        t = b;
        b = a % b;
        a = t;
    }
    return a;
}

static uint64_t modinv(uint64_t e, uint64_t phi) {
    int64_t t = 0, newt = 1;
    int64_t r = (int64_t)phi, newr = (int64_t)e;
    int64_t q, tmp;

    while (newr != 0) {
        q = r / newr;
        tmp = newt;
        newt = t - q * newt;
        t = tmp;
        tmp = newr;
        newr = r - q * newr;
        r = tmp;
    }
    if (t < 0) {
        t += (int64_t)phi;
    }
    return (uint64_t)t;
}

int main(void) {
    uint64_t p, q, n, phi, e, d;
    FILE *fbad, *fpub;

    srand((unsigned int)time(NULL));
    e = 0x10001ULL;

    do {
        p = gen_prime16();
        do {
            q = gen_prime16();
        } while (q == p);
        n = p * q;
        phi = (p - 1) * (q - 1);
    } while (gcd(e, phi) != 1 || (n >> 31) == 0);

    d = modinv(e, phi);

    fbad = fopen("unsafe.bad", "w");
    if (!fbad) return 1;
    fprintf(fbad, "-----BEGIN UNSAFE PRIVATE KEY-----\n");
    fprintf(fbad, "%lx\n", (unsigned long)n);
    fprintf(fbad, "%lx\n", (unsigned long)e);
    fprintf(fbad, "%lx\n", (unsigned long)d);
    fprintf(fbad, "-----END UNSAFE PRIVATE KEY-----\n");
    fclose(fbad);

    fpub = fopen("unsafe.pub", "w");
    if (!fpub) return 1;
    fprintf(fpub, "-----BEGIN UNSAFE PUBLIC KEY-----\n");
    fprintf(fpub, "%lx\n", (unsigned long)n);
    fprintf(fpub, "%lx\n", (unsigned long)e);
    fprintf(fpub, "-----END UNSAFE PUBLIC KEY-----\n");
    fclose(fpub);

    return 0;
}

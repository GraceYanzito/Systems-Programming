#include "4096_t.h"

uint64_t bigadd(uint64_t *in0, uint64_t *in1, uint64_t *sum) {
    size_t i;
    uint64_t carry = 0;
    uint64_t a, b, s;

    for (i = 0; i < S; i++) {
        a = in0[i];
        b = in1[i];
        s = a + b + carry;
        if (s < a || (carry && s == a)) {
            carry = 1;
        } else {
            carry = 0;
        }
        sum[i] = s;
    }
    return carry;
}

uint64_t bigsub(uint64_t *min, uint64_t *sub, uint64_t *dif) {
    size_t i;
    uint64_t borrow = 0;
    uint64_t a, b, d;

    for (i = 0; i < S; i++) {
        a = min[i];
        b = sub[i];
        d = a - b - borrow;
        if (a < b || (borrow && a == b)) {
            borrow = 1;
        } else {
            borrow = 0;
        }
        dif[i] = d;
    }
    return borrow;
}

uint64_t bigmul(uint64_t *in0, uint64_t *in1, uint64_t *out) {
    size_t i, j;
    uint64_t wrk[S * 2 + 1];
    uint32_t *al0 = (uint32_t *)in0;
    uint32_t *al1 = (uint32_t *)in1;
    uint32_t *alw = (uint32_t *)wrk;
    uint64_t prod, carry, tmp;

    memset(wrk, 0, sizeof(wrk));

    for (i = 0; i < S; i++) {
        carry = 0;
        for (j = 0; j < S; j++) {
            tmp = (uint64_t)al0[i] * (uint64_t)al1[j];
            prod = tmp + (uint64_t)alw[i + j] + carry;
            alw[i + j] = (uint32_t)(prod & 0xFFFFFFFFULL);
            carry = prod >> 32;
        }
        alw[i + S] += (uint32_t)carry;
    }

    memcpy(out, wrk, BYTES);
    return 0;
}

static int bigcmp(uint64_t *a, uint64_t *b) {
    size_t i = S;
    while (i > 0) {
        i--;
        if (a[i] > b[i]) return 1;
        if (a[i] < b[i]) return -1;
    }
    return 0;
}

static void bigshl1(uint64_t *n) {
    size_t i;
    uint64_t carry = 0, next_carry;
    for (i = 0; i < S; i++) {
        next_carry = (n[i] >> 63) & 1ULL;
        n[i] = (n[i] << 1) | carry;
        carry = next_carry;
    }
}

static int get_bit(uint64_t *n, size_t bit) {
    size_t word = bit / 64;
    size_t offset = bit % 64;
    return (int)((n[word] >> offset) & 1ULL);
}

static void set_bit(uint64_t *n, size_t bit) {
    size_t word = bit / 64;
    size_t offset = bit % 64;
    n[word] |= (1ULL << offset);
}

uint64_t bigdiv(uint64_t *num, uint64_t *den, uint64_t *quo, uint64_t *rem) {
    size_t i;
    uint64_t zero[S];

    memset(zero, 0, BYTES);
    memset(quo, 0, BYTES);
    memset(rem, 0, BYTES);

    if (bigcmp(den, zero) == 0) {
        return 1;
    }

    for (i = 4096; i > 0; i--) {
        size_t bit = i - 1;
        bigshl1(rem);
        rem[0] |= (uint64_t)get_bit(num, bit);

        if (bigcmp(rem, den) >= 0) {
            bigsub(rem, den, rem);
            set_bit(quo, bit);
        }
    }

    return 0;
}

uint64_t bigquo(uint64_t *num, uint64_t *den, uint64_t *quo) {
    uint64_t rem[S];
    bigdiv(num, den, quo, rem);
    return 0;
}

uint64_t bigrem(uint64_t *num, uint64_t *den, uint64_t *rem) {
    uint64_t quo[S];
    bigdiv(num, den, quo, rem);
    return 0;
}

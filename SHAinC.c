#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define choose(x, y, z)  (((x) & (y)) ^ (~(x) & (z)))
#define major(x, y, z) (((x) & (y)) ^ ((x) & (z)) ^ ((y) & (z)))

#define rotor(x, n)  (((x) >> (n)) | ((x) << (32 - (n))))
#define right(x, n)  ((x) >> (n))

#define extend_1(x)     (rotor(x, 7) ^ rotor(x, 18) ^ right(x, 3))
#define extend_2(x)     (rotor(x, 17) ^ rotor(x, 19) ^ right(x, 10))
#define compress_1(x)   (rotor(x, 2) ^ rotor(x, 13) ^ right(x, 22))
#define compress_2(x)   (rotor(x, 6) ^ rotor(x, 11) ^ rotor(x, 25))

static const uint32_t k[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2
};

void trans_block(uint32_t *h_state, const uint8_t *data) {
        uint32_t W[64];
        uint32_t a, b, c, d, e, f, g, h, h_var;
        int i;

        for (i = 0; i < 16; i ++) {
                W[i] =  ((uint32_t) data[i * 4] << 24) |
                        ((uint32_t) data[i * 4 + 1] << 16) |
                        ((uint32_t) data[i * 4 + 2] << 8) |
                        ((uint32_t) data[i * 4 +3]);
        }

        for (i = 16; i < 64; i++) {
                W[i] = extend_2(W[i - 2]) + W[i - 7] + extend_1(W[i - 15]) + W[i - 16];
        }

        a = h_state[0]; b = h_state[1]; c = h_state[2]; d = h_state[3]; e = h_state[4]; f = h_state[5]; g = h_state[6]; h_var = h_state[7];

        for (i = 0; i < 64; i++) {
                uint32_t t1 = h_var + compress_2(e) + choose(e, f, g) + k[i] + W[i];
                uint32_t t2 = compress_1(a) + major(a, b, c);
                h_var = g; g = f; f = e; e = d + t1; d = c; c = b; b = a; a = t1 + t2;
        }

        h_state[0] += a;
        h_state[1] += b;
        h_state[2] += c;
        h_state[3] += d;
        h_state[4] += e;
        h_state[5] += f;
        h_state[6] += g;
        h_state[7] += h_var;

}

int main(int argc, char *argv[]) {
        FILE *file;
        uint8_t buffer[64];
        uint64_t total_bytes = 0;
        size_t bytes_read = 0;
        uint64_t total_bits;
        int i;

        uint32_t h[8] = {
                0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a, 0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
        };

        if (argc < 2) {
                fprintf(stderr, "Usage: %s <filename>|n", argv[0]);
                return 1;
        }

        file = fopen(argv[1], "rb");
        if (!file) {
                fprintf(stderr, "Error. Cannot opern file %s\n", argv[1]);
                return 1;

        while ((bytes_read = fread(buffer, 1, 64, file)) == 64) {
                total_bytes += 64;
                trans_block(h, buffer);
        }

        total_bytes += bytes_read;
        fclose(file);

        buffer[bytes_read] = 0x80;
        bytes_read++;

        if(bytes_read > 56) {
                while (bytes_read < 64) {
                        buffer[bytes_read++] = 0x00;
                }
                trans_block(h, buffer);
                bytes_read = 0;
        }

        while (bytes_read < 56) {
                buffer[bytes_read++] = 0x00;
        }

        total_bits = total_bytes * 8;

        for (i = 0; i < 8; i++) {
                buffer[56 + i] = (uint8_t)(total_bits >> (56 - (i * 8)));
        }

        trans_block(h, buffer);
        printf("%08x%08x%08x%08x%08x%08x%08x%08x  %s\n", h[0], h[1], h[2], h[3], h[4], h[5], h[6], h[7], argv[1]);

        return 0;
}
#ifndef SHA256_H
#define SHA256_H

#include <stddef.h>
#include <stdint.h>

void sha256_bytes(const uint8_t *data, size_t len, uint32_t out_h[8]);
void sha256_hex(const uint8_t *data, size_t len, char out_hex[65]);

#endif

#ifndef RSA_H
#define RSA_H

#include <stdint.h>

uint32_t rsa_sign_u32(uint32_t msg_word, const char *priv_key_path);
uint32_t rsa_verify_u32(uint32_t sig_word, const char *pub_key_path);

#endif

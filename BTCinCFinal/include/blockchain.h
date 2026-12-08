#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <stdint.h>
#include <time.h>
#include "list_t.h"

#define HASH_HEX_LEN 65
#define DIFFICULTY 2 // Very low PoW (2 leading hex zeros) for GitHub Actions

typedef struct {
    uint32_t index;
    time_t timestamp;
    char prev_hash[HASH_HEX_LEN];
    char merkle_root[HASH_HEX_LEN];
    uint32_t nonce;
    uint32_t miner_sig;
    char hash[HASH_HEX_LEN];
} block_t;

void compute_merkle_root(list_t tx_list, char out_root[HASH_HEX_LEN]);
void compute_block_hash(const block_t *block, char out_hash[HASH_HEX_LEN]);
void mine_block(block_t *block, const char *priv_key_path);
int verify_chain(list_t chain, const char *pub_key_path);
list_t load_chain(const char *filepath);
void save_chain(const char *filepath, list_t chain);

#endif

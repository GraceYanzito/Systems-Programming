
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "blockchain.h"
#include "heap_t.h"
#include "sha256.h"
#include "rsa.h"

static bool hash_gt(void *a, void *b) {
    return strcmp((const char *)a, (const char *)b) > 0;
}

void compute_merkle_root(list_t tx_list, char out_root[HASH_HEX_LEN]) {
    size_t n = list_size(tx_list);
    if (n == 0) {
        sha256_hex((const uint8_t *)"EMPTY", 5, out_root);
        return;
    }

    heap_t h = heap(HASH_HEX_LEN, hash_gt);
    for (size_t i = 0; i < n; i++) {
        const char *tx = (const char *)list_get(tx_list, i);
        char tx_hash[HASH_HEX_LEN];
        sha256_hex((const uint8_t *)tx, strlen(tx), tx_hash);
        insert(&h, tx_hash);
    }

    while (h.num_eles > 1) {
        char *left = (char *)maxpop(&h);
        char *right = (char *)maxpop(&h);
        char combined[HASH_HEX_LEN * 2];
        char parent_hash[HASH_HEX_LEN];

        snprintf(combined, sizeof(combined), "%s%s", left, right);
        sha256_hex((const uint8_t *)combined, strlen(combined), parent_hash);
        insert(&h, parent_hash);

        free(left);
        free(right);
    }

    char *root = (char *)maxpop(&h);
    strcpy(out_root, root);
    free(root);
    free(h.eles);
}

void compute_block_hash(const block_t *block, char out_hash[HASH_HEX_LEN]) {
    char payload[512];
    snprintf(payload, sizeof(payload), "%u|%ld|%s|%s|%u|%u",
             block->index,
             (long)block->timestamp,
             block->prev_hash,
             block->merkle_root,
             block->nonce,
             block->miner_sig);
    sha256_hex((const uint8_t *)payload, strlen(payload), out_hash);
}

void mine_block(block_t *block, const char *priv_key_path) {
    uint32_t root_prefix = 0;
    sscanf(block->merkle_root, "%8x", &root_prefix);
    block->miner_sig = rsa_sign_u32(root_prefix, priv_key_path);

    char target[DIFFICULTY + 1];
    memset(target, '0', DIFFICULTY);
    target[DIFFICULTY] = '\0';

    block->nonce = 0;
    do {
        block->nonce++;
        compute_block_hash(block, block->hash);
    } while (strncmp(block->hash, target, DIFFICULTY) != 0);
}

int verify_chain(list_t chain, const char *pub_key_path) {
    size_t len = list_size(chain);
    for (size_t i = 0; i < len; i++) {
        block_t *curr = (block_t *)list_get(chain, i);
        char check_hash[HASH_HEX_LEN];
        compute_block_hash(curr, check_hash);

        if (strcmp(curr->hash, check_hash) != 0) {
            return 0;
        }
        if (i > 0) {
            block_t *prev = (block_t *)list_get(chain, i - 1);
            if (strcmp(curr->prev_hash, prev->hash) != 0) {
                return 0;
            }
        }
        uint32_t root_prefix = 0;
        sscanf(curr->merkle_root, "%8x", &root_prefix);
        if (rsa_verify_u32(curr->miner_sig, pub_key_path) != root_prefix) {
            return 0;
        }
    }
    return 1;
}

list_t load_chain(const char *filepath) {
    list_t chain = list_create();
    FILE *fp = fopen(filepath, "rb");
    if (!fp) {
        block_t *genesis = malloc(sizeof(block_t));
        genesis->index = 0;
        genesis->timestamp = time(NULL);
        memset(genesis->prev_hash, '0', 64);
        genesis->prev_hash[64] = '\0';

        list_t txs = list_create();
        txs = list_append(txs, "Genesis Coinbase: 50 BTC");
        compute_merkle_root(txs, genesis->merkle_root);
        list_destroy(txs);

        mine_block(genesis, "keys/unsafe.bad");
        chain = list_append(chain, genesis);
        return chain;
    }

    block_t temp;
    while (fread(&temp, sizeof(block_t), 1, fp) == 1) {
        block_t *b = malloc(sizeof(block_t));
        memcpy(b, &temp, sizeof(block_t));
        chain = list_append(chain, b);
    }
    fclose(fp);
    return chain;
}

void save_chain(const char *filepath, list_t chain) {
    FILE *fp = fopen(filepath, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }
    size_t len = list_size(chain);
    for (size_t i = 0; i < len; i++) {
        block_t *b = (block_t *)list_get(chain, i);
        fwrite(b, sizeof(block_t), 1, fp);
    }
    fclose(fp);
}

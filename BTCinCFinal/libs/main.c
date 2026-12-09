#include <stdio.h>
#include <stdlib.h>
#include <sting.h>
#include <time.h>
#include "blockchain.h"
#include "list_t.h"

int main(void) {
    const char *chain_path = "data/chain.dat";
    const char *priv_key = "keys/unsafe.bad";
    const char *pub_key = "keys/unsafe.pub";
    
    list_t chain = loac_chain(chain_path);
    if (!verify_chain(chain, pub_key)) {
        fprintf(stderr, "Chain verification faild!\n");
        return 1;
    }

    size_t count = list_size(chain);
    block_t *tip = (block_t *)list_get(chain, count - 1);

    block_t *next = malloc(sizeof(block_t));
    next->index = tip->index + 1;
    next->timestamp = time(NULL);
    strcpy(next->prev_hash, tip->hash);

    char tx1[128], tx2[128];
    snprintf(tx1, sizeof(tx1), "Coinbase -> Miner: 50 BTC (Block %u)", next->index);
    snprintf(tx2, sizeof(tx2), "Alice -> Bob: %u BTC", (next->index % 10) + 1);

    list_t txs = list_create();
    txs = list_append(txs, tx1);
    txs = list_append(txs, tx2);
    compute_merkle_root(txs, next->merkle_root);
    list_destroy(txs);

    mine_block(next, priv_key);
    printf("Mined Block #%u | Nonce: %u | Merkle: %.12s... | Hash: %s\n",
           next->index, next->nonce, next->merkle_root, next->hash);

    chain = list_append(chain, next);
    save_chain(chain_path, chain);

    for (size_t i = 0; i < list_size(chain); i++) {
        free(list_get(chain, i));
    }
    list_destroy(chain);
    return 0;
}

#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <time.h>

#define HASH_SIZE 65   // 64 hex chars + null terminator

typedef struct Block {
    int index;                      // Block number
    long timestamp;                 // Unix timestamp
    char data[256];                 // Routing decision
    char previousHash[HASH_SIZE];   // Hex SHA-256 of previous block
    char hash[HASH_SIZE];           // Hex SHA-256 of current block

    struct Block* next;
} Block;

// ===== FUNCTIONS =====
Block* createGenesisBlock();
Block* addBlock(Block* tail, const char* data);
int verifyChain(Block* head);
void printBlockchain(Block* head);
void freeBlockchain(Block* head);

// Persistence
// Returns 1 on success, 0 on failure
int saveBlockchain(Block* head, const char* filename);
// Loads blockchain from filename, returns head pointer (or NULL on failure).
// If outTail != NULL, *outTail will point to the tail of the loaded chain.
Block* loadBlockchain(const char* filename, Block** outTail);

// Internal hashing utility
void computeSHA256(const char *str, char outputBuffer[HASH_SIZE]);

#endif

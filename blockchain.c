#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "blockchain.h"
#include "sha256.h"   // <-- required

// Convert bytes to hex character string
static void bytesToHex(const BYTE *bytes, char *hex, size_t len) {
    for (size_t i = 0; i < len; i++) {
        sprintf(hex + (i * 2), "%02x", bytes[i]);
    }
    hex[len * 2] = '\0';
}

// Compute hex SHA-256 from input string
void computeSHA256(const char *str, char outputBuffer[HASH_SIZE]) {
    BYTE hash[SHA256_BLOCK_SIZE];
    SHA256_CTX ctx;

    sha256_init(&ctx);
    sha256_update(&ctx, (BYTE*)str, strlen(str));
    sha256_final(&ctx, hash);

    // Convert 32 bytes → 64 hex chars
    bytesToHex(hash, outputBuffer, SHA256_BLOCK_SIZE);
}

// Compute block hash based on all block attributes
static void calculateBlockHash(Block *block) {
    char input[1024];
    // Note: previousHash is included to chain blocks
    snprintf(input, sizeof(input),
             "%d%ld%s%s",
             block->index,
             block->timestamp,
             block->data,
             block->previousHash);

    computeSHA256(input, block->hash);
}

// Create the genesis (first) block
Block* createGenesisBlock() {
    Block* block = (Block*)malloc(sizeof(Block));
    if (!block) return NULL;
    block->index = 0;
    block->timestamp = time(NULL);
    strncpy(block->data, "Genesis Block - RouteChain Ledger", sizeof(block->data)-1);
    block->data[sizeof(block->data)-1] = '\0';
    strcpy(block->previousHash, "0");
    block->next = NULL;

    calculateBlockHash(block);
    return block;
}

// Add a new block to the chain (tail is existing last block)
// Returns pointer to the new tail (the added block)
Block* addBlock(Block* tail, const char* data) {
    if (tail == NULL) {
        // Ideally caller should ensure chain exists
        return NULL;
    }

    Block* newBlock = (Block*)malloc(sizeof(Block));
    if (!newBlock) return NULL;

    newBlock->index = tail->index + 1;
    newBlock->timestamp = time(NULL);

    strncpy(newBlock->data, data, sizeof(newBlock->data)-1);
    newBlock->data[sizeof(newBlock->data)-1] = '\0';

    strcpy(newBlock->previousHash, tail->hash);
    newBlock->next = NULL;

    calculateBlockHash(newBlock);

    tail->next = newBlock;

    printf("✔ Block #%d added to ledger.\n", newBlock->index);
    return newBlock;
}

// Verify entire blockchain integrity
int verifyChain(Block* head) {
    Block *curr = head;

    while (curr != NULL && curr->next != NULL) {
        char recalculatedHash[HASH_SIZE];
        char input[1024];

        // Recalculate current block hash
        snprintf(input, sizeof(input),
                 "%d%ld%s%s",
                 curr->index, curr->timestamp,
                 curr->data, curr->previousHash);

        computeSHA256(input, recalculatedHash);

        // Compare with stored hash
        if (strcmp(curr->hash, recalculatedHash) != 0) {
            printf("❌ Hash mismatch in block %d\n", curr->index);
            return 0;
        }

        // Check link to next block
        if (strcmp(curr->next->previousHash, curr->hash) != 0) {
            printf("❌ Chain broken between block %d and %d\n",
                   curr->index, curr->next->index);
            return 0;
        }

        curr = curr->next;
    }

    printf("✅ Blockchain integrity verified.\n");
    return 1;
}

// Print the blockchain
void printBlockchain(Block* head) {
    printf("\n======= ROUTECHAIN LEDGER =======\n");

    Block *curr = head;
    while (curr != NULL) {
        printf("\nBlock #%d\n", curr->index);
        printf("Timestamp : %s", ctime(&curr->timestamp));
        printf("Data      : %s\n", curr->data);
        printf("PrevHash  : %.12s...\n", curr->previousHash);
        printf("Hash      : %.12s...\n", curr->hash);
        printf("----------------------------------\n");

        curr = curr->next;
    }
}

// Free memory of blockchain
void freeBlockchain(Block* head) {
    Block* curr = head;
    while (curr != NULL) {
        Block* next = curr->next;
        free(curr);
        curr = next;
    }
}

// --------------------- Persistence Functions ---------------------

// Save blockchain to text file. Format per line:
// index|timestamp|previousHash|hash|data\n
int saveBlockchain(Block* head, const char* filename) {
    if (!head || !filename) return 0;

    FILE* f = fopen(filename, "w");
    if (!f) {
        perror("fopen");
        return 0;
    }

    Block* curr = head;
    while (curr != NULL) {
        // Replace any newline in data (just in case) with space
        char safeData[256];
        strncpy(safeData, curr->data, sizeof(safeData)-1);
        safeData[sizeof(safeData)-1] = '\0';
        for (char *p = safeData; *p; ++p) if (*p == '\n') *p = ' ';

        fprintf(f, "%d|%ld|%s|%s|%s\n",
                curr->index,
                curr->timestamp,
                curr->previousHash,
                curr->hash,
                safeData);

        curr = curr->next;
    }

    fclose(f);
    return 1;
}

// Load blockchain from file and rebuild linked list.
// Returns head pointer (or NULL). If outTail != NULL, sets *outTail to last block.
Block* loadBlockchain(const char* filename, Block** outTail) {
    if (!filename) return NULL;

    FILE* f = fopen(filename, "r");
    if (!f) {
        // File not found — caller can create genesis block
        return NULL;
    }

    char line[1024];
    Block* head = NULL;
    Block* tail = NULL;
    int lineNo = 0;
    int corrupted = 0;

    while (fgets(line, sizeof(line), f)) {
        lineNo++;
        // Strip newline
        line[strcspn(line, "\r\n")] = '\0';

        // Tokenize: index|timestamp|previousHash|hash|data
        char *token;
        token = strtok(line, "|");
        if (!token) { printf("Malformed line %d\n", lineNo); corrupted = 1; break; }
        int index = atoi(token);

        token = strtok(NULL, "|");
        if (!token) { printf("Malformed line %d\n", lineNo); corrupted = 1; break; }
        long timestamp = strtol(token, NULL, 10);

        token = strtok(NULL, "|");
        if (!token) { printf("Malformed line %d\n", lineNo); corrupted = 1; break; }
        char previousHash[HASH_SIZE];
        strncpy(previousHash, token, HASH_SIZE-1);
        previousHash[HASH_SIZE-1] = '\0';

        token = strtok(NULL, "|");
        if (!token) { printf("Malformed line %d\n", lineNo); corrupted = 1; break; }
        char storedHash[HASH_SIZE];
        strncpy(storedHash, token, HASH_SIZE-1);
        storedHash[HASH_SIZE-1] = '\0';

        token = strtok(NULL, ""); // rest of line is data
        char data[256] = "";
        if (token) {
            strncpy(data, token, sizeof(data)-1);
            data[sizeof(data)-1] = '\0';
        }

        // Create block object and attach
        Block* blk = (Block*)malloc(sizeof(Block));
        if (!blk) { perror("malloc"); corrupted = 1; break; }

        blk->index = index;
        blk->timestamp = timestamp;
        strncpy(blk->data, data, sizeof(blk->data)-1);
        blk->data[sizeof(blk->data)-1] = '\0';
        strncpy(blk->previousHash, previousHash, HASH_SIZE-1);
        blk->previousHash[HASH_SIZE-1] = '\0';
        strncpy(blk->hash, storedHash, HASH_SIZE-1);
        blk->hash[HASH_SIZE-1] = '\0';
        blk->next = NULL;

        // If first block, set head
        if (head == NULL) {
            head = blk;
            tail = blk;
        } else {
            // Link
            tail->next = blk;
            tail = blk;
        }
    }

    fclose(f);

    if (head == NULL) return NULL;

    // Verify chain integrity (recompute hashes and compare)
    Block* curr = head;
    while (curr != NULL) {
        // Recalculate hash for current block
        char input[1024];
        snprintf(input, sizeof(input), "%d%ld%s%s",
                 curr->index, curr->timestamp, curr->data, curr->previousHash);

        char recalculatedHash[HASH_SIZE];
        computeSHA256(input, recalculatedHash);

        if (strcmp(recalculatedHash, curr->hash) != 0) {
            printf("❌ Block %d failed hash verification (file may be tampered)\n", curr->index);
            corrupted = 1;
            // we continue to build chain but report corruption
        }

        // Verify chaining: next->previousHash must equal current hash
        if (curr->next != NULL) {
            if (strcmp(curr->next->previousHash, curr->hash) != 0) {
                printf("❌ Chain link mismatch between block %d and %d\n", curr->index, curr->next->index);
                corrupted = 1;
            }
        }
        curr = curr->next;
    }

    if (outTail) *outTail = tail;

    if (corrupted) {
        printf("Ledger loaded but integrity issues were found. See messages above.\n");
    } else {
        printf("Ledger loaded successfully. Blocks: %d\n", tail->index + 1);
    }

    return head;
}

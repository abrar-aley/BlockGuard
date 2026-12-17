
#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "Block.h"

struct Blockchain
{
    BlockNode* head;
    BlockNode* tail;
    int totalBlocks;
};

// Initialize an empty blockchain
void initializeBlockchain(Blockchain& chain);

// Create the first (genesis) block
void createGenesisBlock(Blockchain& chain);

// Add a new block to the blockchain
void addBlock(Blockchain& chain, BlockNode* newBlock);

// Display the entire blockchain
void displayBlockchain(Blockchain& chain);

// Find a block using its block number
BlockNode* findBlock(Blockchain& chain, int blockNumber);

// Count all transactions in the blockchain
int countBlockchainTransactions(Blockchain& chain);

// Release all blockchain memory
void freeBlockchain(Blockchain& chain);

#endif

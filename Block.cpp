
#include <iostream>
#include <cstring>
#include "BlockGuard.h"

using namespace std;

// Create a new block
BlockNode* createBlock(
    int blockNumber,
    const char previousHash[])
{
    BlockNode* newBlock = new BlockNode;

    newBlock->blockNumber = blockNumber;

    strcpy(newBlock->previousHash, previousHash);

    // Initially, the block has no calculated hash
    strcpy(newBlock->currentHash, "PENDING");

    // Initialize transaction linked list
    newBlock->transactionsHead = nullptr;
    newBlock->transactionsTail = nullptr;

    newBlock->next = nullptr;

    return newBlock;
}

// Add a transaction to a block
void addTransactionToBlock(
    BlockNode* block,
    const char id[],
    const char sender[],
    const char receiver[],
    double amount)
{
    if (block == nullptr)
    {
        cout << "\nInvalid block.\n";
        return;
    }

    addTransaction(
        block->transactionsHead,
        block->transactionsTail,
        id,
        sender,
        receiver,
        amount
    );
}

// Display one block
void displayBlock(BlockNode* block)
{
    if (block == nullptr)
    {
        return;
    }

    cout << "\n========== BLOCK "
         << block->blockNumber << " ==========\n";

    cout << "Previous Hash : "
         << block->previousHash << endl;

    cout << "Current Hash  : "
         << block->currentHash << endl;

    cout << "\nTransactions:\n";

    displayTransactions(block->transactionsHead);

    cout << "==================================\n";
}

// Count transactions inside a block
int countBlockTransactions(BlockNode* block)
{
    if (block == nullptr)
    {
        return 0;
    }

    return countTransactions(block->transactionsHead);
}

// Free block memory
void freeBlock(BlockNode* block)
{
    if (block == nullptr)
    {
        return;
    }

    freeTransactions(
        block->transactionsHead,
        block->transactionsTail
    );

    delete block;
}

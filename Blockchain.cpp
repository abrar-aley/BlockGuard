
#include <iostream>
#include "BlockGuard.h"

using namespace std;

// Initialize an empty blockchain
void initializeBlockchain(Blockchain& chain)
{
    chain.head = nullptr;
    chain.tail = nullptr;
    chain.totalBlocks = 0;
}

// Create the first (genesis) block
void createGenesisBlock(Blockchain& chain)
{
    if (chain.head != nullptr)
    {
        cout << "\nGenesis block already exists.\n";
        return;
    }

    BlockNode* genesis = createBlock(0, "0");

    chain.head = genesis;
    chain.tail = genesis;
    chain.totalBlocks = 1;

    cout << "\nGenesis block created successfully!\n";
}

// Add a new block to the blockchain
void addBlock(Blockchain& chain, BlockNode* newBlock)
{
    if (newBlock == nullptr)
    {
        cout << "\nInvalid block.\n";
        return;
    }

    if (chain.head == nullptr)
    {
        cout << "\nCreate the genesis block first.\n";
        freeBlock(newBlock);
        return;
    }

    chain.tail->next = newBlock;
    chain.tail = newBlock;

    chain.totalBlocks++;

    cout << "\nBlock added successfully!\n";
}

// Display the entire blockchain
void displayBlockchain(Blockchain& chain)
{
    if (chain.head == nullptr)
    {
        cout << "\nBlockchain is empty.\n";
        return;
    }

    BlockNode* current = chain.head;

    cout << "\n========== BLOCKCHAIN ==========\n";

    while (current != nullptr)
    {
        displayBlock(current);
        current = current->next;
    }

    cout << "\nTotal Blocks: " << chain.totalBlocks << endl;
}

// Find a block using its block number
BlockNode* findBlock(Blockchain& chain, int blockNumber)
{
    BlockNode* current = chain.head;

    while (current != nullptr)
    {
        if (current->blockNumber == blockNumber)
        {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// Count all transactions in the blockchain
int countBlockchainTransactions(Blockchain& chain)
{
    int total = 0;

    BlockNode* current = chain.head;

    while (current != nullptr)
    {
        total += countBlockTransactions(current);
        current = current->next;
    }

    return total;
}

// Release all blockchain memory
void freeBlockchain(Blockchain& chain)
{
    BlockNode* current = chain.head;

    while (current != nullptr)
    {
        BlockNode* temp = current;
        current = current->next;

        freeBlock(temp);
    }

    chain.head = nullptr;
    chain.tail = nullptr;
    chain.totalBlocks = 0;
}

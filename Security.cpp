
#include <iostream>
#include <cstring>
#include <cstdio>
#include "BlockGuard.h"

using namespace std;

// FNV-1a 64-bit constants
const unsigned long long FNV_OFFSET = 14695981039346656037ULL;
const unsigned long long FNV_PRIME = 1099511628211ULL;

// Process text one character at a time
void updateHash(
    unsigned long long& hash,
    const char text[])
{
    for (int i = 0; text[i] != '\0'; i++)
    {
        hash ^= (unsigned char)text[i];
        hash *= FNV_PRIME;
    }
}

// Calculate the hash of a transaction
void calculateTransactionHash(
    TransactionNode* transaction,
    unsigned long long& hash)
{
    hash = FNV_OFFSET;

    if (transaction == nullptr)
    {
        return;
    }

    char amountText[50];

    snprintf(amountText, sizeof(amountText), "%.17g",
             transaction->amount);

    updateHash(hash, transaction->transactionID);
    updateHash(hash, transaction->sender);
    updateHash(hash, transaction->receiver);
    updateHash(hash, amountText);
}

// Calculate the hash of an entire block
void calculateBlockHash(
    BlockNode* block,
    char result[])
{
    if (block == nullptr)
    {
        strcpy(result, "INVALID");
        return;
    }

    unsigned long long hash = FNV_OFFSET;

    // Include block number
    char numberText[20];

    snprintf(numberText, sizeof(numberText), "%d",
             block->blockNumber);

    updateHash(hash, numberText);

    // Include previous block hash
    updateHash(hash, block->previousHash);

    // Include all transactions
    TransactionNode* current = block->transactionsHead;

    while (current != nullptr)
    {
        updateHash(hash, current->transactionID);
        updateHash(hash, current->sender);
        updateHash(hash, current->receiver);

        char amountText[50];

        snprintf(amountText, sizeof(amountText), "%.17g",
                 current->amount);

        updateHash(hash, amountText);

        current = current->next;
    }

    // Convert hash into a 16-character hexadecimal string
    snprintf(result, 65, "%016llX", hash);
}

// Verify the integrity of an individual block
bool verifyBlock(BlockNode* block)
{
    if (block == nullptr)
    {
        return false;
    }

    char calculatedHash[65];

    calculateBlockHash(block, calculatedHash);

    return strcmp(block->currentHash, calculatedHash) == 0;
}

// Verify the integrity of the entire blockchain
bool verifyBlockchain(Blockchain& chain)
{
    if (chain.head == nullptr)
    {
        return false;
    }

    if (strcmp(chain.head->previousHash, "0") != 0)
    {
        return false;
    }

    BlockNode* current = chain.head;

    while (current != nullptr)
    {
        // Verify current block's hash
        if (!verifyBlock(current))
        {
            return false;
        }

        // Verify connection with the next block
        if (current->next != nullptr)
        {
            if (strcmp(current->next->previousHash,
                       current->currentHash) != 0)
            {
                return false;
            }
        }

        current = current->next;
    }

    return true;
}

// Simulate modification of a transaction
bool modifyTransaction(
    Blockchain& chain,
    const char id[],
    double newAmount)
{
    BlockNode* currentBlock = chain.head;

    while (currentBlock != nullptr)
    {
        TransactionNode* transaction =
            findTransaction(currentBlock->transactionsHead, id);

        if (transaction != nullptr)
        {
            transaction->amount = newAmount;

            cout << "\nTransaction modified successfully!\n";
            cout << "Stored block hash has NOT been updated.\n";

            return true;
        }

        currentBlock = currentBlock->next;
    }

    cout << "\nTransaction not found in blockchain.\n";

    return false;
}

// Display the security report
void displaySecurityReport(Blockchain& chain)
{
    cout << "\n========== SECURITY REPORT ==========\n";

    cout << "Total Blocks       : "
         << chain.totalBlocks << endl;

    cout << "Total Transactions : "
         << countBlockchainTransactions(chain) << endl;

    if (verifyBlockchain(chain))
    {
        cout << "Blockchain Status  : INTACT\n";
        cout << "Security Result    : No tampering detected\n";
    }
    else
    {
        cout << "Blockchain Status  : COMPROMISED\n";
        cout << "Security Result    : Tampering detected or chain invalid\n";
    }

    cout << "=====================================\n";
}


#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include "BlockGuard.h"

using namespace std;

bool saveBlockchain(Blockchain& chain, const char filename[])
{
    ofstream file(filename);

    if (!file)
    {
        cout << "\nUnable to open file for saving.\n";
        return false;
    }

    BlockNode* currentBlock = chain.head;

    while (currentBlock != nullptr)
    {
        file << currentBlock->blockNumber << '\n';
        file << currentBlock->previousHash << '\n';
        file << currentBlock->currentHash << '\n';

        TransactionNode* currentTransaction =
            currentBlock->transactionsHead;

        while (currentTransaction != nullptr)
        {
            file << currentTransaction->transactionID << '\n';
            file << currentTransaction->sender << '\n';
            file << currentTransaction->receiver << '\n';
            file << currentTransaction->amount << '\n';

            currentTransaction = currentTransaction->next;
        }

        file << "END_BLOCK\n";
        currentBlock = currentBlock->next;
    }

    file << "END_CHAIN\n";
    file.close();

    cout << "\nBlockchain saved successfully!\n";
    return true;
}

bool loadBlockchain(Blockchain& chain, const char filename[])
{
    ifstream file(filename);

    if (!file)
    {
        cout << "\nUnable to open file for loading.\n";
        return false;
    }

    Blockchain loadedChain;
    initializeBlockchain(loadedChain);

    char marker[65];
    char previousHash[65];
    char currentHash[65];

    bool chainEnded = false;
    bool firstBlock = true;

    while (file >> marker)
    {
        if (strcmp(marker, "END_CHAIN") == 0)
        {
            chainEnded = true;
            break;
        }

        char* endPointer;
        long number = strtol(marker, &endPointer, 10);

        if (*endPointer != '\0' || number < 0 || number > 2147483647)
        {
            cout << "\nInvalid block number in file.\n";
            freeBlockchain(loadedChain);
            return false;
        }

        int blockNumber = static_cast<int>(number);

        file.ignore(1000, '\n');

        if (!file.getline(previousHash, 65) ||
            !file.getline(currentHash, 65))
        {
            cout << "\nInvalid block data.\n";
            freeBlockchain(loadedChain);
            return false;
        }

        if (firstBlock && (blockNumber != 0 ||
                           strcmp(previousHash, "0") != 0))
        {
            cout << "\nInvalid genesis block.\n";
            freeBlockchain(loadedChain);
            return false;
        }

        if (!firstBlock && blockNumber != loadedChain.totalBlocks)
        {
            cout << "\nInvalid block sequence.\n";
            freeBlockchain(loadedChain);
            return false;
        }

        BlockNode* newBlock = createBlock(blockNumber, previousHash);
        strcpy(newBlock->currentHash, currentHash);

        char id[20];
        char sender[50];
        char receiver[50];
        double amount;

        bool blockEnded = false;

        while (file.getline(id, 20))
        {
            if (strcmp(id, "END_BLOCK") == 0)
            {
                blockEnded = true;
                break;
            }

            if (!file.getline(sender, 50) ||
                !file.getline(receiver, 50) ||
                !(file >> amount))
            {
                freeBlock(newBlock);
                freeBlockchain(loadedChain);

                cout << "\nInvalid transaction data.\n";
                return false;
            }

            file.ignore(1000, '\n');

            if (amount <= 0)
            {
                freeBlock(newBlock);
                freeBlockchain(loadedChain);

                cout << "\nInvalid transaction amount.\n";
                return false;
            }

            addTransactionToBlock(
                newBlock, id, sender, receiver, amount
            );
        }

        if (!blockEnded)
        {
            freeBlock(newBlock);
            freeBlockchain(loadedChain);

            cout << "\nIncomplete block data.\n";
            return false;
        }

        if (firstBlock)
        {
            loadedChain.head = newBlock;
            loadedChain.tail = newBlock;
            loadedChain.totalBlocks = 1;
            firstBlock = false;
        }
        else
        {
            addBlock(loadedChain, newBlock);
        }
    }

    if (!chainEnded || firstBlock)
    {
        freeBlockchain(loadedChain);

        cout << "\nIncomplete or invalid blockchain file.\n";
        return false;
    }

    file >> ws;

    if (!file.eof())
    {
        freeBlockchain(loadedChain);

        cout << "\nUnexpected data after END_CHAIN.\n";
        return false;
    }

    file.close();

    freeBlockchain(chain);
    chain = loadedChain;

    cout << "\nBlockchain loaded successfully!\n";
    return true;
}

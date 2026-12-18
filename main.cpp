
#include <iostream>
#include <iomanip>
#include <limits>
#include "BlockGuard.h"

using namespace std;

// Display main menu
void displayMenu()
{
    cout << "\n========== BLOCKGUARD ==========\n";
    cout << "1.  Create Transaction\n";
    cout << "2.  View Pending Transactions\n";
    cout << "3.  Create New Block\n";
    cout << "4.  Display Blockchain\n";
    cout << "5.  Search Transaction\n";
    cout << "6.  Verify Blockchain Integrity\n";
    cout << "7.  Simulate Blockchain Attack\n";
    cout << "8.  View Security Report\n";
    cout << "9.  Display Hash Table\n";
    cout << "10. Save Blockchain\n";
    cout << "11. Load Blockchain\n";
    cout << "12. Delete Transaction from Hash Table\n";
    cout << "0.  Exit\n";
    cout << "================================\n";
    cout << "Enter your choice: ";
}

// Rebuild hash table from committed blockchain transactions
void rebuildHashTable(HashTable& table, Blockchain& chain)
{
    freeHashTable(table);
    initializeHashTable(table);

    BlockNode* currentBlock = chain.head;

    while (currentBlock != nullptr)
    {
        TransactionNode* currentTransaction =
            currentBlock->transactionsHead;

        while (currentTransaction != nullptr)
        {
            insertTransactionHash(table, currentTransaction);
            currentTransaction = currentTransaction->next;
        }

        currentBlock = currentBlock->next;
    }
}

// Add a new transaction
void createNewTransaction(
    TransactionNode*& pendingHead,
    TransactionNode*& pendingTail,
    HashTable& table)
{
    char id[20];
    char sender[50];
    char receiver[50];
    double amount;

    cout << "\nEnter Transaction ID (max 19 characters): ";
    cin >> setw(20) >> id;

    if (findTransaction(pendingHead, id) != nullptr ||
        searchTransactionHash(table, id) != nullptr)
    {
        cout << "\nTransaction ID already exists.\n";
        return;
    }

    cout << "Enter Sender (max 49 characters): ";
    cin >> setw(50) >> sender;

    cout << "Enter Receiver (max 49 characters): ";
    cin >> setw(50) >> receiver;

    cout << "Enter Amount: ";

    if (!(cin >> amount) || amount <= 0)
    {
        cout << "\nInvalid amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    addTransaction(
        pendingHead,
        pendingTail,
        id,
        sender,
        receiver,
        amount
    );
}

// Create a new block using pending transactions
void createNewBlock(
    Blockchain& chain,
    TransactionNode*& pendingHead,
    TransactionNode*& pendingTail,
    HashTable& table)
{
    if (pendingHead == nullptr)
    {
        cout << "\nNo pending transactions available.\n";
        return;
    }

    if (chain.tail == nullptr)
    {
        cout << "\nBlockchain is not initialized.\n";
        return;
    }

    BlockNode* newBlock = createBlock(
        chain.totalBlocks,
        chain.tail->currentHash
    );

    newBlock->transactionsHead = pendingHead;
    newBlock->transactionsTail = pendingTail;

    pendingHead = nullptr;
    pendingTail = nullptr;

    calculateBlockHash(newBlock, newBlock->currentHash);

    addBlock(chain, newBlock);

    TransactionNode* current = newBlock->transactionsHead;

    while (current != nullptr)
    {
        insertTransactionHash(table, current);
        current = current->next;
    }
}

// Search for a transaction
void searchTransaction(TransactionNode* pendingHead, HashTable& table)
{
    char id[20];

    cout << "\nEnter Transaction ID to search: ";
    cin >> setw(20) >> id;

    TransactionNode* result = findTransaction(pendingHead, id);

    if (result == nullptr)
    {
        result = searchTransactionHash(table, id);
    }

    if (result == nullptr)
    {
        cout << "\nTransaction not found.\n";
        return;
    }

    cout << "\nTransaction found!\n";
    cout << "ID       : " << result->transactionID << endl;
    cout << "Sender   : " << result->sender << endl;
    cout << "Receiver : " << result->receiver << endl;
    cout << "Amount   : " << result->amount << endl;
}

// Simulate a transaction attack
void simulateAttack(Blockchain& chain)
{
    char id[20];
    double newAmount;

    cout << "\nEnter Transaction ID to modify: ";
    cin >> setw(20) >> id;

    cout << "Enter modified amount: ";

    if (!(cin >> newAmount) || newAmount <= 0)
    {
        cout << "\nInvalid amount.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    modifyTransaction(chain, id, newAmount);
}

int main()
{
    Blockchain chain;

    TransactionNode* pendingHead = nullptr;
    TransactionNode* pendingTail = nullptr;

    HashTable table;

    initializeBlockchain(chain);
    initializeHashTable(table);

    createGenesisBlock(chain);
    calculateBlockHash(chain.head, chain.head->currentHash);

    int choice;

    do
    {
        displayMenu();

        if (!(cin >> choice))
        {
            cout << "\nInvalid menu choice.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {
            case 1:
                createNewTransaction(pendingHead, pendingTail, table);
                break;

            case 2:
                displayTransactions(pendingHead);
                break;

            case 3:
                createNewBlock(chain, pendingHead, pendingTail, table);
                break;

            case 4:
                displayBlockchain(chain);
                break;

            case 5:
                searchTransaction(pendingHead, table);
                break;

            case 6:
                if (verifyBlockchain(chain))
                    cout << "\nBlockchain integrity verified!\n";
                else
                    cout << "\nWARNING: Blockchain integrity compromised!\n";
                break;

            case 7:
                simulateAttack(chain);
                break;

            case 8:
                displaySecurityReport(chain);
                break;

            case 9:
                displayHashTable(table);
                break;

            case 10:
                saveBlockchain(chain, "blockchain_data.txt");
                break;

            case 11:
                if (loadBlockchain(chain, "blockchain_data.txt"))
                {
                    rebuildHashTable(table, chain);

                    cout << "\nHash table rebuilt successfully.\n";

                    if (verifyBlockchain(chain))
                        cout << "Loaded blockchain is intact.\n";
                    else
                        cout << "WARNING: Loaded blockchain is compromised!\n";
                }
                break;

            case 12:
            {
                char id[20];

                cout << "\nEnter Transaction ID to delete: ";
                cin >> setw(20) >> id;

                deleteTransactionHash(table, id);
                break;
            }

            case 0:
                cout << "\nExiting BlockGuard...\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 0);

    freeHashTable(table);
    freeTransactions(pendingHead, pendingTail);
    freeBlockchain(chain);

    cout << "\nMemory released. Goodbye!\n";

    return 0;
}

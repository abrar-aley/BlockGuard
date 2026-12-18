
#include <iostream>
#include <cstring>
#include "BlockGuard.h"

using namespace std;

// Initialize all buckets
void initializeHashTable(HashTable& table)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        table.buckets[i] = nullptr;
    }
}

// Generate a hash index from a transaction ID
int hashFunction(const char id[])
{
    unsigned long long hash = 0;

    for (int i = 0; id[i] != '\0'; i++)
    {
        hash = hash * 31 + (unsigned char)id[i];
    }

    return hash % TABLE_SIZE;
}

// Insert a transaction into the hash table
void insertTransactionHash(
    HashTable& table,
    TransactionNode* transaction)
{
    if (transaction == nullptr)
    {
        return;
    }

    int index = hashFunction(transaction->transactionID);

    HashNode* current = table.buckets[index];

    // Check whether this transaction ID already exists
    while (current != nullptr)
    {
        if (strcmp(current->transactionID,
                   transaction->transactionID) == 0)
        {
            // Update the pointer instead of creating a duplicate
            current->transaction = transaction;
            cout << "\nTransaction index updated.\n";
            return;
        }

        current = current->next;
    }

    // Create a new hash node
    HashNode* newNode = new HashNode;

    strcpy(newNode->transactionID, transaction->transactionID);
    newNode->transaction = transaction;

    // Insert at the beginning of the bucket's linked list
    newNode->next = table.buckets[index];
    table.buckets[index] = newNode;

    cout << "\nTransaction indexed successfully.\n";
}

// Search for a transaction by ID
TransactionNode* searchTransactionHash(
    HashTable& table,
    const char id[])
{
    int index = hashFunction(id);

    HashNode* current = table.buckets[index];

    while (current != nullptr)
    {
        if (strcmp(current->transactionID, id) == 0)
        {
            return current->transaction;
        }

        current = current->next;
    }

    return nullptr;
}

// Remove a transaction from the hash table
void deleteTransactionHash(
    HashTable& table,
    const char id[])
{
    int index = hashFunction(id);

    HashNode* current = table.buckets[index];
    HashNode* previous = nullptr;

    while (current != nullptr)
    {
        if (strcmp(current->transactionID, id) == 0)
        {
            if (previous == nullptr)
            {
                table.buckets[index] = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            delete current;

            cout << "\nTransaction removed from hash table.\n";
            return;
        }

        previous = current;
        current = current->next;
    }

    cout << "\nTransaction ID not found.\n";
}

// Display the hash table
void displayHashTable(HashTable& table)
{
    cout << "\n========== HASH TABLE ==========\n";

    bool found = false;

    for (int i = 0; i < TABLE_SIZE; i++)
    {
        if (table.buckets[i] != nullptr)
        {
            found = true;

            cout << "\nBucket [" << i << "] : ";

            HashNode* current = table.buckets[i];

            while (current != nullptr)
            {
                cout << current->transactionID << " -> ";
                current = current->next;
            }

            cout << "NULL\n";
        }
    }

    if (!found)
    {
        cout << "\nHash table is empty.\n";
    }

    cout << "================================\n";
}

// Release hash table memory
void freeHashTable(HashTable& table)
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        HashNode* current = table.buckets[i];

        while (current != nullptr)
        {
            HashNode* temp = current;
            current = current->next;

            delete temp;
        }

        table.buckets[i] = nullptr;
    }
}

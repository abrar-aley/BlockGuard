
#include <iostream>
#include <cstring>
#include <iomanip>
#include "Transaction.h"

using namespace std;

// Create a new transaction node
TransactionNode* createTransactionNode(
    const char id[],
    const char sender[],
    const char receiver[],
    double amount)
{
    TransactionNode* newNode = new TransactionNode;

    strcpy(newNode->transactionID, id);
    strcpy(newNode->sender, sender);
    strcpy(newNode->receiver, receiver);

    newNode->amount = amount;
    newNode->next = nullptr;

    return newNode;
}

// Insert a transaction at the end of the linked list
void addTransaction(
    TransactionNode*& head,
    TransactionNode*& tail,
    const char id[],
    const char sender[],
    const char receiver[],
    double amount)
{
    TransactionNode* newNode =
        createTransactionNode(id, sender, receiver, amount);

    if (head == nullptr)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }

    cout << "\nTransaction added successfully!\n";
}

// Display all transactions
void displayTransactions(TransactionNode* head)
{
    if (head == nullptr)
    {
        cout << "\nNo transactions available.\n";
        return;
    }

    cout << "\n========== TRANSACTIONS ==========\n";

    TransactionNode* current = head;

    while (current != nullptr)
    {
        cout << "\nTransaction ID : " << current->transactionID;
        cout << "\nSender         : " << current->sender;
        cout << "\nReceiver       : " << current->receiver;
        cout << "\nAmount         : " << fixed << setprecision(2)
             << current->amount;

        cout << "\n----------------------------------\n";

        current = current->next;
    }
}

// Search for a transaction by ID
TransactionNode* findTransaction(
    TransactionNode* head,
    const char id[])
{
    TransactionNode* current = head;

    while (current != nullptr)
    {
        if (strcmp(current->transactionID, id) == 0)
        {
            return current;
        }

        current = current->next;
    }

    return nullptr;
}

// Count transactions
int countTransactions(TransactionNode* head)
{
    int count = 0;

    TransactionNode* current = head;

    while (current != nullptr)
    {
        count++;
        current = current->next;
    }

    return count;
}

// Release linked-list memory
void freeTransactions(
    TransactionNode*& head,
    TransactionNode*& tail)
{
    TransactionNode* current = head;

    while (current != nullptr)
    {
        TransactionNode* temp = current;
        current = current->next;

        delete temp;
    }

    head = nullptr;
    tail = nullptr;
}

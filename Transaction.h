
#ifndef TRANSACTION_H
#define TRANSACTION_H

// Node for storing a transaction in a linked list
struct TransactionNode
{
    char transactionID[20];
    char sender[50];
    char receiver[50];
    double amount;

    TransactionNode* next;
};

// Create a new transaction node
TransactionNode* createTransactionNode(
    const char id[],
    const char sender[],
    const char receiver[],
    double amount
);

// Insert a transaction at the end of a linked list
void addTransaction(
    TransactionNode*& head,
    TransactionNode*& tail,
    const char id[],
    const char sender[],
    const char receiver[],
    double amount
);

// Display all transactions
void displayTransactions(TransactionNode* head);

// Search for a transaction by ID
TransactionNode* findTransaction(
    TransactionNode* head,
    const char id[]
);

// Count transactions
int countTransactions(TransactionNode* head);

// Release linked-list memory
void freeTransactions(
    TransactionNode*& head,
    TransactionNode*& tail
);

#endif

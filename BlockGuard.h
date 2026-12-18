
#ifndef BLOCKGUARD_H
#define BLOCKGUARD_H

// ==========================================
// 1. TRANSACTION LINKED LIST
// ==========================================

struct TransactionNode
{
    char transactionID[20];
    char sender[50];
    char receiver[50];
    double amount;
    TransactionNode* next;
};

TransactionNode* createTransactionNode(
    const char id[],
    const char sender[],
    const char receiver[],
    double amount
);

void addTransaction(
    TransactionNode*& head,
    TransactionNode*& tail,
    const char id[],
    const char sender[],
    const char receiver[],
    double amount
);

void displayTransactions(TransactionNode* head);
TransactionNode* findTransaction(TransactionNode* head, const char id[]);
int countTransactions(TransactionNode* head);
void freeTransactions(TransactionNode*& head, TransactionNode*& tail);


// ==========================================
// 2. BLOCK
// ==========================================

struct BlockNode
{
    int blockNumber;
    char previousHash[65];
    char currentHash[65];

    TransactionNode* transactionsHead;
    TransactionNode* transactionsTail;

    BlockNode* next;
};

BlockNode* createBlock(int blockNumber, const char previousHash[]);

void addTransactionToBlock(
    BlockNode* block,
    const char id[],
    const char sender[],
    const char receiver[],
    double amount
);

void displayBlock(BlockNode* block);
int countBlockTransactions(BlockNode* block);
void freeBlock(BlockNode* block);


// ==========================================
// 3. BLOCKCHAIN
// ==========================================

struct Blockchain
{
    BlockNode* head;
    BlockNode* tail;
    int totalBlocks;
};

void initializeBlockchain(Blockchain& chain);
void createGenesisBlock(Blockchain& chain);
void addBlock(Blockchain& chain, BlockNode* newBlock);
void displayBlockchain(Blockchain& chain);
BlockNode* findBlock(Blockchain& chain, int blockNumber);
int countBlockchainTransactions(Blockchain& chain);
void freeBlockchain(Blockchain& chain);


// ==========================================
// 4. HASH TABLE
// ==========================================

const int TABLE_SIZE = 101;

struct HashNode
{
    char transactionID[20];
    TransactionNode* transaction;
    HashNode* next;
};

struct HashTable
{
    HashNode* buckets[TABLE_SIZE];
};

void initializeHashTable(HashTable& table);
int hashFunction(const char id[]);

void insertTransactionHash(
    HashTable& table,
    TransactionNode* transaction
);

TransactionNode* searchTransactionHash(
    HashTable& table,
    const char id[]
);

void deleteTransactionHash(
    HashTable& table,
    const char id[]
);

void displayHashTable(HashTable& table);
void freeHashTable(HashTable& table);


// ==========================================
// 5. SECURITY
// ==========================================

void calculateTransactionHash(
    TransactionNode* transaction,
    unsigned long long& hash
);

void calculateBlockHash(BlockNode* block, char result[]);
bool verifyBlock(BlockNode* block);
bool verifyBlockchain(Blockchain& chain);

bool modifyTransaction(
    Blockchain& chain,
    const char id[],
    double newAmount
);

void displaySecurityReport(Blockchain& chain);


// ==========================================
// 6. FILE MANAGEMENT
// ==========================================

bool saveBlockchain(Blockchain& chain, const char filename[]);
bool loadBlockchain(Blockchain& chain, const char filename[]);

#endif

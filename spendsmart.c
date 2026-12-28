#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "transactions.txt"

typedef struct Transaction {
    int id;
    char type[10];
    char category[30];
    float amount;
    char date[15];
    struct Transaction *next;
} Transaction;

typedef struct TreeNode {
    int id;
    Transaction *record;
    struct TreeNode *left, *right;
} TreeNode;

Transaction *head = NULL;
TreeNode *root = NULL;
int nextId = 1;

Transaction *createTransaction(int id, const char *type, const char *category,
                               float amount, const char *date) {
    Transaction *n = (Transaction *)malloc(sizeof(Transaction));
    if (!n) return NULL;
    n->id = id;
    strcpy(n->type, type);
    strcpy(n->category, category);
    n->amount = amount;
    strcpy(n->date, date);
    n->next = NULL;
    return n;
}

TreeNode *insertBST(TreeNode *node, Transaction *record) {
    if (node == NULL) {
        TreeNode *n = (TreeNode *)malloc(sizeof(TreeNode));
        n->id = record->id; n->record = record;
        n->left = n->right = NULL;
        return n;
    }
    if (record->id < node->id) node->left = insertBST(node->left, record);
    else if (record->id > node->id) node->right = insertBST(node->right, record);
    return node;
}

Transaction *searchBST(TreeNode *node, int id) {
    if (!node || node->id == id) return node ? node->record : NULL;
    if (id < node->id) return searchBST(node->left, id);
    return searchBST(node->right, id);
}

void addTransaction(const char *type, const char *category, float amount, const char *date) {
    Transaction *n = createTransaction(nextId++, type, category, amount, date);
    if (!n) { printf("Memory allocation failed.\n"); return; }
    if (!head) head = n;
    else {
        Transaction *p = head;
        while (p->next) p = p->next;
        p->next = n;
    }
    root = insertBST(root, n);
    printf("Transaction added. ID: %d\n", n->id);
}

void displayTransactions(void) {
    Transaction *p = head;
    if (!p) { printf("No transactions yet.\n"); return; }
    printf("\n%-5s %-9s %-18s %-12s %-12s\n", "ID", "TYPE", "CATEGORY", "AMOUNT", "DATE");
    while (p) {
        printf("%-5d %-9s %-18s Rs.%-8.2f %-12s\n",
               p->id, p->type, p->category, p->amount, p->date);
        p = p->next;
    }
}

void searchTransaction(void) {
    int id;
    printf("Enter transaction ID: ");
    if (scanf("%d", &id) != 1) { while (getchar()!='\n'); return; }
    Transaction *t = searchBST(root, id);
    if (t) printf("Found: ID %d | %s | %s | Rs.%.2f | %s\n",
                  t->id, t->type, t->category, t->amount, t->date);
    else printf("Transaction not found.\n");
}

void summary(void) {
    float income = 0, expense = 0;
    Transaction *p = head;
    while (p) {
        if (strcmp(p->type, "Income") == 0) income += p->amount;
        else expense += p->amount;
        p = p->next;
    }
    printf("\nTotal Income : Rs. %.2f\n", income);
    printf("Total Expense: Rs. %.2f\n", expense);
    printf("Balance      : Rs. %.2f\n", income - expense);
}

void saveToFile(void) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (!fp) { printf("Could not save file.\n"); return; }
    Transaction *p = head;
    while (p) {
        fprintf(fp, "%d|%s|%s|%.2f|%s\n",
                p->id, p->type, p->category, p->amount, p->date);
        p = p->next;
    }
    fclose(fp);
    printf("Records saved to %s\n", FILE_NAME);
}

void loadFromFile(void) {
    FILE *fp = fopen(FILE_NAME, "r");
    if (!fp) return;
    char line[150], type[10], category[30], date[15];
    int id; float amount;
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|%9[^|]|%29[^|]|%f|%14s",
                   &id, type, category, &amount, date) == 5) {
            Transaction *n = createTransaction(id, type, category, amount, date);
            if (!n) continue;
            if (!head) head = n;
            else { Transaction *p = head; while (p->next) p = p->next; p->next = n; }
            root = insertBST(root, n);
            if (id >= nextId) nextId = id + 1;
        }
    }
    fclose(fp);
}

int main(void) {
    int choice;
    loadFromFile();
    do {
        printf("\n========== SpendSmart ==========\n");
        printf("1. Add Income\n2. Add Expense\n3. View Transactions\n");
        printf("4. Search by ID (BST)\n5. Financial Summary\n6. Save Records\n0. Exit\n");
        printf("Choose: ");
        if (scanf("%d", &choice) != 1) { printf("Invalid input.\n"); break; }

        if (choice == 1 || choice == 2) {
            char category[30], date[15];
            float amount;
            printf("Category (no spaces): "); scanf("%29s", category);
            printf("Amount (Rs.): "); scanf("%f", &amount);
            printf("Date (DD-MM-YYYY): "); scanf("%14s", date);
            if (amount <= 0) { printf("Amount must be positive.\n"); continue; }
            addTransaction(choice == 1 ? "Income" : "Expense", category, amount, date);
            saveToFile();
        } else if (choice == 3) displayTransactions();
        else if (choice == 4) searchTransaction();
        else if (choice == 5) summary();
        else if (choice == 6) saveToFile();
        else if (choice == 0) { saveToFile(); printf("Goodbye!\n"); }
        else printf("Invalid choice.\n");
    } while (choice != 0);

    return 0;
}

#ifndef ACCOUNT_H
#define ACCOUNT_H

typedef struct {
    int number;
    char name[50];
    float balance;
    char type[20];
} Account;

//  LAB 2
void deposit(Account *a, float amount);
void withdraw(Account *a, float amount);
void transfer(Account *from, Account *to, float amount);
void modify(Account *a, char newType[]);
void check(Account *a);

//  LAB 3.EX1 
void saveToFile(Account *accounts, int count);
int loadFromFile(Account *accounts);
void listAllAccounts(Account *accounts, int count);
int findAccount(Account *accounts, int count, int number);
void addNewAccount(Account *accounts, int *count);
void menu();

#endif

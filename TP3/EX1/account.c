#include <stdio.h>
#include <string.h>
#include "account.h"

// ====== دوال LAB 2 ======

void deposit(Account *a, float amount) {
    if (amount <= 0) {
        printf("Error: Amount must be positive!\n");
        return;
    }
    a->balance += amount;
    printf("Deposited: %.2f | New balance: %.2f\n", amount, a->balance);
}

void withdraw(Account *a, float amount) {
    if (amount <= 0) {
        printf("Error: Amount must be positive!\n");
        return;
    }
    if (amount > a->balance) {
        printf("Error: Not enough money! Balance: %.2f\n", a->balance);
        return;
    }
    a->balance -= amount;
    printf("Withdrew: %.2f | New balance: %.2f\n", amount, a->balance);
}

void transfer(Account *from, Account *to, float amount) {
    if (amount <= 0) {
        printf("Error: Amount must be positive!\n");
        return;
    }
    if (amount > from->balance) {
        printf("Error: Not enough money to transfer!\n");
        return;
    }
    from->balance -= amount;
    to->balance += amount;
    printf("Transferred %.2f from %s to %s\n", amount, from->name, to->name);
}

void modify(Account *a, char newType[]) {
    strcpy(a->type, newType);
    printf("Account type changed to: %s\n", a->type);
}

void check(Account *a) {
    printf("\n===== Account Info =====\n");
    printf("Number: %d\n", a->number);
    printf("Name: %s\n", a->name);
    printf("Balance: %.2f\n", a->balance);
    printf("Type: %s\n", a->type);
    printf("========================\n");
}

// ====== دوال LAB 3 (الملفات) ======

void saveToFile(Account *accounts, int count) {
    FILE *file = fopen("accounts.txt", "w");
    if (file == NULL) {
        printf("Error: Cannot save to file!\n");
        return;
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%d|%s|%.2f|%s\n", 
                accounts[i].number, 
                accounts[i].name, 
                accounts[i].balance, 
                accounts[i].type);
    }
    
    fclose(file);
    printf("Saved %d accounts to file.\n", count);
}

int loadFromFile(Account *accounts) {
    FILE *file = fopen("accounts.txt", "r");
    if (file == NULL) {
        printf("No saved file found. Starting with default accounts.\n");
        return 0;
    }
    
    int count = 0;
    while (fscanf(file, "%d|%[^|]|%f|%[^\n]\n", 
                  &accounts[count].number, 
                  accounts[count].name, 
                  &accounts[count].balance, 
                  accounts[count].type) == 4) {
        count++;
        if (count >= 100) break;
    }
    
    fclose(file);
    printf("Loaded %d accounts from file.\n", count);
    return count;
}

void listAllAccounts(Account *accounts, int count) {
    if (count == 0) {
        printf("No accounts found!\n");
        return;
    }
    
    printf("\n===== All Accounts =====\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Balance: %.2f - Type: %s\n", 
               accounts[i].number, 
               accounts[i].name, 
               accounts[i].balance, 
               accounts[i].type);
    }
    printf("========================\n");
}

int findAccount(Account *accounts, int count, int number) {
    for (int i = 0; i < count; i++) {
        if (accounts[i].number == number)
            return i;
    }
    return -1;
}

void addNewAccount(Account *accounts, int *count) {
    if (*count >= 100) {
        printf("Maximum accounts reached (100)!\n");
        return;
    }
    
    printf("Enter account number: ");
    scanf("%d", &accounts[*count].number);
    
    if (findAccount(accounts, *count, accounts[*count].number) != -1) {
        printf("Error: Account number already exists!\n");
        return;
    }
    
    printf("Enter account holder name: ");
    scanf("%s", accounts[*count].name);
    printf("Enter initial balance: ");
    scanf("%f", &accounts[*count].balance);
    printf("Enter account type (Current/Saving): ");
    scanf("%s", accounts[*count].type);
    
    (*count)++;
    printf("Account added successfully!\n");
}

void menu() {
    printf("\n========== Bank System ==========\n");
    printf("1. Deposit (T)\n");
    printf("2. Withdraw (R)\n");
    printf("3. Transfer (V)\n");
    printf("4. Modify type (M)\n");
    printf("5. Check account (C)\n");
    printf("6. List all accounts\n");
    printf("7. Add new account\n");
    printf("8. Save & Exit (F)\n");
    printf("=================================\n");
    printf("Choose: ");
}

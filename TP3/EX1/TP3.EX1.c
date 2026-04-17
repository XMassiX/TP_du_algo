#include <stdio.h>
#include "account.h"

int main() {
    Account accounts[100];
    int count = loadFromFile(accounts);
    
    if (count == 0) {
        accounts[0].number = 1001;
        strcpy(accounts[0].name, "massi");
        accounts[0].balance = 5000;
        strcpy(accounts[0].type, "Current");
        
        accounts[1].number = 1002;
        strcpy(accounts[1].name, "bachir");
        accounts[1].balance = 3000;
        strcpy(accounts[1].type, "Saving");
        
        count = 2;
        printf("Default accounts created.\n");
    }
    
    int choice, accNum1, accNum2, idx1, idx2;
    float amount;
    char newType[20];
    
    printf("Welcome to Bank System with File Storage\n");
    
    do {
        menu();
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                printf("Enter account number: ");
                scanf("%d", &accNum1);
                idx1 = findAccount(accounts, count, accNum1);
                if (idx1 == -1) {
                    printf("Account not found!\n");
                    break;
                }
                printf("Amount: ");
                scanf("%f", &amount);
                deposit(&accounts[idx1], amount);
                break;
                
            case 2:
                printf("Enter account number: ");
                scanf("%d", &accNum1);
                idx1 = findAccount(accounts, count, accNum1);
                if (idx1 == -1) {
                    printf("Account not found!\n");
                    break;
                }
                printf("Amount: ");
                scanf("%f", &amount);
                withdraw(&accounts[idx1], amount);
                break;
                
            case 3:
                printf("Enter source account number: ");
                scanf("%d", &accNum1);
                printf("Enter destination account number: ");
                scanf("%d", &accNum2);
                idx1 = findAccount(accounts, count, accNum1);
                idx2 = findAccount(accounts, count, accNum2);
                if (idx1 == -1 || idx2 == -1) {
                    printf("One or both accounts not found!\n");
                    break;
                }
                printf("Amount to transfer: ");
                scanf("%f", &amount);
                transfer(&accounts[idx1], &accounts[idx2], amount);
                break;
                
            case 4:
                printf("Enter account number: ");
                scanf("%d", &accNum1);
                idx1 = findAccount(accounts, count, accNum1);
                if (idx1 == -1) {
                    printf("Account not found!\n");
                    break;
                }
                printf("New type: ");
                scanf("%s", newType);
                modify(&accounts[idx1], newType);
                break;
                
            case 5:
                printf("Enter account number: ");
                scanf("%d", &accNum1);
                idx1 = findAccount(accounts, count, accNum1);
                if (idx1 == -1) {
                    printf("Account not found!\n");
                    break;
                }
                check(&accounts[idx1]);
                break;
                
            case 6:
                listAllAccounts(accounts, count);
                break;
                
            case 7:
                addNewAccount(accounts, &count);
                break;
                
            case 8:
                saveToFile(accounts, count);
                printf("Goodbye!\n");
                break;
                
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 8);
    
    return 0;
}

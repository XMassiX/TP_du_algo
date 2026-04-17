#include <stdio.h>
#include <string.h>

typedef struct {
    int number;
    char name[50];
    float balance;
    char type[20];
} Account;

void deposit(Account *a, float amount) {
    a->balance += amount;
    printf("Deposited: %f | New balance: %f\n", amount, a->balance);
}

void withdraw(Account *a, float amount) {
    if (amount > a->balance) {
        printf("Error: Not enough money!\n");
        return;
    }
    a->balance -= amount;
    printf("Withdrew: %f | New balance: %f\n", amount, a->balance);
}

void transfer(Account *from, Account *to, float amount) {
    if (amount > from->balance) {
        printf("Error: Not enough money to transfer!\n");
        return;
    }
    from->balance -= amount;
    to->balance += amount;
    printf("Transferred %f from %s to %s\n", amount, from->name, to->name);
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

void menu() {
    printf("\n1. Deposit (T)\n");
    printf("2. Withdraw (R)\n");
    printf("3. Transfer (V)\n");
    printf("4. Modify type (M)\n");
    printf("5. Check account (C)\n");
    printf("6. Exit\n");
    printf("Choose: ");
}

int main() {
    Account a1 = {1001, "Ahmed", 5000, "Current"};
    Account a2 = {1002, "Sara", 3000, "Saving"};

    int choice;
    float amount;
    char newType[20];

    printf("Welcome to Bank System\n");

    do {
        menu();
        scanf("%d", &choice);
        switch(choice) {
            case 1:
                printf("Account (1 or 2): ");
                int acc;
                scanf("%d", &acc);
                printf("Amount: ");
                scanf("%f", &amount);
                if(acc == 1) deposit(&a1, amount);
                else deposit(&a2, amount);
                break;
            case 2:
                printf("Account (1 or 2): ");
                scanf("%d", &acc);
                printf("Amount: ");
                scanf("%f", &amount);
                if(acc == 1) withdraw(&a1, amount);
                else withdraw(&a2, amount);
                break;
            case 3:
                printf("Amount tno transfer: ");
                scanf("%f", &amount);
                transfer(&a1, &a2, amount);
                break;
            case 4:
                printf("Acccount (1 or 2): ");
                scanf("%d", &acc);
                printf("New type: ");
                scanf("%s", newType);
                if(acc == 1) modify(&a1, newType);
                else modify(&a2, newType);
                break;

            case 5:
                printf("Account (1 or 2): ");
                scanf("%d", &acc);
                if(acc == 1) check(&a1);
                else check(&a2);
                break;
            case 6:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 6);
    return 0;
}

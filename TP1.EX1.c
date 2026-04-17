#include <stdio.h>
#include <string.h>

#define MAX 100

struct Date {
int day;
int month;
int year;};

struct Client {
int id;
char name[30];
char firstName[30];
struct Date birthDate;
char address[100];
char phone[15];
};

struct Account {
int clientId;
char accountType;
float balance;
int blocked;};

struct Client clients[MAX];
struct Account accounts[MAX];
int clientCount = 0;
int accountCount = 0;

int findClient(int id) {
    for (int i = 0; i < clientCount; i++) {
        if (clients[i].id == id) {
            return i;
        }
    }
    return -1;
}

int guardianHasAccount(int id) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].clientId == id) {
            return 1;
        }
    }
    return 0;
}

void addClient() {
    if (clientCount >= MAX) {
        printf("Cannot add more clients!\n");
        return;
    }

    struct Client c;
    struct Account a;
    char type;
    int guardianId;

    printf("\n--- Add New Client ---\n");

    printf("ID: ");
    scanf("%d", &c.id);

    if (findClient(c.id) != -1) {
        printf("ID already exists!\n");
        return;
    }

    printf("Name: ");
    scanf("%s", c.name);
    printf("First Name: ");
    scanf("%s", c.firstName);

    printf("Birth Date (day month year): ");
    scanf("%d %d %d", &c.birthDate.day, &c.birthDate.month, &c.birthDate.year);

    printf("Address: ");
    scanf(" %[^\n]", c.address);
    printf("Phone: ");
    scanf("%s", c.phone);

    printf("\nAccount Type (P=Personal, M=Minor, C=Commercial): ");
    scanf(" %c", &type);

    a.clientId = c.id;
    a.accountType = type;
    a.balance = 0;
    a.blocked = 0;

    int ok = 0;

    if (type == 'P' || type == 'p') {
        int age = 2026 - c.birthDate.year;
        if (age >= 18) {
            ok = 1;
            printf("Age are OK\n");
        } else {
            printf("Client must be 18 age\n");
        }
    }
    else if (type == 'M' || type == 'm') {
        printf("Guardian ID: ");
        scanf("%d", &guardianId);
        if (guardianHasAccount(guardianId)) {
            ok = 1;
            printf("Guardian OK\n");
        } else {
            printf("Guardian has no account\n");
        }
    }
    else if (type == 'C' || type == 'c') {
        ok = 1;
        printf("Commercial account\n");
    }
    else {
        printf("Wrong type!\n");
    }

    if (ok == 1) {
        clients[clientCount] = c;
        accounts[accountCount] = a;
        clientCount++;
        accountCount++;
        printf("Client added!\n");
    }
}

void showClients() {
    if (clientCount == 0) {
        printf("\nNo clients\n");
        return;
    }

    printf("\n--- Client List ---\n");
    for (int i = 0; i < clientCount; i++) {
        printf("\n%d. %s %s (ID: %d)\n", i+1, clients[i].firstName, clients[i].name, clients[i].id);
        printf("   Birth: %d/%d/%d\n", clients[i].birthDate.day, clients[i].birthDate.month, clients[i].birthDate.year);
    }
}

void searchClient() {
    int id;
    printf("\nEnter ID: ");
    scanf("%d", &id);

    int i = findClient(id);

    if (i == -1) {
        printf("Not found\n");
        return;
    }

    printf("\nID: %d\n", clients[i].id);
    printf("Name: %s %s\n", clients[i].firstName, clients[i].name);
    printf("Birth: %d/%d/%d\n", clients[i].birthDate.day, clients[i].birthDate.month, clients[i].birthDate.year);
    printf("Address: %s\n", clients[i].address);
    printf("Phone: %s\n", clients[i].phone);

    for (int j = 0; j < accountCount; j++) {
        if (accounts[j].clientId == id) {
            printf("Account Type: %c\n", accounts[j].accountType);
            printf("Balance: %.2f\n", accounts[j].balance);
            printf("Status: %s\n", accounts[j].blocked == 1 ? "Blocked" : "Active");
            break;
        }
    }
}

void modifyClient() {
    int id;
    printf("\nEnter ID to modify: ");
    scanf("%d", &id);

    int i = findClient(id);

    if (i == -1) {
        printf("Not found\n");
        return;
    }

    printf("New name (current: %s): ", clients[i].name);
    scanf("%s", clients[i].name);
    printf("New first name (current: %s): ", clients[i].firstName);
    scanf("%s", clients[i].firstName);
    printf("New address: ");
    scanf(" %[^\n]", clients[i].address);
    printf("New phone: ");
    scanf("%s", clients[i].phone);

    printf("Client updated\n");
}

void deleteClient() {
    int id;
    printf("\nEnter ID to delete: ");
    scanf("%d", &id);

    int i = findClient(id);

    if (i == -1) {
        printf("Not found\n");
        return;
    }

    for (int j = i; j < clientCount - 1; j++) {
        clients[j] = clients[j + 1];
    }
    clientCount--;

    for (int j = 0; j < accountCount; j++) {
        if (accounts[j].clientId == id) {
            for (int k = j; k < accountCount - 1; k++) {
                accounts[k] = accounts[k + 1];
            }
            accountCount--;
            break;
        }
    }

    printf("Client deleted\n");
}

int main() {
    int choice;

do {
        printf("\n=====================\n");
        printf("1. Add Client\n");
        printf("2. Show All\n");
        printf("3. Search\n");
        printf("4. Modify\n");
        printf("5. Delete\n");
        printf("6. Exit\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addClient();
                break;
            case 2:
                showClients();
                break;
            case 3:
                searchClient();
                break;
            case 4:
                modifyClient();
                break;
            case 5:
                deleteClient();
                break;
            case 6:
                printf("Bye\n");
                break;
            default:
                printf("Wrong choice\n");
        }

    } while (choice != 6);
    return 0;
}

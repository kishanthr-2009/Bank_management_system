#include <stdio.h>
#include <stdlib.h>

struct Bank {
    int accountNo;
    char name[50];
    float balance;
};

void createAccount() {
    struct Bank b;
    FILE *fp;

    fp = fopen("bank.dat", "ab");

    if (fp == NULL) {
        printf("File opening error!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &b.accountNo);

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", b.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &b.balance);

    if (b.balance < 0) {
        printf("Invalid balance!\n");
        fclose(fp);
        return;
    }

    fwrite(&b, sizeof(b), 1, fp);
    fclose(fp);

    printf("Account created successfully!\n");
}

void displayAccounts() {
    struct Bank b;
    FILE *fp;

    fp = fopen("bank.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("\n--- Bank Accounts ---\n");

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        printf("\nAccount Number: %d", b.accountNo);
        printf("\nAccount Holder: %s", b.name);
        printf("\nBalance: Rs. %.2f\n", b.balance);
    }

    fclose(fp);
}

void searchAccount() {
    struct Bank b;
    int number, found = 0;
    FILE *fp;

    fp = fopen("bank.dat", "rb");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &number);

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.accountNo == number) {
            printf("\nAccount Found!");
            printf("\nName: %s", b.name);
            printf("\nBalance: Rs. %.2f\n", b.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

void depositMoney() {
    struct Bank b;
    int number, found = 0;
    float amount;
    FILE *fp;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &number);

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.accountNo == number) {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid amount!\n");
                fclose(fp);
                return;
            }

            b.balance += amount;

            fseek(fp, -(long)sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);

            printf("Deposit successful!");
            printf("\nUpdated Balance: Rs. %.2f\n", b.balance);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

void withdrawMoney() {
    struct Bank b;
    int number, found = 0;
    float amount;
    FILE *fp;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL) {
        printf("No accounts found!\n");
        return;
    }

    printf("Enter Account Number: ");
    scanf("%d", &number);

    while (fread(&b, sizeof(b), 1, fp) == 1) {
        if (b.accountNo == number) {
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);

            if (amount <= 0) {
                printf("Invalid amount!\n");
                fclose(fp);
                return;
            }

            if (amount > b.balance) {
                printf("Insufficient balance!\n");
                fclose(fp);
                return;
            }

            b.balance -= amount;

            fseek(fp, -(long)sizeof(b), SEEK_CUR);
            fwrite(&b, sizeof(b), 1, fp);

            printf("Withdrawal successful!");
            printf("\nRemaining Balance: Rs. %.2f\n", b.balance);

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

int main() {
    int choice;

    do {
        printf("\n===== BANK ACCOUNT MANAGEMENT SYSTEM =====");
        printf("\n1. Create Account");
        printf("\n2. Display All Accounts");
        printf("\n3. Search Account");
        printf("\n4. Deposit Money");
        printf("\n5. Withdraw Money");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                displayAccounts();
                break;

            case 3:
                searchAccount();
                break;

            case 4:
                depositMoney();
                break;

            case 5:
                withdrawMoney();
                break;

            case 6:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
} 

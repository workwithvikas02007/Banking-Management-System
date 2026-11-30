
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "bank.dat"

typedef struct {
    int accountNumber;
    char name[50];
    char address[100];
    char phone[15];
    char accountType[20];
    double balance;
} Account;

// Function declarations
void createAccount();
void displayAllAccounts();
void searchAccount();
void depositMoney();
void withdrawMoney();
void checkBalance();
void updateAccount();
void deleteAccount();
void printReceipt();
int accountExists(int);
void clearInputBuffer();

// Clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Check whether account exists
int accountExists(int accNo) {
    FILE *fp;
    Account acc;

    fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return 0;

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Create new account
void createAccount() {
    FILE *fp;
    Account acc;

    printf("\n========== CREATE ACCOUNT ==========\n");

    printf("Enter Account Number: ");
    scanf("%d", &acc.accountNumber);

    if (acc.accountNumber <= 0 || accountExists(acc.accountNumber)) {
        printf("Invalid or already existing account number!\n");
        return;
    }

    clearInputBuffer();

    printf("Enter Account Holder Name: ");
    fgets(acc.name, sizeof(acc.name), stdin);
    acc.name[strcspn(acc.name, "\n")] = '\0';

    printf("Enter Address: ");
    fgets(acc.address, sizeof(acc.address), stdin);
    acc.address[strcspn(acc.address, "\n")] = '\0';

    printf("Enter Phone Number: ");
    fgets(acc.phone, sizeof(acc.phone), stdin);
    acc.phone[strcspn(acc.phone, "\n")] = '\0';

    printf("Enter Account Type (Savings/Current): ");
    fgets(acc.accountType, sizeof(acc.accountType), stdin);
    acc.accountType[strcspn(acc.accountType, "\n")] = '\0';

    printf("Enter Initial Deposit: ");
    if (scanf("%lf", &acc.balance) != 1 || acc.balance < 0) {
        printf("Invalid deposit amount!\n");
        clearInputBuffer();
        return;
    }

    fp = fopen(FILE_NAME, "ab");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);

    printf("\nAccount created successfully!\n");
    printf("Account Number: %d\n", acc.accountNumber);
    printf("Account Holder: %s\n", acc.name);
    printf("Initial Balance: %.2lf\n", acc.balance);
}

// Display all accounts
void displayAllAccounts() {
    FILE *fp;
    Account acc;
    int found = 0;

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("\nNo account records found!\n");
        return;
    }

    printf("\n========== ALL ACCOUNTS ==========\n");

    while (fread(&acc, sizeof(Account), 1, fp)) {
        found = 1;

        printf("\nAccount Number : %d", acc.accountNumber);
        printf("\nName           : %s", acc.name);
        printf("\nAddress        : %s", acc.address);
        printf("\nPhone          : %s", acc.phone);
        printf("\nAccount Type   : %s", acc.accountType);
        printf("\nBalance        : %.2lf\n", acc.balance);
    }

    if (!found)
        printf("No accounts available!\n");

    fclose(fp);
}

// Search account
void searchAccount() {
    FILE *fp;
    Account acc;
    int accNo, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;

            printf("\n========== ACCOUNT DETAILS ==========\n");
            printf("Account Number : %d\n", acc.accountNumber);
            printf("Name           : %s\n", acc.name);
            printf("Address        : %s\n", acc.address);
            printf("Phone          : %s\n", acc.phone);
            printf("Account Type   : %s\n", acc.accountType);
            printf("Balance        : %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Deposit money
void depositMoney() {
    FILE *fp;
    Account acc;
    int accNo, found = 0;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;

            printf("Account Holder: %s\n", acc.name);
            printf("Current Balance: %.2lf\n", acc.balance);

            printf("Enter Deposit Amount: ");
            if (scanf("%lf", &amount) != 1 || amount <= 0) {
                printf("Invalid amount!\n");
                clearInputBuffer();
                fclose(fp);
                return;
            }

            if (acc.balance > 1e12 - amount) {
                printf("Amount exceeds allowed balance!\n");
                fclose(fp);
                return;
            }

            acc.balance += amount;

            fseek(fp, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp);

            printf("\nDeposit Successful!\n");
            printf("Deposited Amount: %.2lf\n", amount);
            printf("New Balance: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Withdraw money
void withdrawMoney() {
    FILE *fp;
    Account acc;
    int accNo, found = 0;
    double amount;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;

            printf("Account Holder: %s\n", acc.name);
            printf("Current Balance: %.2lf\n", acc.balance);

            printf("Enter Withdrawal Amount: ");
            if (scanf("%lf", &amount) != 1 || amount <= 0) {
                printf("Invalid amount!\n");
                clearInputBuffer();
                fclose(fp);
                return;
            }

            if (amount > acc.balance) {
                printf("Insufficient Balance!\n");
                fclose(fp);
                return;
            }

            acc.balance -= amount;

            fseek(fp, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp);

            printf("\nWithdrawal Successful!\n");
            printf("Withdrawn Amount: %.2lf\n", amount);
            printf("Remaining Balance: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Check balance
void checkBalance() {
    FILE *fp;
    Account acc;
    int accNo, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;

            printf("\nAccount Holder: %s\n", acc.name);
            printf("Account Number: %d\n", acc.accountNumber);
            printf("Available Balance: %.2lf\n", acc.balance);
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Update account details
void updateAccount() {
    FILE *fp;
    Account acc;
    int accNo, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb+");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;
            clearInputBuffer();

            printf("Enter New Name: ");
            fgets(acc.name, sizeof(acc.name), stdin);
            acc.name[strcspn(acc.name, "\n")] = '\0';

            printf("Enter New Address: ");
            fgets(acc.address, sizeof(acc.address), stdin);
            acc.address[strcspn(acc.address, "\n")] = '\0';

            printf("Enter New Phone Number: ");
            fgets(acc.phone, sizeof(acc.phone), stdin);
            acc.phone[strcspn(acc.phone, "\n")] = '\0';

            fseek(fp, -(long)sizeof(Account), SEEK_CUR);
            fwrite(&acc, sizeof(Account), 1, fp);

            printf("\nAccount Updated Successfully!\n");
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Delete account
void deleteAccount() {
    FILE *fp, *temp;
    Account acc;
    int accNo, found = 0;

    printf("\nEnter Account Number to Delete: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL) {
        printf("Unable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;
            continue;
        }

        fwrite(&acc, sizeof(Account), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        if (remove(FILE_NAME) != 0 ||
            rename("temp.dat", FILE_NAME) != 0) {
            printf("Error updating account file!\n");
            return;
        }

        printf("\nAccount Deleted Successfully!\n");
    } else {
        remove("temp.dat");
        printf("Account not found!\n");
    }
}

// Print transaction receipt
void printReceipt() {
    FILE *fp;
    Account acc;
    int accNo, found = 0;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    while (fread(&acc, sizeof(Account), 1, fp)) {
        if (acc.accountNumber == accNo) {
            found = 1;

            printf("\n====================================\n");
            printf("          BANK RECEIPT              \n");
            printf("====================================\n");
            printf("Account Number : %d\n", acc.accountNumber);
            printf("Account Holder : %s\n", acc.name);
            printf("Account Type   : %s\n", acc.accountType);
            printf("------------------------------------\n");
            printf("Current Balance: %.2lf\n", acc.balance);
            printf("====================================\n");
            printf("       THANK YOU FOR BANKING        \n");
            printf("====================================\n");
            break;
        }
    }

    if (!found)
        printf("Account not found!\n");

    fclose(fp);
}

// Main function
int main() {
    int choice;

    do {
        printf("\n\n");
        printf("========================================\n");
        printf("       BANK MANAGEMENT SYSTEM           \n");
        printf("========================================\n");
        printf("1.  Create New Account\n");
        printf("2.  Display All Accounts\n");
        printf("3.  Search Account\n");
        printf("4.  Deposit Money\n");
        printf("5.  Withdraw Money\n");
        printf("6.  Check Account Balance\n");
        printf("7.  Update Account Details\n");
        printf("8.  Delete Account\n");
        printf("9.  Print Account Receipt\n");
        printf("10. Exit\n");
        printf("========================================\n");

        printf("Enter Your Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Enter a number.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                displayAllAccounts();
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
                checkBalance();
                break;

            case 7:
                updateAccount();
                break;

            case 8:
                deleteAccount();
                break;

            case 9:
                printReceipt();
                break;

            case 10:
                printf("\nThank you for using Banking System!\n");
                break;

            default:
                printf("\nInvalid Choice! Please try again.\n");
        }

    } while (choice != 10);

    return 0;
}

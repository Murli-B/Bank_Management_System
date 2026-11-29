/*
 * ============================================================
 *  MURLI BANK - BANK MANAGEMENT SYSTEM
 * ============================================================
 *  Last Year Project - BCA / B.Tech (Computer Science)
 *
 *  This is a complete console based Bank Management System
 *  for Murli Bank written in C language. It covers all basic
 *  banking operations like account creation, deposit,
 *  withdrawal, transfer, balance enquiry, transaction
 *  history etc.
 *
 *  File Handling is used so that all data is saved in
 *  binary files (accounts.dat & transactions.dat) and
 *  it remains safe even after closing the program.
 *
 *  Bank Name : Murli Bank
 *  Founder   : Murli Bangre
 *  Author    : Murli Bangre
 *  Year      : 2025-26
 *  Language  : C (C99)
 * ============================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

/* ------------------------------------------------------------
 *  COLOR CODES FOR BEAUTIFUL UI
 *  Using ANSI escape codes - works on Linux & Windows Terminal
 * ------------------------------------------------------------ */
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"
#define BG_BLUE "\033[44m"

/* ------------------------------------------------------------
 *  CONSTANTS
 * ------------------------------------------------------------ */
#define MAX_ACCOUNTS      100   // maximum 100 accounts at a time
#define MAX_TRANSACTIONS  1000  // maximum 1000 transactions
#define START_ACC_NO      985900  // first account number will be 985900 (Murli Bank series)
#define MIN_BALANCE       500   // minimum balance for savings account
#define INTEREST_RATE     4.0   // 4% per annum for savings account

/* ------------------------------------------------------------
 *  STRUCTURES
 * ------------------------------------------------------------ */

// Structure to store account details of a customer
typedef struct {
    int   acc_no;           // unique account number
    char  name[50];         // customer name
    char  acc_type[20];     // Savings / Current
    float balance;          // current balance
    char  phone[15];        // mobile number
    char  address[100];     // home address
    int   pin;              // 4 digit PIN for security
} Account;

// Structure to store every transaction for history / statement
typedef struct {
    int   acc_no;           // account number of this transaction
    char  type[20];         // Deposit / Withdrawal / Transfer
    float amount;           // transaction amount
    float balance_after;    // balance after this transaction
    char  date[30];         // date & time of transaction
    char  description[60];  // small note like "Cash Deposit"
} Transaction;

/* ------------------------------------------------------------
 *  GLOBAL VARIABLES
 *  We are using arrays because number of accounts is fixed.
 *  In real bank it would be database, but for project
 *  array + file handling is enough and easy to understand.
 * ------------------------------------------------------------ */
Account     accounts[MAX_ACCOUNTS];
int         account_count = 0;

Transaction transactions[MAX_TRANSACTIONS];
int         trans_count = 0;

/* ------------------------------------------------------------
 *  FUNCTION DECLARATIONS
 * ------------------------------------------------------------ */
void loadData();
void saveData();
void saveAccounts();
void saveTransactions();
int  findAccount(int acc_no);
int  generateAccountNumber();
void getCurrentDateTime(char *buffer);
void addTransaction(int acc_no, char *type, float amount, float bal_after, char *desc);
void clearScreen();
void printLine(char ch, int len);
void printHeader(char *title);
void pressEnterToContinue();
void displayMenu();

void createAccount();
void depositMoney();
void withdrawMoney();
void transferMoney();
void checkBalance();
void displayAllAccounts();
void searchAccount();
void updateAccount();
void deleteAccount();
void showTransactionHistory();
void calculateInterest();

/* ============================================================
 *  MAIN FUNCTION
 *  Program starts from here. We load old data from file,
 *  then show menu in a loop till user chooses Exit.
 * ============================================================ */
int main() {
    int choice;

    // Load previous data from files if exists
    loadData();

    while (1) {
        displayMenu();
        printf(CYAN "  Enter your choice : " RESET);
        scanf("%d", &choice);

        // Clear the input buffer to avoid any leftover newline issue
        getchar();

        switch (choice) {
            case 1:  createAccount();          break;
            case 2:  depositMoney();           break;
            case 3:  withdrawMoney();          break;
            case 4:  transferMoney();          break;
            case 5:  checkBalance();           break;
            case 6:  displayAllAccounts();     break;
            case 7:  searchAccount();          break;
            case 8:  updateAccount();          break;
            case 9:  deleteAccount();          break;
            case 10: showTransactionHistory(); break;
            case 11: calculateInterest();      break;
            case 12:
                saveData();
                printf(GREEN "\n  Thank you for using Murli Bank!\n" RESET);
                printf(YELLOW "  All your data has been saved successfully.\n" RESET);
                printf(CYAN "  Visit again... Have a nice day! :) - Team Murli Bank\n\n" RESET);
                return 0;
            default:
                printf(RED "\n  Invalid choice! Please enter between 1 to 12.\n" RESET);
                pressEnterToContinue();
        }
    }

    return 0;
}

/* ============================================================
 *  FILE HANDLING FUNCTIONS
 *  Data is saved in binary files so that it stays even
 *  after program is closed. On next run, loadData() will
 *  read the same files and restore everything.
 * ============================================================ */

// Forward declaration for demo accounts
void createDemoAccounts();

// Load accounts and transactions from file at program start
void loadData() {
    FILE *fp;

    // ---- Load Accounts ----
    fp = fopen("accounts.dat", "rb");
    if (fp != NULL) {
        // First read how many accounts are saved
        fread(&account_count, sizeof(int), 1, fp);
        // Then read all account records one by one
        fread(accounts, sizeof(Account), account_count, fp);
        fclose(fp);
    } else {
        // File does not exist means first time running
        account_count = 0;
    }

    // ---- Load Transactions ----
    fp = fopen("transactions.dat", "rb");
    if (fp != NULL) {
        fread(&trans_count, sizeof(int), 1, fp);
        fread(transactions, sizeof(Transaction), trans_count, fp);
        fclose(fp);
    } else {
        trans_count = 0;
    }

    // If this is first run (no data), create demo accounts for Murli Bank
    // Murli (Founder) has the highest balance - as it should be!
    if (account_count == 0) {
        createDemoAccounts();
        saveData();
    }
}

/* ------------------------------------------------------------
 *  DEMO ACCOUNTS FOR MURLI BANK
 *  On first run, these accounts are created automatically
 *  so that user can test the system immediately.
 *  Murli Bangre (Founder of Murli Bank) has the highest balance.
 *  All account numbers start from 985900 series.
 * ------------------------------------------------------------ */
void createDemoAccounts() {
    // --- Account 1: Murli Bangre (Founder - Highest Balance) ---
    accounts[0].acc_no = 985900;
    strcpy(accounts[0].name, "Murli Bangre");
    strcpy(accounts[0].acc_type, "Savings");
    accounts[0].balance = 9859000.00;  // Highest balance in Murli Bank
    strcpy(accounts[0].phone, "9859000000");
    strcpy(accounts[0].address, "Murli Bank HQ, Nagpur");
    accounts[0].pin = 1234;

    // --- Account 2: Rahul Sharma ---
    accounts[1].acc_no = 985901;
    strcpy(accounts[1].name, "Rahul Sharma");
    strcpy(accounts[1].acc_type, "Savings");
    accounts[1].balance = 25000.00;
    strcpy(accounts[1].phone, "9876543210");
    strcpy(accounts[1].address, "Nagpur, Maharashtra");
    accounts[1].pin = 1234;

    // --- Account 3: Priya Patel ---
    accounts[2].acc_no = 985902;
    strcpy(accounts[2].name, "Priya Patel");
    strcpy(accounts[2].acc_type, "Savings");
    accounts[2].balance = 18000.00;
    strcpy(accounts[2].phone, "8765432109");
    strcpy(accounts[2].address, "Wardha, Maharashtra");
    accounts[2].pin = 1234;

    // --- Account 4: Amit Kumar ---
    accounts[3].acc_no = 985903;
    strcpy(accounts[3].name, "Amit Kumar");
    strcpy(accounts[3].acc_type, "Current");
    accounts[3].balance = 32000.00;
    strcpy(accounts[3].phone, "7654321098");
    strcpy(accounts[3].address, "Balaghat, MP");
    accounts[3].pin = 1234;

    account_count = 4;

    // Add opening transactions for demo accounts
    addTransaction(985900, "Deposit", 9859000.00, 9859000.00, "Account Opening - Founder");
    addTransaction(985901, "Deposit", 25000.00, 25000.00, "Account Opening");
    addTransaction(985902, "Deposit", 18000.00, 18000.00, "Account Opening");
    addTransaction(985903, "Deposit", 32000.00, 32000.00, "Account Opening");
}

// Save everything (called before exit)
void saveData() {
    saveAccounts();
    saveTransactions();
}

// Save only accounts in accounts.dat file
void saveAccounts() {
    FILE *fp = fopen("accounts.dat", "wb");
    if (fp == NULL) {
        printf(RED "  Error: Cannot save accounts file!\n" RESET);
        return;
    }
    fwrite(&account_count, sizeof(int), 1, fp);
    fwrite(accounts, sizeof(Account), account_count, fp);
    fclose(fp);
}

// Save only transactions in transactions.dat file
void saveTransactions() {
    FILE *fp = fopen("transactions.dat", "wb");
    if (fp == NULL) {
        printf(RED "  Error: Cannot save transactions file!\n" RESET);
        return;
    }
    fwrite(&trans_count, sizeof(int), 1, fp);
    fwrite(transactions, sizeof(Transaction), trans_count, fp);
    fclose(fp);
}

/* ============================================================
 *  HELPER FUNCTIONS
 * ============================================================ */

// Find account index by account number. Returns -1 if not found.
int findAccount(int acc_no) {
    for (int i = 0; i < account_count; i++) {
        if (accounts[i].acc_no == acc_no) {
            return i;  // found, return position
        }
    }
    return -1;  // not found
}

// Generate next account number automatically (985900, 985901, 985902...)
int generateAccountNumber() {
    if (account_count == 0) return START_ACC_NO;

    int max_no = START_ACC_NO;
    for (int i = 0; i < account_count; i++) {
        if (accounts[i].acc_no > max_no) {
            max_no = accounts[i].acc_no;
        }
    }
    return max_no + 1;
}

// Get current date & time as string like "29-Nov-2025 10:30 AM"
void getCurrentDateTime(char *buffer) {
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    // Format: 29-Nov-2025 10:30
    strftime(buffer, 30, "%d-%b-%Y %I:%M %p", t);
}

// Add a new transaction record in history
void addTransaction(int acc_no, char *type, float amount, float bal_after, char *desc) {
    if (trans_count >= MAX_TRANSACTIONS) {
        printf(YELLOW "  Warning: Transaction history is full!\n" RESET);
        return;
    }

    transactions[trans_count].acc_no = acc_no;
    strcpy(transactions[trans_count].type, type);
    transactions[trans_count].amount = amount;
    transactions[trans_count].balance_after = bal_after;
    strcpy(transactions[trans_count].description, desc);
    getCurrentDateTime(transactions[trans_count].date);

    trans_count++;
}

// Clear screen - works on both Windows and Linux
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    if (getenv("TERM") != NULL) {
        system("clear");
    } else {
        printf("\033[2J\033[H");
    }
#endif
}

// Print a horizontal line like ========== or ----------
void printLine(char ch, int len) {
    for (int i = 0; i < len; i++) printf("%c", ch);
    printf("\n");
}

// Print a nice header box for every screen
void printHeader(char *title) {
    clearScreen();
    printf(CYAN BOLD);
    printLine('=', 70);
    printf("                             MURLI BANK\n");
    printLine('=', 70);
    printf(RESET);
    printf(YELLOW BOLD "  %s\n" RESET, title);
    printf(CYAN);
    printLine('-', 70);
    printf(RESET);
}

// Wait for user to press Enter before going back to menu
void pressEnterToContinue() {
    printf("\n  Press Enter to go back to main menu...");
    getchar();
}

/* ============================================================
 *  MAIN MENU
 * ============================================================ */
void displayMenu() {
    clearScreen();

    // Welcome banner - Murli Bank
    printf(CYAN BOLD);
    printLine('=', 70);
    printf("                             MURLI BANK\n");
    printf("                       Bank Management System\n");
    printf("                        (Last Year Project)\n");
    printLine('=', 70);
    printf(RESET);

    printf(GREEN "  Welcome to Murli Bank! | Founder: Murli Bangre\n" RESET);
    printf(YELLOW "  Total Accounts in System : %d\n" RESET, account_count);
    printf(CYAN);
    printLine('-', 70);
    printf(RESET);

    printf(BOLD "  MAIN MENU\n" RESET);
    printf("   1. Create New Account          7. Search Account\n");
    printf("   2. Deposit Money               8. Update Account Details\n");
    printf("   3. Withdraw Money              9. Close / Delete Account\n");
    printf("   4. Transfer Money             10. Transaction History (Statement)\n");
    printf("   5. Check Balance              11. Calculate Interest\n");
    printf("   6. View All Accounts          12. Save & Exit\n");

    printf(CYAN);
    printLine('-', 70);
    printf(RESET);
}

/* ============================================================
 *  1. CREATE NEW ACCOUNT
 *  Customer gives name, account type, phone, address, PIN
 *  and initial deposit. Account number is auto generated.
 * ============================================================ */
void createAccount() {
    printHeader("CREATE NEW ACCOUNT");

    // Check if array is full
    if (account_count >= MAX_ACCOUNTS) {
        printf(RED "  Sorry! Maximum account limit reached (%d).\n" RESET, MAX_ACCOUNTS);
        pressEnterToContinue();
        return;
    }

    Account newAcc;

    // Generate account number automatically
    newAcc.acc_no = generateAccountNumber();

    printf("  Account Number (Auto) : %d\n\n", newAcc.acc_no);

    // --- Customer Name ---
    printf("  Enter Customer Name : ");
    fgets(newAcc.name, sizeof(newAcc.name), stdin);
    newAcc.name[strcspn(newAcc.name, "\n")] = '\0';  // remove newline

    // --- Account Type ---
    int typeChoice;
    printf("\n  Select Account Type:\n");
    printf("    1. Savings Account\n");
    printf("    2. Current Account\n");
    printf("  Enter choice (1 or 2) : ");
    scanf("%d", &typeChoice);
    getchar();

    if (typeChoice == 1) strcpy(newAcc.acc_type, "Savings");
    else if (typeChoice == 2) strcpy(newAcc.acc_type, "Current");
    else {
        printf(RED "\n  Invalid choice! Defaulting to Savings Account.\n" RESET);
        strcpy(newAcc.acc_type, "Savings");
    }

    // --- Phone Number ---
    printf("\n  Enter Mobile Number (10 digits) : ");
    fgets(newAcc.phone, sizeof(newAcc.phone), stdin);
    newAcc.phone[strcspn(newAcc.phone, "\n")] = '\0';

    // Basic phone validation - must be 10 digits
    if (strlen(newAcc.phone) != 10) {
        printf(YELLOW "  Warning: Phone number should be 10 digits. Please enter again.\n" RESET);
        printf("  Enter Mobile Number : ");
        fgets(newAcc.phone, sizeof(newAcc.phone), stdin);
        newAcc.phone[strcspn(newAcc.phone, "\n")] = '\0';
    }

    // --- Address ---
    printf("\n  Enter Address : ");
    fgets(newAcc.address, sizeof(newAcc.address), stdin);
    newAcc.address[strcspn(newAcc.address, "\n")] = '\0';

    // --- PIN (4 digit) ---
    printf("\n  Set 4-Digit PIN for your account : ");
    scanf("%d", &newAcc.pin);
    getchar();

    if (newAcc.pin < 1000 || newAcc.pin > 9999) {
        printf(YELLOW "  Warning: PIN should be 4 digits. Setting default PIN 1234.\n" RESET);
        newAcc.pin = 1234;
    }

    // --- Initial Deposit ---
    printf("\n  Enter Initial Deposit Amount (Rs.) : ");
    scanf("%f", &newAcc.balance);
    getchar();

    // Minimum balance check for Savings account
    if (strcmp(newAcc.acc_type, "Savings") == 0 && newAcc.balance < MIN_BALANCE) {
        printf(YELLOW "\n  Note: Minimum balance for Savings is Rs.%d.\n", MIN_BALANCE);
        printf("  Please enter at least Rs.%d to open account.\n", MIN_BALANCE);
        printf("  Enter amount again : ");
        scanf("%f", &newAcc.balance);
        getchar();
    }

    if (newAcc.balance < 0) {
        printf(RED "\n  Amount cannot be negative! Account creation cancelled.\n" RESET);
        pressEnterToContinue();
        return;
    }

    // Save the new account in array
    accounts[account_count] = newAcc;
    account_count++;

    // Add opening balance transaction in history
    addTransaction(newAcc.acc_no, "Deposit", newAcc.balance, newAcc.balance, "Account Opening");

    // Save immediately so data is not lost
    saveData();

    // --- Success Message with account details ---
    printf(GREEN "\n  ============================================\n" RESET);
    printf(GREEN "     Account Created Successfully!\n" RESET);
    printf(GREEN "  ============================================\n" RESET);
    printf("  Account Number : %d\n", newAcc.acc_no);
    printf("  Customer Name  : %s\n", newAcc.name);
    printf("  Account Type   : %s\n", newAcc.acc_type);
    printf("  Balance        : Rs.%.2f\n", newAcc.balance);
    printf(YELLOW "\n  Please note down your Account Number & PIN.\n" RESET);
    printf(YELLOW "  You will need them for all future transactions.\n" RESET);

    pressEnterToContinue();
}

/* ============================================================
 *  2. DEPOSIT MONEY
 * ============================================================ */
void depositMoney() {
    printHeader("DEPOSIT MONEY");

    int acc_no;
    printf("  Enter Account Number : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found! Please check account number.\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("  Account Holder : %s\n", accounts[idx].name);

    float amount;
    printf("\n  Enter Deposit Amount (Rs.) : ");
    scanf("%f", &amount);
    getchar();

    if (amount <= 0) {
        printf(RED "\n  Amount must be greater than zero!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // Add amount to balance
    accounts[idx].balance += amount;

    // Record in transaction history
    addTransaction(acc_no, "Deposit", amount, accounts[idx].balance, "Cash Deposit");

    // Save data
    saveData();

    printf(GREEN "\n  Deposit Successful!\n" RESET);
    printf("  Deposited Amount : Rs.%.2f\n", amount);
    printf("  New Balance      : Rs.%.2f\n", accounts[idx].balance);

    pressEnterToContinue();
}

/* ============================================================
 *  3. WITHDRAW MONEY
 *  PIN verification is done for security.
 * ============================================================ */
void withdrawMoney() {
    printHeader("WITHDRAW MONEY");

    int acc_no;
    printf("  Enter Account Number : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // PIN verification
    int pin;
    printf("  Enter 4-Digit PIN : ");
    scanf("%d", &pin);
    getchar();

    if (pin != accounts[idx].pin) {
        printf(RED "\n  Wrong PIN! Withdrawal denied for security.\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("  Account Holder : %s\n", accounts[idx].name);
    printf("  Current Balance: Rs.%.2f\n", accounts[idx].balance);

    float amount;
    printf("\n  Enter Withdrawal Amount (Rs.) : ");
    scanf("%f", &amount);
    getchar();

    if (amount <= 0) {
        printf(RED "\n  Amount must be greater than zero!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // Check sufficient balance
    if (amount > accounts[idx].balance) {
        printf(RED "\n  Insufficient Balance! You cannot withdraw Rs.%.2f\n" RESET, amount);
        printf("  Available Balance : Rs.%.2f\n", accounts[idx].balance);
        pressEnterToContinue();
        return;
    }

    // Minimum balance check for Savings
    if (strcmp(accounts[idx].acc_type, "Savings") == 0 &&
        (accounts[idx].balance - amount) < MIN_BALANCE) {
        printf(YELLOW "\n  Warning: Balance will go below minimum Rs.%d!\n", MIN_BALANCE);
        printf("  Are you sure? (y/n) : ");
        char ans;
        scanf(" %c", &ans);
        getchar();
        if (ans != 'y' && ans != 'Y') {
            printf("  Withdrawal cancelled.\n");
            pressEnterToContinue();
            return;
        }
    }

    // Deduct amount
    accounts[idx].balance -= amount;

    addTransaction(acc_no, "Withdrawal", amount, accounts[idx].balance, "Cash Withdrawal");
    saveData();

    printf(GREEN "\n  Withdrawal Successful!\n" RESET);
    printf("  Withdrawn Amount : Rs.%.2f\n", amount);
    printf("  Remaining Balance: Rs.%.2f\n", accounts[idx].balance);

    pressEnterToContinue();
}

/* ============================================================
 *  4. TRANSFER MONEY (Account to Account)
 * ============================================================ */
void transferMoney() {
    printHeader("TRANSFER MONEY");

    int from_acc, to_acc;
    float amount;

    // --- Sender Account ---
    printf("  Enter Sender Account Number : ");
    scanf("%d", &from_acc);
    getchar();

    int from_idx = findAccount(from_acc);
    if (from_idx == -1) {
        printf(RED "\n  Sender account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // PIN verification for sender
    int pin;
    printf("  Enter Sender PIN : ");
    scanf("%d", &pin);
    getchar();

    if (pin != accounts[from_idx].pin) {
        printf(RED "\n  Wrong PIN! Transfer denied.\n" RESET);
        pressEnterToContinue();
        return;
    }

    // --- Receiver Account ---
    printf("\n  Enter Receiver Account Number : ");
    scanf("%d", &to_acc);
    getchar();

    int to_idx = findAccount(to_acc);
    if (to_idx == -1) {
        printf(RED "\n  Receiver account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    if (from_acc == to_acc) {
        printf(RED "\n  Sender and Receiver cannot be same account!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("\n  From : %s (Acc: %d) - Rs.%.2f\n", accounts[from_idx].name, from_acc, accounts[from_idx].balance);
    printf("  To   : %s (Acc: %d)\n", accounts[to_idx].name, to_acc);

    printf("\n  Enter Transfer Amount (Rs.) : ");
    scanf("%f", &amount);
    getchar();

    if (amount <= 0) {
        printf(RED "\n  Amount must be greater than zero!\n" RESET);
        pressEnterToContinue();
        return;
    }

    if (amount > accounts[from_idx].balance) {
        printf(RED "\n  Insufficient Balance in sender account!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // Perform transfer
    accounts[from_idx].balance -= amount;
    accounts[to_idx].balance   += amount;

    // Record both sides in history
    char desc_from[60], desc_to[60];
    sprintf(desc_from, "Transfer to Acc %d", to_acc);
    sprintf(desc_to, "Received from Acc %d", from_acc);

    addTransaction(from_acc, "Transfer", amount, accounts[from_idx].balance, desc_from);
    addTransaction(to_acc, "Transfer", amount, accounts[to_idx].balance, desc_to);

    saveData();

    printf(GREEN "\n  Transfer Successful!\n" RESET);
    printf("  Amount Transferred : Rs.%.2f\n", amount);
    printf("  Sender New Balance : Rs.%.2f\n", accounts[from_idx].balance);
    printf("  Receiver New Balance: Rs.%.2f\n", accounts[to_idx].balance);

    pressEnterToContinue();
}

/* ============================================================
 *  5. CHECK BALANCE
 * ============================================================ */
void checkBalance() {
    printHeader("CHECK BALANCE");

    int acc_no;
    printf("  Enter Account Number : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf(GREEN "\n  ============================================\n" RESET);
    printf("  Account Number : %d\n", accounts[idx].acc_no);
    printf("  Customer Name  : %s\n", accounts[idx].name);
    printf("  Account Type   : %s\n", accounts[idx].acc_type);
    printf("  Mobile         : %s\n", accounts[idx].phone);
    printf("  Address        : %s\n", accounts[idx].address);
    printf(YELLOW BOLD "  Current Balance : Rs.%.2f\n" RESET, accounts[idx].balance);
    printf(GREEN "  ============================================\n" RESET);

    pressEnterToContinue();
}

/* ============================================================
 *  6. DISPLAY ALL ACCOUNTS
 *  Shows complete list in table format (for admin / bank staff)
 * ============================================================ */
void displayAllAccounts() {
    printHeader("ALL ACCOUNTS LIST");

    if (account_count == 0) {
        printf(YELLOW "\n  No accounts found in the system.\n" RESET);
        printf("  Please create a new account first (Option 1).\n");
        pressEnterToContinue();
        return;
    }

    // Table header
    printf(BOLD "  %-10s %-20s %-12s %-12s %-12s\n" RESET, "Acc No", "Name", "Type", "Phone", "Balance");
    printf(CYAN);
    printLine('-', 70);
    printf(RESET);

    float total_balance = 0;
    for (int i = 0; i < account_count; i++) {
        printf("  %-10d %-20s %-12s %-12s Rs.%.2f\n",
               accounts[i].acc_no,
               accounts[i].name,
               accounts[i].acc_type,
               accounts[i].phone,
               accounts[i].balance);
        total_balance += accounts[i].balance;
    }

    printf(CYAN);
    printLine('-', 70);
    printf(RESET);
    printf(YELLOW BOLD "  Total Accounts : %d\n" RESET, account_count);
    printf(YELLOW BOLD "  Total Bank Balance : Rs.%.2f\n" RESET, total_balance);

    pressEnterToContinue();
}

/* ============================================================
 *  7. SEARCH ACCOUNT
 *  Search by Account Number or by Name
 * ============================================================ */
void searchAccount() {
    printHeader("SEARCH ACCOUNT");

    int choice;
    printf("  Search by:\n");
    printf("    1. Account Number\n");
    printf("    2. Customer Name\n");
    printf("  Enter choice : ");
    scanf("%d", &choice);
    getchar();

    if (choice == 1) {
        int acc_no;
        printf("\n  Enter Account Number : ");
        scanf("%d", &acc_no);
        getchar();

        int idx = findAccount(acc_no);
        if (idx == -1) {
            printf(RED "\n  No account found with number %d\n" RESET, acc_no);
        } else {
            printf(GREEN "\n  Account Found!\n" RESET);
            printf("  Account Number : %d\n", accounts[idx].acc_no);
            printf("  Customer Name  : %s\n", accounts[idx].name);
            printf("  Account Type   : %s\n", accounts[idx].acc_type);
            printf("  Phone          : %s\n", accounts[idx].phone);
            printf("  Address        : %s\n", accounts[idx].address);
            printf("  Balance        : Rs.%.2f\n", accounts[idx].balance);
        }
    }
    else if (choice == 2) {
        char search_name[50];
        printf("\n  Enter Customer Name to search : ");
        fgets(search_name, sizeof(search_name), stdin);
        search_name[strcspn(search_name, "\n")] = '\0';

        int found = 0;
        // Convert search name to lowercase for case-insensitive search
        for (int i = 0; search_name[i]; i++) search_name[i] = tolower(search_name[i]);

        printf("\n  Search Results:\n");
        for (int i = 0; i < account_count; i++) {
            char acc_name[50];
            strcpy(acc_name, accounts[i].name);
            for (int j = 0; acc_name[j]; j++) acc_name[j] = tolower(acc_name[j]);

            // strstr checks if search name is part of account name
            if (strstr(acc_name, search_name) != NULL) {
                printf("  -> Acc No: %d | Name: %s | Type: %s | Balance: Rs.%.2f\n",
                       accounts[i].acc_no, accounts[i].name,
                       accounts[i].acc_type, accounts[i].balance);
                found = 1;
            }
        }

        if (!found) {
            printf(RED "\n  No account found with name containing '%s'\n" RESET, search_name);
        }
    }
    else {
        printf(RED "\n  Invalid choice!\n" RESET);
    }

    pressEnterToContinue();
}

/* ============================================================
 *  8. UPDATE ACCOUNT DETAILS
 *  Customer can update Name, Phone, Address or PIN
 * ============================================================ */
void updateAccount() {
    printHeader("UPDATE ACCOUNT DETAILS");

    int acc_no;
    printf("  Enter Account Number : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("  Current Details:\n");
    printf("  Name    : %s\n", accounts[idx].name);
    printf("  Phone   : %s\n", accounts[idx].phone);
    printf("  Address : %s\n", accounts[idx].address);
    printf("  PIN     : ****\n");

    int choice;
    printf("\n  What do you want to update?\n");
    printf("    1. Name\n");
    printf("    2. Phone Number\n");
    printf("    3. Address\n");
    printf("    4. PIN\n");
    printf("  Enter choice : ");
    scanf("%d", &choice);
    getchar();

    switch (choice) {
        case 1:
            printf("\n  Enter New Name : ");
            fgets(accounts[idx].name, sizeof(accounts[idx].name), stdin);
            accounts[idx].name[strcspn(accounts[idx].name, "\n")] = '\0';
            printf(GREEN "  Name updated successfully!\n" RESET);
            break;
        case 2:
            printf("\n  Enter New Phone Number : ");
            fgets(accounts[idx].phone, sizeof(accounts[idx].phone), stdin);
            accounts[idx].phone[strcspn(accounts[idx].phone, "\n")] = '\0';
            printf(GREEN "  Phone number updated successfully!\n" RESET);
            break;
        case 3:
            printf("\n  Enter New Address : ");
            fgets(accounts[idx].address, sizeof(accounts[idx].address), stdin);
            accounts[idx].address[strcspn(accounts[idx].address, "\n")] = '\0';
            printf(GREEN "  Address updated successfully!\n" RESET);
            break;
        case 4:
            printf("\n  Enter New 4-Digit PIN : ");
            scanf("%d", &accounts[idx].pin);
            getchar();
            printf(GREEN "  PIN updated successfully!\n" RESET);
            break;
        default:
            printf(RED "\n  Invalid choice!\n" RESET);
    }

    saveData();
    pressEnterToContinue();
}

/* ============================================================
 *  9. CLOSE / DELETE ACCOUNT
 *  Account can be deleted only if balance is zero.
 *  This is a safety rule in real banks also.
 * ============================================================ */
void deleteAccount() {
    printHeader("CLOSE ACCOUNT");

    int acc_no;
    printf("  Enter Account Number to close : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("  Account Holder : %s\n", accounts[idx].name);
    printf("  Current Balance: Rs.%.2f\n", accounts[idx].balance);

    // Account cannot be closed if money is left
    if (accounts[idx].balance > 0) {
        printf(RED "\n  Cannot close account! Balance is not zero.\n" RESET);
        printf("  Please withdraw all money first, then close account.\n");
        pressEnterToContinue();
        return;
    }

    // Confirmation before deleting
    printf(YELLOW "\n  Are you sure you want to close this account? (y/n) : " RESET);
    char ans;
    scanf(" %c", &ans);
    getchar();

    if (ans != 'y' && ans != 'Y') {
        printf("  Account closure cancelled.\n");
        pressEnterToContinue();
        return;
    }

    // Shift all accounts one step left to fill the gap
    // Example: if we delete account at position 2,
    // then account at 3 moves to 2, 4 moves to 3 and so on.
    for (int i = idx; i < account_count - 1; i++) {
        accounts[i] = accounts[i + 1];
    }
    account_count--;

    saveData();

    printf(GREEN "\n  Account %d closed successfully!\n" RESET, acc_no);
    pressEnterToContinue();
}

/* ============================================================
 *  10. TRANSACTION HISTORY (MINI STATEMENT)
 * ============================================================ */
void showTransactionHistory() {
    printHeader("TRANSACTION HISTORY");

    int acc_no;
    printf("  Enter Account Number : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    printf("  Account Holder : %s\n", accounts[idx].name);
    printf("  Current Balance: Rs.%.2f\n", accounts[idx].balance);
    printf(CYAN);
    printLine('-', 70);
    printf(RESET);

    // Table header
    printf(BOLD "  %-22s %-11s %-15s %-15s\n" RESET, "Date & Time", "Type", "Amount", "Balance");
    printf(CYAN);
    printLine('-', 70);
    printf(RESET);

    int found = 0;
    // Show transactions in reverse order (latest first)
    for (int i = trans_count - 1; i >= 0; i--) {
        if (transactions[i].acc_no == acc_no) {
            char amt_str[25], bal_str[25];
            snprintf(amt_str, sizeof(amt_str), "Rs.%.2f", transactions[i].amount);
            snprintf(bal_str, sizeof(bal_str), "Rs.%.2f", transactions[i].balance_after);
            printf("  %-22s %-11s %-15s %-15s\n",
                   transactions[i].date,
                   transactions[i].type,
                   amt_str,
                   bal_str);
            found = 1;
        }
    }

    if (!found) {
        printf(YELLOW "\n  No transactions found for this account.\n" RESET);
    }

    pressEnterToContinue();
}

/* ============================================================
 *  11. CALCULATE INTEREST
 *  Savings account gets 4% interest per year.
 *  Formula: Interest = (Principal * Rate * Time) / 100
 * ============================================================ */
void calculateInterest() {
    printHeader("CALCULATE INTEREST");

    int acc_no;
    printf("  Enter Account Number : ");
    scanf("%d", &acc_no);
    getchar();

    int idx = findAccount(acc_no);
    if (idx == -1) {
        printf(RED "\n  Account not found!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // Interest is only for Savings account
    if (strcmp(accounts[idx].acc_type, "Current") == 0) {
        printf(YELLOW "\n  Interest is not applicable for Current Account.\n" RESET);
        printf("  Only Savings Account gets %0.1f%% interest per year.\n", INTEREST_RATE);
        pressEnterToContinue();
        return;
    }

    float years;
    printf("  Account Holder : %s\n", accounts[idx].name);
    printf("  Current Balance: Rs.%.2f\n", accounts[idx].balance);
    printf("\n  Enter number of years : ");
    scanf("%f", &years);
    getchar();

    if (years <= 0) {
        printf(RED "\n  Years must be greater than zero!\n" RESET);
        pressEnterToContinue();
        return;
    }

    // Simple Interest Formula
    float interest = (accounts[idx].balance * INTEREST_RATE * years) / 100;
    float total = accounts[idx].balance + interest;

    printf(GREEN "\n  ============================================\n" RESET);
    printf("  Principal Amount : Rs.%.2f\n", accounts[idx].balance);
    printf("  Interest Rate    : %.1f%% per year\n", INTEREST_RATE);
    printf("  Time Period      : %.1f years\n", years);
    printf("  Interest Earned  : Rs.%.2f\n", interest);
    printf(YELLOW BOLD "  Total Amount     : Rs.%.2f\n" RESET, total);
    printf(GREEN "  ============================================\n" RESET);

    // Ask if customer wants to add interest to account
    printf("\n  Do you want to add this interest to your account? (y/n) : ");
    char ans;
    scanf(" %c", &ans);
    getchar();

    if (ans == 'y' || ans == 'Y') {
        accounts[idx].balance += interest;
        addTransaction(acc_no, "Interest", interest, accounts[idx].balance, "Interest Credited");
        saveData();
        printf(GREEN "\n  Interest Rs.%.2f added to your account!\n" RESET, interest);
        printf("  New Balance : Rs.%.2f\n", accounts[idx].balance);
    } else {
        printf("  Interest not added. You can add it later anytime.\n");
    }

    pressEnterToContinue();
}

/*
 * ============================================================
 *  END OF PROGRAM
 * ============================================================
 *  How to compile:
 *    gcc bank_management.c -o bank_management
 *
 *  How to run:
 *    ./bank_management        (Linux / Mac)
 *    bank_management.exe      (Windows)
 *
 *  Data files created automatically:
 *    accounts.dat     - stores all account details
 *    transactions.dat - stores all transaction history
 *
 *  Note: Do not delete .dat files if you want to keep data.
 *        Delete them to start fresh with empty database.
 * ============================================================
 */

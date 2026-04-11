/*
====================================================
    BANK MANAGEMENT SYSTEM
    DSA Concepts: Linked List, Stack, Array, Switch-Case
    Level: 1st Year B.Tech CSE
    Language: C++
====================================================
*/

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// ====================================================
// DSA CONCEPT 1: STACK - Transaction History
// ====================================================
struct Transaction {
    string type;       // "Deposit" or "Withdrawal"
    float amount;
    string date;
    Transaction* next; // Stack uses pointer (linked structure)
};

class TransactionStack {
private:
    Transaction* top;
    int size;
public:
    TransactionStack() {
        top = NULL;
        size = 0;
    }

    // PUSH - add new transaction
    void push(string type, float amount, string date) {
        Transaction* newTrans = new Transaction();
        newTrans->type = type;
        newTrans->amount = amount;
        newTrans->date = date;
        newTrans->next = top;
        top = newTrans;
        size++;
    }

    // DISPLAY - show all transactions
    void display() {
        if (top == NULL) {
            cout << "  No transactions found!\n";
            return;
        }
        Transaction* temp = top;
        int count = 1;
        while (temp != NULL) {
            cout << "  " << count << ". " << temp->type
                 << " | Rs. " << fixed << setprecision(2) << temp->amount
                 << " | Date: " << temp->date << "\n";
            temp = temp->next;
            count++;
        }
    }

    bool isEmpty() { return top == NULL; }
};


// ====================================================
// DSA CONCEPT 2: LINKED LIST - Account Storage
// ====================================================
struct Account {
    int accountNumber;
    string holderName;
    string password;
    float balance;
    TransactionStack history; // Each account has its own stack
    Account* next;            // Linked List pointer
};

class BankLinkedList {
private:
    Account* head;
    int totalAccounts;

public:
    BankLinkedList() {
        head = NULL;
        totalAccounts = 0;
    }

    // -----------------------------------------------
    // Generate unique account number
    // -----------------------------------------------
    int generateAccountNumber() {
        return 1000 + totalAccounts + 1;
    }

    // -----------------------------------------------
    // CREATE ACCOUNT - Add node to Linked List
    // -----------------------------------------------
    void createAccount(string name, string password, float initialDeposit) {
        Account* newAccount = new Account();
        newAccount->accountNumber = generateAccountNumber();
        newAccount->holderName = name;
        newAccount->password = password;
        newAccount->balance = initialDeposit;
        newAccount->next = NULL;

        // Add initial deposit to history
        newAccount->history.push("Initial Deposit", initialDeposit, "2024-01-01");

        // Insert at end of linked list
        if (head == NULL) {
            head = newAccount;
        } else {
            Account* temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newAccount;
        }

        totalAccounts++;
        cout << "\n  ✓ Account Created Successfully!\n";
        cout << "  Account Number : " << newAccount->accountNumber << "\n";
        cout << "  Account Holder : " << newAccount->holderName << "\n";
        cout << "  Initial Balance: Rs. " << fixed << setprecision(2) << newAccount->balance << "\n";
    }

    // -----------------------------------------------
    // SEARCH ACCOUNT - Traverse Linked List (Linear Search)
    // -----------------------------------------------
    Account* searchAccount(int accNo) {
        Account* temp = head;
        while (temp != NULL) {
            if (temp->accountNumber == accNo) {
                return temp;
            }
            temp = temp->next;
        }
        return NULL; // Not found
    }

    // -----------------------------------------------
    // LOGIN - Search + Password Verify
    // -----------------------------------------------
    Account* login(int accNo, string password) {
        Account* acc = searchAccount(accNo);
        if (acc == NULL) {
            cout << "\n  ✗ Account not found!\n";
            return NULL;
        }
        if (acc->password != password) {
            cout << "\n  ✗ Wrong password!\n";
            return NULL;
        }
        return acc;
    }

    // -----------------------------------------------
    // DEPOSIT - Update balance + Push to Stack
    // -----------------------------------------------
    void deposit(Account* acc, float amount, string date) {
        if (amount <= 0) {
            cout << "\n  ✗ Invalid amount!\n";
            return;
        }
        acc->balance += amount;
        acc->history.push("Deposit", amount, date);
        cout << "\n  ✓ Rs. " << fixed << setprecision(2) << amount << " deposited successfully!\n";
        cout << "  New Balance: Rs. " << acc->balance << "\n";
    }

    // -----------------------------------------------
    // WITHDRAWAL - Check balance + Update + Push to Stack
    // -----------------------------------------------
    void withdraw(Account* acc, float amount, string date) {
        if (amount <= 0) {
            cout << "\n  ✗ Invalid amount!\n";
            return;
        }
        if (amount > acc->balance) {
            cout << "\n  ✗ Insufficient balance!\n";
            cout << "  Available Balance: Rs. " << fixed << setprecision(2) << acc->balance << "\n";
            return;
        }
        acc->balance -= amount;
        acc->history.push("Withdrawal", amount, date);
        cout << "\n  ✓ Rs. " << fixed << setprecision(2) << amount << " withdrawn successfully!\n";
        cout << "  Remaining Balance: Rs. " << acc->balance << "\n";
    }

    // -----------------------------------------------
    // BALANCE INQUIRY
    // -----------------------------------------------
    void checkBalance(Account* acc) {
        cout << "\n  Account Number : " << acc->accountNumber << "\n";
        cout << "  Account Holder : " << acc->holderName << "\n";
        cout << "  Current Balance: Rs. " << fixed << setprecision(2) << acc->balance << "\n";
    }

    // -----------------------------------------------
    // DSA CONCEPT 3: ARRAY - Display all accounts
    // -----------------------------------------------
    void displayAllAccounts() {
        if (head == NULL) {
            cout << "\n  No accounts found!\n";
            return;
        }
        // Store accounts in array for display
        Account* accounts[100];
        int count = 0;
        Account* temp = head;
        while (temp != NULL) {
            accounts[count++] = temp;
            temp = temp->next;
        }
        cout << "\n  Total Accounts: " << count << "\n";
        cout << "  " << string(50, '-') << "\n";
        cout << "  " << left << setw(12) << "Acc No."
             << setw(20) << "Holder Name"
             << setw(15) << "Balance" << "\n";
        cout << "  " << string(50, '-') << "\n";
        for (int i = 0; i < count; i++) {
            cout << "  " << left << setw(12) << accounts[i]->accountNumber
                 << setw(20) << accounts[i]->holderName
                 << "Rs. " << fixed << setprecision(2) << accounts[i]->balance << "\n";
        }
    }
};


// ====================================================
// HELPER FUNCTIONS
// ====================================================
void printHeader() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════╗\n";
    cout << "  ║       BANK MANAGEMENT SYSTEM         ║\n";
    cout << "  ║     DSA Project - 1st Year CSE       ║\n";
    cout << "  ╚══════════════════════════════════════╝\n";
}

void printLine() {
    cout << "  " << string(40, '─') << "\n";
}

string getDate() {
    return "2024-01-15"; // Static date for simplicity
}


// ====================================================
// MAIN FUNCTION - DSA CONCEPT 4: SWITCH-CASE Menu
// ====================================================
int main() {
    BankLinkedList bank;
    int choice;

    printHeader();

    // Add some demo accounts
    cout << "\n  Loading demo accounts...\n";
    bank.createAccount("Rahul Sharma", "rahul123", 5000);
    bank.createAccount("Priya Singh", "priya456", 10000);

    // -----------------------------------------------
    // MAIN MENU LOOP
    // -----------------------------------------------
    do {
        cout << "\n";
        printLine();
        cout << "  MAIN MENU\n";
        printLine();
        cout << "  1. Create New Account\n";
        cout << "  2. Login to Account\n";
        cout << "  3. Display All Accounts (Admin)\n";
        cout << "  0. Exit\n";
        printLine();
        cout << "  Enter choice: ";
        cin >> choice;

        // DSA: SWITCH-CASE for menu navigation
        switch (choice) {

            // ----------------------------------------
            case 1: { // CREATE ACCOUNT
                cout << "\n  --- Create New Account ---\n";
                string name, password;
                float deposit;
                cin.ignore();
                cout << "  Enter your name     : ";
                getline(cin, name);
                cout << "  Enter password      : ";
                cin >> password;
                cout << "  Initial deposit (Rs): ";
                cin >> deposit;
                bank.createAccount(name, password, deposit);
                break;
            }

            // ----------------------------------------
            case 2: { // LOGIN
                int accNo;
                string password;
                cout << "\n  --- Login ---\n";
                cout << "  Account Number: ";
                cin >> accNo;
                cout << "  Password      : ";
                cin >> password;

                Account* acc = bank.login(accNo, password);
                if (acc == NULL) break;

                cout << "\n  ✓ Login Successful! Welcome, " << acc->holderName << "!\n";

                // ACCOUNT MENU
                int accChoice;
                do {
                    cout << "\n";
                    printLine();
                    cout << "  ACCOUNT MENU - " << acc->holderName << "\n";
                    printLine();
                    cout << "  1. Deposit Money\n";
                    cout << "  2. Withdraw Money\n";
                    cout << "  3. Check Balance\n";
                    cout << "  4. Transaction History\n";
                    cout << "  0. Logout\n";
                    printLine();
                    cout << "  Enter choice: ";
                    cin >> accChoice;

                    switch (accChoice) {
                        case 1: { // DEPOSIT
                            float amount;
                            cout << "\n  Enter deposit amount (Rs): ";
                            cin >> amount;
                            bank.deposit(acc, amount, getDate());
                            break;
                        }
                        case 2: { // WITHDRAW
                            float amount;
                            cout << "\n  Enter withdrawal amount (Rs): ";
                            cin >> amount;
                            bank.withdraw(acc, amount, getDate());
                            break;
                        }
                        case 3: { // BALANCE
                            bank.checkBalance(acc);
                            break;
                        }
                        case 4: { // HISTORY (Stack display)
                            cout << "\n  --- Transaction History ---\n";
                            acc->history.display();
                            break;
                        }
                        case 0:
                            cout << "\n  Logged out successfully!\n";
                            break;
                        default:
                            cout << "\n  ✗ Invalid choice!\n";
                    }
                } while (accChoice != 0);
                break;
            }

            // ----------------------------------------
            case 3: { // DISPLAY ALL (Admin view - uses Array internally)
                cout << "\n  --- All Accounts ---\n";
                bank.displayAllAccounts();
                break;
            }

            case 0:
                cout << "\n  Thank you for using Bank Management System!\n";
                cout << "  Goodbye! 👋\n\n";
                break;

            default:
                cout << "\n  ✗ Invalid choice! Try again.\n";
        }

    } while (choice != 0);

    return 0;
}

/*
====================================================
HOW TO COMPILE AND RUN:
  g++ bank_management_system.cpp -o bank
  ./bank          (Linux/Mac)
  bank.exe        (Windows)

DSA CONCEPTS USED:
  1. LINKED LIST  - Account storage & traversal
  2. STACK        - Transaction history (LIFO)
  3. ARRAY        - Display all accounts
  4. SWITCH-CASE  - Menu navigation

====================================================
*/

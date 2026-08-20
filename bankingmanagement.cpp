#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Account Class encapsulating bank account properties and methods
class Account {
private:
    int accountNumber;
    string accountHolderName;
    string accountType;
    double balance;

public:
    Account() : accountNumber(0), accountHolderName(""), accountType(""), balance(0.0) {}

    Account(int accNum, string name, string type, double initialBalance)
        : accountNumber(accNum), accountHolderName(name), accountType(type), balance(initialBalance) {}

    // Getters
    int getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    string getAccountType() const { return accountType; }
    double getBalance() const { return balance; }

    // Core Banking Operations
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\nDeposit successful! Updated Balance: $" << fixed << setprecision(2) << balance << "\n";
        } else {
            cout << "\nInvalid deposit amount!\n";
        }
    }

    bool withdraw(double amount) {
        if (amount <= 0) {
            cout << "\nInvalid withdrawal amount!\n";
            return false;
        }
        if (amount > balance) {
            cout << "\nInsufficient balance! Current Balance: $" << fixed << setprecision(2) << balance << "\n";
            return false;
        }
        balance -= amount;
        cout << "\nWithdrawal successful! Remaining Balance: $" << fixed << setprecision(2) << balance << "\n";
        return true;
    }

    void displayAccountDetails() const {
        cout << "\n-------------------------------------\n";
        cout << "Account Number : " << accountNumber << "\n";
        cout << "Holder Name    : " << accountHolderName << "\n";
        cout << "Account Type   : " << accountType << "\n";
        cout << "Current Balance: $" << fixed << setprecision(2) << balance << "\n";
        cout << "-------------------------------------\n";
    }

    // File I/O Helper Methods
    void writeToFile(ofstream& outFile) const {
        outFile << accountNumber << "\n"
                << accountHolderName << "\n"
                << accountType << "\n"
                << balance << "\n";
    }

    bool readFromFile(ifstream& inFile) {
        if (inFile >> accountNumber) {
            inFile.ignore();
            getline(inFile, accountHolderName);
            getline(inFile, accountType);
            inFile >> balance;
            inFile.ignore();
            return true;
        }
        return false;
    }
};

// BankManager Class handling file persistence and UI flow
class BankManager {
private:
    const string fileName = "bank_accounts.txt";

    vector<Account> loadAllAccounts() {
        vector<Account> accounts;
        ifstream inFile(fileName);
        if (!inFile.is_open()) return accounts;

        Account acc;
        while (acc.readFromFile(inFile)) {
            accounts.push_back(acc);
        }
        inFile.close();
        return accounts;
    }

    void saveAllAccounts(const vector<Account>& accounts) {
        ofstream outFile(fileName, ios::trunc);
        if (!outFile.is_open()) {
            cout << "\nError opening system file for writing!\n";
            return;
        }
        for (const auto& acc : accounts) {
            acc.writeToFile(outFile);
        }
        outFile.close();
    }

public:
    void createAccount() {
        vector<Account> accounts = loadAllAccounts();
        int accNum;
        string name, type;
        double initialBalance;

        cout << "\n--- Create New Account ---\n";
        cout << "Enter Account Number: ";
        cin >> accNum;

        for (const auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum) {
                cout << "Error: Account number already exists!\n";
                return;
            }
        }

        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);

        cout << "Enter Account Type (Savings/Checking): ";
        getline(cin, type);

        cout << "Enter Initial Balance: $";
        cin >> initialBalance;

        if (initialBalance < 0) {
            cout << "Initial balance cannot be negative!\n";
            return;
        }

        Account newAcc(accNum, name, type, initialBalance);
        accounts.push_back(newAcc);
        saveAllAccounts(accounts);

        cout << "\nAccount created successfully!\n";
    }

    void depositMoney() {
        vector<Account> accounts = loadAllAccounts();
        if (accounts.empty()) {
            cout << "\nNo accounts found in system.\n";
            return;
        }

        int accNum;
        double amount;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        for (auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum) {
                cout << "Enter Deposit Amount: $";
                cin >> amount;
                acc.deposit(amount);
                saveAllAccounts(accounts);
                return;
            }
        }
        cout << "\nAccount not found!\n";
    }

    void withdrawMoney() {
        vector<Account> accounts = loadAllAccounts();
        if (accounts.empty()) {
            cout << "\nNo accounts found in system.\n";
            return;
        }

        int accNum;
        double amount;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        for (auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum) {
                cout << "Enter Withdrawal Amount: $";
                cin >> amount;
                if (acc.withdraw(amount)) {
                    saveAllAccounts(accounts);
                }
                return;
            }
        }
        cout << "\nAccount not found!\n";
    }

    void checkBalance() {
        vector<Account> accounts = loadAllAccounts();
        if (accounts.empty()) {
            cout << "\nNo accounts found in system.\n";
            return;
        }

        int accNum;
        cout << "\nEnter Account Number: ";
        cin >> accNum;

        for (const auto& acc : accounts) {
            if (acc.getAccountNumber() == accNum) {
                acc.displayAccountDetails();
                return;
            }
        }
        cout << "\nAccount not found!\n";
    }

    void displayAllAccounts() {
        vector<Account> accounts = loadAllAccounts();
        if (accounts.empty()) {
            cout << "\nNo accounts found in system.\n";
            return;
        }

        cout << "\n-----------------------------------------------------------------------\n";
        cout << left << setw(15) << "Acc Number"
             << setw(25) << "Holder Name"
             << setw(15) << "Type"
             << setw(15) << "Balance" << "\n";
        cout << "-----------------------------------------------------------------------\n";

        for (const auto& acc : accounts) {
            cout << left << setw(15) << acc.getAccountNumber()
                 << setw(25) << acc.getAccountHolderName()
                 << setw(15) << acc.getAccountType()
                 << "$" << fixed << setprecision(2) << setw(14) << acc.getBalance() << "\n";
        }
        cout << "-----------------------------------------------------------------------\n";
    }
};

int main() {
    BankManager bank;
    int choice;

    do {
        cout << "\n=====================================\n";
        cout << "      BANK MANAGEMENT SYSTEM         \n";
        cout << "=====================================\n";
        cout << "1. Open New Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance / Details\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "-------------------------------------\n";
        cout << "Enter choice (1-6): ";

        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number (1-6): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice) {
            case 1:
                bank.createAccount();
                break;
            case 2:
                bank.depositMoney();
                break;
            case 3:
                bank.withdrawMoney();
                break;
            case 4:
                bank.checkBalance();
                break;
            case 5:
                bank.displayAllAccounts();
                break;
            case 6:
                cout << "\nThank you for using Bank Management System. Goodbye!\n";
                break;
            default:
                cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 6);

    return 0;
}
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    char name[50];
    float balance;

public:
    // Create account
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accountNumber;
        cin.ignore();

        cout << "Enter Customer Name: ";
        cin.getline(name, 50);

        cout << "Enter Initial Balance: ";
        cin >> balance;

        cout << "\nAccount Created Successfully!\n";
    }

    // Display account
    void displayAccount() {
        cout << "\n---------------------------";
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nCustomer Name  : " << name;
        cout << "\nBalance         : " << balance;
        cout << "\n---------------------------\n";
    }

    // Deposit money
    void deposit() {
        float amount;
        cout << "\nEnter amount to deposit: ";
        cin >> amount;

        balance += amount;

        cout << "\nAmount Deposited Successfully!";
        cout << "\nUpdated Balance: " << balance << endl;
    }

    // Withdraw money
    void withdraw() {
        float amount;
        cout << "\nEnter amount to withdraw: ";
        cin >> amount;

        if (amount > balance) {
            cout << "\nInsufficient Balance!\n";
        } else {
            balance -= amount;
            cout << "\nWithdrawal Successful!";
            cout << "\nRemaining Balance: " << balance << endl;
        }
    }

    // Get account number
    int getAccountNumber() {
        return accountNumber;
    }

    // Get balance
    float getBalance() {
        return balance;
    }
};

// Create new account
void addAccount() {
    BankAccount acc;

    ofstream file("bank.dat", ios::binary | ios::app);

    acc.createAccount();

    file.write((char*)&acc, sizeof(acc));

    file.close();

    cout << "\nAccount saved in file successfully!\n";
}

// Display all accounts
void displayAllAccounts() {
    BankAccount acc;

    ifstream file("bank.dat", ios::binary);

    if (!file) {
        cout << "\nNo records found!\n";
        return;
    }

    while (file.read((char*)&acc, sizeof(acc))) {
        acc.displayAccount();
    }

    file.close();
}

// Search account
void searchAccount() {
    BankAccount acc;
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number to search: ";
    cin >> accNo;

    ifstream file("bank.dat", ios::binary);

    while (file.read((char*)&acc, sizeof(acc))) {
        if (acc.getAccountNumber() == accNo) {
            cout << "\nAccount Found!\n";
            acc.displayAccount();
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nAccount not found!\n";
    }

    file.close();
}

// Deposit operation
void depositMoney() {
    BankAccount acc;
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&acc, sizeof(acc))) {

        if (acc.getAccountNumber() == accNo) {

            acc.deposit();

            int pos = -1 * sizeof(acc);

            file.seekp(pos, ios::cur);

            file.write((char*)&acc, sizeof(acc));

            found = true;

            break;
        }
    }

    if (!found) {
        cout << "\nAccount not found!\n";
    }

    file.close();
}

// Withdraw operation
void withdrawMoney() {
    BankAccount acc;
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number: ";
    cin >> accNo;

    fstream file("bank.dat", ios::binary | ios::in | ios::out);

    while (file.read((char*)&acc, sizeof(acc))) {

        if (acc.getAccountNumber() == accNo) {

            acc.withdraw();

            int pos = -1 * sizeof(acc);

            file.seekp(pos, ios::cur);

            file.write((char*)&acc, sizeof(acc));

            found = true;

            break;
        }
    }

    if (!found) {
        cout << "\nAccount not found!\n";
    }

    file.close();
}

// Delete account
void deleteAccount() {
    BankAccount acc;
    int accNo;
    bool found = false;

    cout << "\nEnter Account Number to delete: ";
    cin >> accNo;

    ifstream file("bank.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while (file.read((char*)&acc, sizeof(acc))) {

        if (acc.getAccountNumber() != accNo) {
            temp.write((char*)&acc, sizeof(acc));
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    if (found) {
        cout << "\nAccount deleted successfully!\n";
    } else {
        cout << "\nAccount not found!\n";
    }
}

// Main menu
int main() {

    int choice;

    do {

        cout << "\n===================================";
        cout << "\n     BANK MANAGEMENT SYSTEM";
        cout << "\n===================================";

        cout << "\n1. Create Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Search Account";
        cout << "\n4. Deposit Money";
        cout << "\n5. Withdraw Money";
        cout << "\n6. Delete Account";
        cout << "\n7. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            addAccount();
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
            deleteAccount();
            break;

        case 7:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 7);

    return 0;
}

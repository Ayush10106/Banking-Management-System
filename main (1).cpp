#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Account {
    int accNo;
    string name;
    double balance;
};

vector<Account> accounts; // stores all accounts

int generateAccountNumber() {
    int base = 1000;
    for (auto &a : accounts)
        if (a.accNo >= base) base = a.accNo + 1;
    return base;
}

Account* findAccount(int accNo) {
    for (auto &a : accounts)
        if (a.accNo == accNo) return &a;
    return nullptr;
}

void createAccount() {
    string name;
    double initial;
    cout << "\nEnter customer name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter initial deposit amount: ";
    cin >> initial;

    if (initial < 0) {
        cout << "❌ Initial deposit cannot be negative.\n";
        return;
    }

    Account a;
    a.accNo = generateAccountNumber();
    a.name = name;
    a.balance = initial;
    accounts.push_back(a);

    cout << "✅ Account created successfully! Account Number: " << a.accNo << "\n";
}

void deposit() {
    int accNo;
    double amt;
    cout << "\nEnter account number: ";
    cin >> accNo;

    Account* a = findAccount(accNo);
    if (!a) {
        cout << "❌ Account not found.\n";
        return;
    }

    cout << "Enter amount to deposit: ";
    cin >> amt;
    if (amt <= 0) {
        cout << "❌ Amount must be positive.\n";
        return;
    }

    a->balance += amt;
    cout << "✅ Deposit successful! New Balance: " << fixed << setprecision(2) << a->balance << "\n";
}

void withdraw() {
    int accNo;
    double amt;
    cout << "\nEnter account number: ";
    cin >> accNo;

    Account* a = findAccount(accNo);
    if (!a) {
        cout << "❌ Account not found.\n";
        return;
    }

    cout << "Enter amount to withdraw: ";
    cin >> amt;
    if (amt <= 0) {
        cout << "❌ Amount must be positive.\n";
        return;
    }
    if (amt > a->balance) {
        cout << "❌ Insufficient balance! Current Balance: " << a->balance << "\n";
        return;
    }

    a->balance -= amt;
    cout << "✅ Withdrawal successful! New Balance: " << a->balance << "\n";
}

void transfer() {
    int fromAcc, toAcc;
    double amt;
    cout << "\nEnter sender account number: ";
    cin >> fromAcc;
    Account* sender = findAccount(fromAcc);
    if (!sender) {
        cout << "❌ Sender account not found.\n";
        return;
    }

    cout << "Enter receiver account number: ";
    cin >> toAcc;
    Account* receiver = findAccount(toAcc);
    if (!receiver) {
        cout << "❌ Receiver account not found.\n";
        return;
    }

    cout << "Enter amount to transfer: ";
    cin >> amt;
    if (amt <= 0) {
        cout << "❌ Amount must be positive.\n";
        return;
    }
    if (amt > sender->balance) {
        cout << "❌ Insufficient balance in sender account.\n";
        return;
    }

    sender->balance -= amt;
    receiver->balance += amt;

    cout << "✅ Transfer successful!\n";
    cout << "Sender Balance: " << sender->balance << " | Receiver Balance: " << receiver->balance << "\n";
}

void showAccount() {
    int accNo;
    cout << "\nEnter account number: ";
    cin >> accNo;

    Account* a = findAccount(accNo);
    if (!a) {
        cout << "❌ Account not found.\n";
        return;
    }

    cout << "\n--- Account Details ---\n";
    cout << "Account No : " << a->accNo << "\n";
    cout << "Name       : " << a->name << "\n";
    cout << "Balance    : " << fixed << setprecision(2) << a->balance << "\n";
}

void showAllAccounts() {
    if (accounts.empty()) {
        cout << "❌ No accounts available.\n";
        return;
    }

    cout << "\nAll Accounts:\n";
    cout << left << setw(10) << "AccNo" << setw(20) << "Name" << setw(12) << "Balance" << "\n";
    cout << "---------------------------------------------\n";
    for (auto &a : accounts) {
        cout << left << setw(10) << a.accNo << setw(20) << a.name << setw(12) << fixed << setprecision(2) << a.balance << "\n";
    }
}

int main() {
    int choice;
    do {
        cout << "\n====== 🏦 Simple Banking System ======\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Transfer Money\n";
        cout << "5. Show Account Details\n";
        cout << "6. Show All Accounts\n";
        cout << "0. Exit\n";
        cout << "-----------------------------------\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: transfer(); break;
            case 5: showAccount(); break;
            case 6: showAllAccounts(); break;
            case 0: cout << "💾 Exiting... Thank you!\n"; break;
            default: cout << "❌ Invalid choice. Try again.\n";
        }
    } while (choice != 0);

    return 0;
}                                                                                

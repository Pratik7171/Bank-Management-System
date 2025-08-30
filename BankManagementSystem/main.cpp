#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Account {
    int accNo;
    char name[50];
    double balance;
    int pin; // NEW: PIN for login

public:
    void createAccount();
    void showAccount() const;
    void modify();
    void deposit(double);
    void withdraw(double);
    int getAccNo() const { return accNo; }
    double getBalance() const { return balance; }
    int getPin() const { return pin; }
    void report() const;
};

void Account::createAccount() {
    cout << "\nEnter Account Number: ";
    cin >> accNo;
    cout << "Enter Account Holder Name: ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "Enter Initial Balance: ";
    cin >> balance;
    cout << "Set a 4-digit PIN: ";
    cin >> pin;
    cout << "\n✅ Account Created Successfully!\n";
}

void Account::showAccount() const {
    cout << "\nAccount Number: " << accNo;
    cout << "\nAccount Holder: " << name;
    cout << "\nBalance: " << balance << endl;
}

void Account::modify() {
    cout << "\nModify Account Holder Name: ";
    cin.ignore();
    cin.getline(name, 50);
    cout << "Modify Balance: ";
    cin >> balance;
    cout << "Modify PIN: ";
    cin >> pin;
}

void Account::deposit(double amount) { balance += amount; }
void Account::withdraw(double amount) { balance -= amount; }

void Account::report() const {
    cout << accNo << setw(10) << " " << name << setw(20) << balance << endl;
}

// --- FILE HANDLING FUNCTIONS ---
void saveAccount();
void displayAccount(int);
void modifyAccount(int);
void deleteAccount(int);
void displayAll();
void depositWithdraw(int, int, int); // extra parameter for PIN

// --- Authentication ---
bool userLogin(int accNo, int pin);
bool adminLogin();

// Create new account
void saveAccount() {
    Account ac;
    ofstream outFile("accounts.dat", ios::binary | ios::app);
    ac.createAccount();
    outFile.write(reinterpret_cast<char*>(&ac), sizeof(Account));
    outFile.close();
}

// Display account
void displayAccount(int n) {
    Account ac;
    bool found = false;
    ifstream inFile("accounts.dat", ios::binary);
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(Account))) {
        if (ac.getAccNo() == n) {
            ac.showAccount();
            found = true;
        }
    }
    inFile.close();
    if (!found) cout << "\n❌ Account not found!\n";
}

// Modify account
void modifyAccount(int n) {
    Account ac;
    fstream file("accounts.dat", ios::binary | ios::in | ios::out);
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&ac), sizeof(Account)) && !found) {
        if (ac.getAccNo() == n) {
            ac.showAccount();
            cout << "\nEnter New Details:\n";
            ac.modify();
            int pos = (-1) * static_cast<int>(sizeof(Account));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&ac), sizeof(Account));
            cout << "\n✅ Account Updated Successfully!\n";
            found = true;
        }
    }
    file.close();
    if (!found) cout << "\n❌ Account not found!\n";
}

// Delete account
void deleteAccount(int n) {
    Account ac;
    ifstream inFile("accounts.dat", ios::binary);
    ofstream outFile("temp.dat", ios::binary);
    bool found = false;
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(Account))) {
        if (ac.getAccNo() != n) {
            outFile.write(reinterpret_cast<char*>(&ac), sizeof(Account));
        } else found = true;
    }
    inFile.close();
    outFile.close();
    remove("accounts.dat");
    rename("temp.dat", "accounts.dat");
    if (found) cout << "\n✅ Account Deleted Successfully!\n";
    else cout << "\n❌ Account not found!\n";
}

// Display all accounts
void displayAll() {
    Account ac;
    ifstream inFile("accounts.dat", ios::binary);
    cout << "\n--- Account Holder List ---\n";
    cout << "AccNo       Name                 Balance\n";
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(Account))) {
        ac.report();
    }
    inFile.close();
}

// Deposit/Withdraw with PIN check
void depositWithdraw(int n, int option, int pin) {
    Account ac;
    fstream file("accounts.dat", ios::binary | ios::in | ios::out);
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&ac), sizeof(Account)) && !found) {
        if (ac.getAccNo() == n && ac.getPin() == pin) {
            ac.showAccount();
            double amt;
            if (option == 1) {
                cout << "\nEnter Amount to Deposit: ";
                cin >> amt;
                ac.deposit(amt);
            }
            if (option == 2) {
                cout << "\nEnter Amount to Withdraw: ";
                cin >> amt;
                if (amt > ac.getBalance()) {
                    cout << "\n❌ Insufficient Balance!\n";
                    return;
                }
                ac.withdraw(amt);
            }
            int pos = (-1) * static_cast<int>(sizeof(Account));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&ac), sizeof(Account));
            cout << "\n✅ Transaction Successful!\n";
            found = true;
        }
    }
    file.close();
    if (!found) cout << "\n❌ Invalid Account No or PIN!\n";
}

// --- LOGIN SYSTEM ---

bool userLogin(int accNo, int pin) {
    Account ac;
    ifstream inFile("accounts.dat", ios::binary);
    while (inFile.read(reinterpret_cast<char*>(&ac), sizeof(Account))) {
        if (ac.getAccNo() == accNo && ac.getPin() == pin) {
            return true;
        }
    }
    return false;
}

bool adminLogin() {
    string user, pass;
    cout << "\nEnter Admin Username: ";
    cin >> user;
    cout << "Enter Admin Password: ";
    cin >> pass;
    return (user == "admin" && pass == "1234"); // you can change it
}

// --- MAIN PROGRAM ---
int main() {
    int choice;
    do {
        cout << "\n--- Bank Management System ---\n";
        cout << "1. Admin Login\n";
        cout << "2. User Login\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            if (adminLogin()) {
                int opt, accNo;
                do {
                    cout << "\n--- Admin Panel ---\n";
                    cout << "1. Create Account\n";
                    cout << "2. Display All Accounts\n";
                    cout << "3. Modify Account\n";
                    cout << "4. Delete Account\n";
                    cout << "5. Back to Main Menu\n";
                    cout << "Enter choice: ";
                    cin >> opt;

                    switch(opt) {
                        case 1: saveAccount(); break;
                        case 2: displayAll(); break;
                        case 3: cout << "Enter Account No: "; cin >> accNo; modifyAccount(accNo); break;
                        case 4: cout << "Enter Account No: "; cin >> accNo; deleteAccount(accNo); break;
                        case 5: break;
                        default: cout << "⚠️ Invalid Option\n";
                    }
                } while (opt != 5);
            } else {
                cout << "\n❌ Invalid Admin Credentials!\n";
            }
        }
        else if (choice == 2) {
            int accNo, pin, opt;
            cout << "\nEnter Account No: ";
            cin >> accNo;
            cout << "Enter PIN: ";
            cin >> pin;
            if (userLogin(accNo, pin)) {
                do {
                    cout << "\n--- User Panel ---\n";
                    cout << "1. Deposit\n";
                    cout << "2. Withdraw\n";
                    cout << "3. Balance Enquiry\n";
                    cout << "4. Back to Main Menu\n";
                    cout << "Enter choice: ";
                    cin >> opt;

                    switch(opt) {
                        case 1: depositWithdraw(accNo, 1, pin); break;
                        case 2: depositWithdraw(accNo, 2, pin); break;
                        case 3: displayAccount(accNo); break;
                        case 4: break;
                        default: cout << "⚠️ Invalid Option\n";
                    }
                } while (opt != 4);
            } else {
                cout << "\n❌ Invalid Login!\n";
            }
        }
        else if (choice == 3) {
            cout << "\n🚪 Exiting...\n";
        }
        else {
            cout << "\n⚠️ Invalid Choice!\n";
        }
    } while (choice != 3);

    return 0;
}

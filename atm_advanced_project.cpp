#include <iostream>
#include <fstream>
#include <vector>
using namespace std;

class User {
public:
    string name;
    int pin;
    double balance;
    vector<string> history;

    User(string n, int p, double b) {
        name = n;
        pin = p;
        balance = b;
    }
};

class ATM {
private:
    vector<User> users;
    int currentUserIndex = -1;

public:
    ATM() {
        loadUsers();
    }

    // Load users from file
    void loadUsers() {
        ifstream file("users.txt");
        if (!file) {
            // Default users
            users.push_back(User("Ravi", 1234, 5000));
            users.push_back(User("Amit", 1111, 3000));
            users.push_back(User("Neha", 2222, 7000));
            return;
        }

        string name;
        int pin;
        double balance;
        while (file >> name >> pin >> balance) {
            users.push_back(User(name, pin, balance));
        }
        file.close();
    }

    // Save users to file
    void saveUsers() {
        ofstream file("users.txt");
        for (auto &u : users) {
            file << u.name << " " << u.pin << " " << u.balance << endl;
        }
        file.close();
    }

    // Login system
    void login() {
        int pin;
        cout << "\n===== ATM LOGIN =====\n";
        cout << "Enter PIN: ";
        cin >> pin;

        for (int i = 0; i < users.size(); i++) {
            if (users[i].pin == pin) {
                currentUserIndex = i;
                cout << "Welcome, " << users[i].name << "!\n";
                menu();
                return;
            }
        }
        cout << "❌ Wrong PIN!\n";
    }

    // Main menu
    void menu() {
        int choice;
        do {
            cout << "\n===== ATM MENU =====\n";
            cout << "1. Check Balance\n";
            cout << "2. Deposit\n";
            cout << "3. Withdraw\n";
            cout << "4. Transaction History\n";
            cout << "5. Logout\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: checkBalance(); break;
                case 2: deposit(); break;
                case 3: withdraw(); break;
                case 4: showHistory(); break;
                case 5: logout(); break;
                default: cout << "Invalid choice!\n";
            }

        } while (choice != 5);
    }

    // Check balance
    void checkBalance() {
        cout << "Current Balance: RS: " << users[currentUserIndex].balance << endl;
    }

    // Deposit money
    void deposit() {
        double amt;
        cout << "Enter amount to deposit: ";
        cin >> amt;
        if (amt > 0) {
            users[currentUserIndex].balance += amt;
            users[currentUserIndex].history.push_back("Deposited: ₹" + to_string(amt));
            cout << "Deposit Successful!\n";
        } else {
            cout << "Invalid amount!\n";
        }
    }

    // Withdraw money
    void withdraw() {
        double amt;
        cout << "Enter withdraw amount: ";
        cin >> amt;
        if (amt > users[currentUserIndex].balance) {
            cout << "❌ Insufficient Balance!\n";
        } 
        else if (amt > 0) {
            users[currentUserIndex].balance -= amt;
            users[currentUserIndex].history.push_back("Withdrawn: RS: " + to_string(amt));
            cout << "Withdraw Successful!\n";
        } 
        else {
            cout << "Invalid amount!\n";
        }
    }

    // Show transaction history
    void showHistory() {
        cout << "\n--- Transaction History ---\n";
        if (users[currentUserIndex].history.empty()) {
            cout << "No transactions yet.\n";
        } else {
            for (string h : users[currentUserIndex].history) {
                cout << h << endl;
            }
        }
    }

    // Logout
    void logout() {
        saveUsers();
        cout << "Logged out successfully.\n";
        currentUserIndex = -1;
    }
};

int main() {
    ATM atm;
    int option;

    do {
        cout << "\n===== BANK ATM SYSTEM =====\n";
        cout << "1. Login\n";
        cout << "2. Exit\n";
        cout << "Enter choice: ";
        cin >> option;

        switch (option) {
            case 1: atm.login(); break;
            case 2: cout << "Thank you for using ATM System!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (option != 2);

    return 0;
}
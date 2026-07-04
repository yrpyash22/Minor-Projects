#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

// Class to manage customer details
class Customer {
public:
    string accountNumber;
    string name;
    double balance;
    string Phone_no;
    int pin;

    Customer() : accountNumber(""), name(""), balance(0.0), Phone_no(""), pin(0) {}
    Customer(string accNo, string custName, double bal, string ph, int pn)
        : accountNumber(accNo), name(custName), balance(bal), Phone_no(ph), pin(pn) {}

    void display() const {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Name: " << name << endl;
        cout << "Balance: " << balance << endl;
        cout << "Phone Number: " << Phone_no << endl;
        cout << "Pin: " << pin << endl;
        cout << "-------------------------\n";
    }

    // Deposit money into the account
    void deposit(double amount) {
        balance += amount;
        cout << "Deposited " << amount << ". New balance: " << balance << endl;
    }

    // Withdraw money from the account
    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds! Withdrawal failed.\n";
            return false;
        }
        balance -= amount;
        cout << "Withdrew " << amount << ". New balance: " << balance << endl;
        return true;
    }
};

class Bank {
private:
    vector<Customer> customers;
    const string filename = "customers.txt";

    void loadFromFile() {
        ifstream infile(filename);
        if (!infile) {
            cout << "No existing data found. Starting fresh.\n";
            return;
        }

        Customer customer;
        while (infile >> customer.accountNumber) {
            infile >> ws; // Safely ignore whitespace and newline
            getline(infile, customer.name);
            infile >> customer.balance;
            infile >> customer.Phone_no;
            infile >> customer.pin;
            customers.push_back(customer);
        }
        infile.close();
        cout << "Customer data loaded successfully!\n";
    }

public:
    Bank() {
        loadFromFile();
    }

    // Isko public kar diya hai taaki ATM class isey use kar sake (Error fixed)
    void saveToFile() {
        ofstream outfile(filename);
        if (!outfile) {
            cout << "Error opening file for writing.\n";
            return;
        }
        for (const auto& customer : customers) {
            outfile << customer.accountNumber << endl;
            outfile << customer.name << endl;
            outfile << customer.balance << endl;
            outfile << customer.Phone_no << endl;
            outfile << customer.pin << endl;
        }
        outfile.close();
    }

    void addCustomer() {
        string accNo;
        string custName;
        double bal;
        string Phoneno;
        int pin1;

        cout << "Enter account number: ";
        cin >> accNo;

        // Check if the account number already exists
        for (const auto& customer : customers) {
            if (customer.accountNumber == accNo) {
                cout << "Invalid account number. Account number already exists. Please enter a proper account number.\n";
                return;  
            }
        }

        cout << "Enter customer name: ";
        cin >> ws; // Clear input buffer safely
        getline(cin, custName);
        cout << "Enter initial balance: ";
        cin >> bal;
        cout << "Enter Phone Number: ";
        cin >> Phoneno;
        cout << "Enter Pin (4 digits): ";
        cin >> pin1;

        // Validate PIN is a 4-digit number
        if (pin1 < 1000 || pin1 > 9999) {
            cout << "Invalid PIN. PIN should be a 4-digit number.\n";
            return;
        }

        customers.emplace_back(accNo, custName, bal, Phoneno, pin1);
        saveToFile();
        cout << "Customer added and saved successfully!\n";
    }

    void displayCustomers() const {
        if (customers.empty()) {
            cout << "No customers available.\n";
            return;
        }

        cout << "\nCustomer Details:\n";
        cout << "-------------------------\n";
        for (const auto& customer : customers) {
            customer.display();
        }
    }

    void searchCustomer() const {
        if (customers.empty()) {
            cout << "No customers available to search.\n";
            return;
        }

        string accNo;
        cout << "Enter account number to search: ";
        cin >> accNo;
        for (const auto& customer : customers) {
            if (customer.accountNumber == accNo) {
                cout << "\nCustomer Found:\n";
                customer.display();
                return;
            }
        }
        cout << "Customer with account number " << accNo << " not found.\n";
    }

    Customer* findCustomer(string accNo) {
        for (auto& customer : customers) {
            if (customer.accountNumber == accNo) {
                return &customer;
            }
        }
        return nullptr;  
    }

    void deleteCustomer() {
        if (customers.empty()) {
            cout << "No customers available to delete.\n";
            return;
        }

        string accNo;
        cout << "Enter account number to delete: ";
        cin >> accNo;

        auto it = remove_if(customers.begin(), customers.end(), [accNo](const Customer& customer) {
            return customer.accountNumber == accNo;
        });

        if (it != customers.end()) {
            customers.erase(it, customers.end());
            saveToFile();
            cout << "Customer with account number " << accNo << " deleted successfully.\n";
        } else {
            cout << "Customer with account number " << accNo << " not found.\n";
        }
    }

    void run() {
        int choice;
        do {
            cout << "\n--- Bank Customer Management System ---\n";
            cout << "1. Add Customer\n";
            cout << "2. Display All Customers\n";
            cout << "3. Search Customer by Account Number\n";
            cout << "4. Delete Customer\n";
            cout << "5. Exit Bank Menu\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: addCustomer(); break;
                case 2: displayCustomers(); break;
                case 3: searchCustomer(); break;
                case 4: deleteCustomer(); break;
                case 5: cout << "Exiting Bank Menu...\n"; break;
                default: cout << "Invalid choice. Please try again.\n";
            }
        } while (choice != 5);
    }
};

// ATM class for managing ATM functionality
class ATM {
private:
    Bank& bank;

public:
    ATM(Bank& bankObj) : bank(bankObj) {}

    void showMenu() {
        int choice;
        // ATM Menu mein loop laga diya taki ek task ke baad seedha bahar na nikal jaye
        do {
            cout << "\n--- ATM Menu ---\n";
            cout << "1. Check Balance\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Exit ATM\n";
            cout << "Enter your choice: ";
            cin >> choice;

            switch (choice) {
                case 1: checkBalance(); break;
                case 2: depositMoney(); break;
                case 3: withdrawMoney(); break;
                case 4: cout << "Exiting ATM...\n"; break;
                default: cout << "Invalid choice. Try again.\n";
            }
        } while (choice != 4);
    }

    void checkBalance() {
        string accNo;
        int enteredPin;
        cout << "Enter account number: ";
        cin >> accNo;

        Customer* customer = bank.findCustomer(accNo);
        if (customer) {
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (customer->pin == enteredPin) { // PIN Verification Added
                cout << "Current balance: Rs " << customer->balance << endl;
            } else {
                cout << "Incorrect PIN! Access Denied.\n";
            }
        } else {
            cout << "Account not found!\n";
        }
    }

    void depositMoney() {
        string accNo;
        int enteredPin;
        double amount;
        cout << "Enter account number: ";
        cin >> accNo;

        Customer* customer = bank.findCustomer(accNo);
        if (customer) {
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (customer->pin == enteredPin) { // PIN Verification Added
                cout << "Enter amount to deposit: ";
                cin >> amount;
                customer->deposit(amount);
                bank.saveToFile();
            } else {
                cout << "Incorrect PIN! Access Denied.\n";
            }
        } else {
            cout << "Account not found!\n";
        }
    }

    void withdrawMoney() {
        string accNo;
        int enteredPin;
        double amount;
        cout << "Enter account number: ";
        cin >> accNo;

        Customer* customer = bank.findCustomer(accNo);
        if (customer) {
            cout << "Enter PIN: ";
            cin >> enteredPin;
            if (customer->pin == enteredPin) { // PIN Verification Added
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                if (customer->withdraw(amount)) {
                    bank.saveToFile();
                }
            } else {
                cout << "Incorrect PIN! Access Denied.\n";
            }
        } else {
            cout << "Account not found!\n";
        }
    }
};

int main() {
    Bank bank;
    ATM atm(bank);

    int option;
    do {
        cout << "\n===================================\n";
        cout << "         MAIN MENU\n";
        cout << "===================================\n";
        cout << "1. Bank Management System\n";
        cout << "2. ATM\n";
        cout << "0. Exit Application\n"; // Exit option clearly mentioned
        cout << "Enter your option: ";
        cin >> option;

        if (option == 1) {
            bank.run();
        } else if (option == 2) {
            atm.showMenu();
        } else if (option == 0) {
            cout << "Thank you for using the system. Goodbye!\n";
        } else {
            cout << "Invalid option. Please try again.\n";
        }
    } while (option != 0);

    return 0;
}
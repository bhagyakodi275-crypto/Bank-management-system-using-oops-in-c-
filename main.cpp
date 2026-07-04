#include <iostream>
#include <vector>
using namespace std;

// Base Class
class BankAccount {
protected:
    int accountNo;
    string name;
    float balance;

public:
    BankAccount(int accNo, string n, float bal) {
        accountNo = accNo;
        name = n;
        balance = bal;
    }

    virtual void displayDetails() {
        cout << "\nAccount Number : " << accountNo;
        cout << "\nName           : " << name;
        cout << "\nBalance        : Rs. " << balance << endl;
    }

    void deposit(float amount) {
        balance += amount;
        cout << "\nRs. " << amount << " Deposited Successfully.\n";
    }

    void withdraw(float amount) {
        if (amount <= balance) {
            balance -= amount;
            cout << "\nRs. " << amount << " Withdrawn Successfully.\n";
        } else {
            cout << "\nInsufficient Balance!\n";
        }
    }

    int getAccountNo() {
        return accountNo;
    }

    virtual ~BankAccount() {}
};

// Derived Class
class SavingsAccount : public BankAccount {
private:
    float interestRate;

public:
    SavingsAccount(int accNo, string n, float bal, float rate)
        : BankAccount(accNo, n, bal) {
        interestRate = rate;
    }

    void addInterest() {
        float interest = balance * interestRate / 100;
        balance += interest;
        cout << "\nInterest Added: Rs. " << interest << endl;
    }

    void displayDetails() override {
        cout << "\n----- Savings Account -----";
        BankAccount::displayDetails();
        cout << "Interest Rate  : " << interestRate << "%\n";
    }
};

int main() {

    vector<SavingsAccount> accounts;

    int choice;
    int accNo;
    string name;
    float balance;
    float amount;
    float rate = 4.0;

    while (true) {

        cout << "\n========== BANK MANAGEMENT SYSTEM ==========\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Check Balance\n";
        cout << "5. Add Interest\n";
        cout << "6. Display All Accounts\n";
        cout << "7. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Account Number: ";
            cin >> accNo;
            cin.ignore();

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Initial Balance: ";
            cin >> balance;

            accounts.push_back(SavingsAccount(accNo, name, balance, rate));

            cout << "\nAccount Created Successfully!\n";
            break;

        case 2:
            cout << "Enter Account Number: ";
            cin >> accNo;

            for (auto &acc : accounts) {
                if (acc.getAccountNo() == accNo) {
                    cout << "Enter Amount: ";
                    cin >> amount;
                    acc.deposit(amount);
                }
            }
            break;

        case 3:
            cout << "Enter Account Number: ";
            cin >> accNo;

            for (auto &acc : accounts) {
                if (acc.getAccountNo() == accNo) {
                    cout << "Enter Amount: ";
                    cin >> amount;
                    acc.withdraw(amount);
                }
            }
            break;

        case 4:
            cout << "Enter Account Number: ";
            cin >> accNo;

            for (auto &acc : accounts) {
                if (acc.getAccountNo() == accNo)
                    acc.displayDetails();
            }
            break;

        case 5:
            cout << "Enter Account Number: ";
            cin >> accNo;

            for (auto &acc : accounts) {
                if (acc.getAccountNo() == accNo)
                    acc.addInterest();
            }
            break;

        case 6:
            cout << "\n======= ALL ACCOUNTS =======\n";
            for (auto &acc : accounts)
                acc.displayDetails();
            break;

        case 7:
            cout << "\nThank You for Using Bank Management System!\n";
            return 0;

        default:
            cout << "\nInvalid Choice!\n";
        }
    }

    return 0;
}

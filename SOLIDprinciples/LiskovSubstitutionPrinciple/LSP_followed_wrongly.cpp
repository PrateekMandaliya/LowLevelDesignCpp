/*
Here, we fix the client code to "know/understand" underderlying logic of the Account child classes,
and type of accounts.
It fixes the LSP, but this is bad design.
*/


#include<bits/stdc++.h>

using namespace std;

class Account {
public:
    virtual void deposit(double amount) = 0;
    virtual void withdraw(double amount) = 0;
};


class SavingAccount : public Account {
private:
    double balance;
public:
    SavingAccount() {
        balance = 0;
    }

    void deposit (double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " in Savings Account. New Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdrawn: " << amount << " from Savings Account. New Balance: " << balance << endl;
        } else {
            cout << "Insufficient funds in Savings Account!\n";
        }
    }
};


class CurrentAccount : public Account {
private:
    double balance;
public:
    CurrentAccount() {
        balance = 0;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " in Current Account. New Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        if (balance >= amount) {
            balance -= amount;
            cout << "Withdrawn: " << amount << " from Current Account. New Balance: " << balance << endl;
        } else {
            cout << "Insufficient funds in Current Account!\n";
        }
    }
};


class FixedDepositAccount : public Account {
private:
    double balance;
public:
    FixedDepositAccount() { 
        balance = 0;
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " in Fixed Term Account. New Balance: " << balance << endl;
    }

    void withdraw(double amount) {
        throw logic_error("Withdrawal not allowed in Fixed Term Account!");
    }
};


// Changed Client Class to accomodate restriction in FD account
class BankClient {
private:
    vector<Account*> accounts;
public:
    BankClient(vector<Account*> accounts) {
        this->accounts = accounts;
    }

    void processTransactions() {
        for (Account* acc : accounts) {
            acc->deposit(1000);

            // Checking account type explicitly
            if (typeid(*acc) == typeid(FixedDepositAccount)) {
                cout << "Skipping withdrawal for FD account ";
            } else {
                try {
                    acc->withdraw(500);
                } catch (const logic_error &e) {
                    cout << "Exception: " << e.what() << endl;
                }
            }
        }
    }
};


int main () {
    vector<Account*> accounts;
    accounts.push_back(new SavingAccount());
    accounts.push_back(new CurrentAccount());
    accounts.push_back(new FixedDepositAccount());

    BankClient* client = new BankClient(accounts);
    client->processTransactions();

    return 0;
}
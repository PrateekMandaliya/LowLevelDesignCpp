#include<bits/stdc++.h>

using namespace std;

class DepositOnlyAccount {
public:
    virtual void deposit(double amount) = 0;
};


class WithdrawableAccount : public DepositOnlyAccount {
public:
    virtual void withdraw(double amount) = 0;
};


class SavingAccount : public WithdrawableAccount {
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


class CurrentAccount : public WithdrawableAccount {
private:
    double balance;
public:
    CurrentAccount () {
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


// FD account is just deposit-only
class FixedDepositAccount : public DepositOnlyAccount {
private:
    double balance;
public:
    FixedDepositAccount() { 
        balance = 0; 
    }

    void deposit(double amount) {
        balance += amount;
        cout << "Deposited: " << amount << " in Fixed Deposit Account. New Balance: " << balance << endl;
    }
};


class BankClient {
private:
    vector<DepositOnlyAccount*> depositOnlyAccounts;
    vector<WithdrawableAccount*> withdrawableAccounts;
public:
    BankClient(vector<DepositOnlyAccount*> depositOnlyAccounts, vector<WithdrawableAccount*> withdrawableAccounts) {
        this->depositOnlyAccounts = depositOnlyAccounts;
        this->withdrawableAccounts = withdrawableAccounts;
    }

    void processTransactions() {
        for (WithdrawableAccount* acc : withdrawableAccounts) {
            acc->deposit(1100);
            acc->withdraw(500);
        }
        for (DepositOnlyAccount* acc : depositOnlyAccounts) {
            acc->deposit(1100);
        }
    }
};


int main () {
    vector<WithdrawableAccount*> withdrawableAccounts;
    withdrawableAccounts.push_back(new SavingAccount());
    withdrawableAccounts.push_back(new CurrentAccount());

    vector<DepositOnlyAccount*> depositOnlyAccounts;
    depositOnlyAccounts.push_back(new FixedDepositAccount());

    BankClient *client = new BankClient(depositOnlyAccounts, withdrawableAccounts);
    client->processTransactions();
    
    return 0;
}
#include<bits/stdc++.h>

using namespace std;

// Sub class methods should not be allowed state changes that 
// base class never allowed

class BankAccount {
protected:
    double balance;
public:
    BankAccount(double b) {
        if (b < 0)  throw invalid_argument("Balance can't be negative");
        balance = b;
    }

    //History constraint : withdraw should be allowed
    virtual void withdraw(double amount) {
        if (balance - amount < 0) throw runtime_error("Insufficient funds");
        balance -= amount;
        cout << "Amount withdrawn. Remaining balance is : " << balance << endl;
    }
};


class FixedDepositeAccount : public BankAccount {
public:

    // LSP break! History constraint broke!
    // Parent class behaviour change : Now withdraw is not allowed.
    //This class will brake client code that relies on withdraw.
    void withdraw(double amount) override {
        throw runtime_error("Withdraw not allowed in fixed deposit");
    }
};


int main() {
    BankAccount* account = new BankAccount(1000);
    account->withdraw(400);

    delete account;
    return 0;
}
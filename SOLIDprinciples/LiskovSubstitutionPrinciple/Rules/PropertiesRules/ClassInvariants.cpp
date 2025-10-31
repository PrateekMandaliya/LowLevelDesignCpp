#include<bits/stdc++.h>

using namespace std;

/*
Class Invariant of a parent class object should not be broken by child class object.
Invariant means a logical/intentional application rule that we have (balance >= 0)
Hence child class can either mantain or strengthen the invariant but never narrow it down.
*/

class BankAccount {
protected:
    double balance;
public:
    BankAccount(double b) {
        if (b < 0) throw invalid_argument("Balance can't be negative");
        balance = b;
    }

    virtual void withdraw(double amount) {
        if (balance - amount < 0) throw runtime_error("Insufficient funds");
        balance -= amount;
        cout << "Amount withdrawn. New balance is " << balance << endl;
    }
};

// Brakes invariant : Should not be allowed
class CheatAccount : public BankAccount {
public:
    CheatAccount(double b) : BankAccount(b) {}

    void withdraw (double amount) override {
        balance -= amount;  //LSP break; Negative balance allowed
        cout << "Amount withdrawn. New balance is " << balance << endl;
    }
};

int main() {
    BankAccount* bankAccount = new BankAccount(100);
    try{
        bankAccount->withdraw(10);
    } catch (runtime_error &e) {
        cout << "Exception occured: " << e.what() << endl;
    }
}
#include<iostream>

using namespace std;

/*
Method Argument Rule :
Objects of a subclass should be replaceable
C++ imposes this by keeping signature identical
*/

class Parent {
public:
    virtual void print(string message) {
        cout << "Parent : " << message << endl;
    }
};


class Child : public Parent {
public:
    void print (string message) override {  // string, or parent classes of string are allowed
        cout << "Child : " << message <<endl;
    }
};


class Client {
private:
    Parent *p;
public:
    Client (Parent *p) {
        this->p = p;
    }

    void printMessage() {
        p->print("hello");
    }
};


int main() {
    Parent *parent = new Parent();
    Child *child = new Child();

    // Client* client = new Client(parent);
    Client* client = new Client(child);

    client->printMessage();

    delete parent, child;
    return 0;
}


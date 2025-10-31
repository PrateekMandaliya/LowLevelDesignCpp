#include<iostream>

using namespace std;

/*
Return Type Rule:
Subclass overriden method return type should either be identical or narrower
than the parent method's return type.
This is also called return type covariance.
C++ enforces this by covariance.
*/


class Animal {
    // some common animal methods
};

class Dog : public Animal {
    // additional dog specific methods
};


class Parent {
public:
    virtual Animal* getAnimal() {
        cout << "Parent : Returning Animal instance" << endl;
        return new Animal();
    }
};

class Child : public Parent {
public:
    Animal* getAnimal() {
        cout<< "Child : Returning Dog instance" << endl;
        return new Dog();
    }
};


class Client {
private:
    Parent *p;
public:
    Client(Parent *p) {
        this->p = p;
    }

    void takeAnimal() {
        p->getAnimal();
    }
};


int main() {
    Parent *parent = new Parent();
    Child *child = new Child();

    Client *client = new Client(child);
    // Client *client = new Client(parent);
    client->takeAnimal();

    delete client, parent, child;
    return 0;
}
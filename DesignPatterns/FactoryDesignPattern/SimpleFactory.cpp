#include<iostream>

using namespace std;


class Burger {
public:
    virtual void prepare() = 0; // Pure virtual function
    virtual ~Burger() {} // Virtual Destructor
};

class BasicBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing basic burger" << endl;
    }
};

class StandardBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing standard burger" << endl;
    }
};

class PremiumBurger : public Burger {
public:
    void prepare() override {
        cout << "Preparing premium burger" << endl;
    }
};


class BurgerFactory {
public:
    Burger* createBurger(string &type) {
        if (type == "basic") 
            return new BasicBurger();
        else if (type == "standard") 
            return new StandardBurger();
        else if (type == "premium")
            return new PremiumBurger();
        else {
            cout << "Invalid Burger type" << endl;
            return nullptr;
        }  
    }
};


int main() {
    string type = "standard";

    BurgerFactory *factory = new BurgerFactory();
    Burger *my_burger = factory->createBurger(type);
    my_burger->prepare();

    delete my_burger, factory;
    return 0;
}
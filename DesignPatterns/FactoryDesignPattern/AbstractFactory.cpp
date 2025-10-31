#include<iostream>

using namespace std;

/*
Provides an interface for creating families of related objects without specifying their concrete classes 
*/


// Product 1 -> Burger
class Burger {
public:
    virtual void prepare() = 0; // Pure virtual function
    ~Burger() {}
};

class StandardBurger : public Burger {
public:
    void prepare() override {
        cout << "preparing standard burger" << endl;
    }
};

class PremiumBurger : public Burger {
public:
    void prepare() override {
        cout << "preparing premium burger" << endl;
    }
};

class StandardWheatBurger : public Burger {
public:
    void prepare() override {
        cout << "preparing standard wheat burger" << endl;
    }
};

class PremiumWheatBurger : public Burger {
public:
    void prepare() override {
        cout << "preparing premium wheat burger" << endl;
    }
};


// Product 2 : Garlic Bread
class GarlicBread {
public:
    virtual void prepare() = 0; // Pure virtual function
    ~GarlicBread() {}
};

class PlainGarlicBread : public GarlicBread {
public:
    void prepare() override {
        cout << "preparing plain garlic bread" << endl;
    }
};

class CheeseGarlicBread : public GarlicBread {
public:
    void prepare() override {
        cout << "preparing cheese garlic bread" << endl;
    }
};

class PlainWheatGarlicBread : public GarlicBread {
public:
    void prepare() override {
        cout << "preparing plain wheat garlic bread" << endl;
    }
};

class CheeseWheatGarlicBread : public GarlicBread {
public:
    void prepare() override {
        cout << "preparing cheese wheat garlic bread" << endl;
    }
};


// Factory and its concretions
class MealFactory {
public:
    virtual Burger* createBurger(string &type) = 0;
    virtual GarlicBread* createGarlicBread(string &type) = 0;
};

class SinghBurger : public MealFactory {
public:
    Burger* createBurger(string &type) {
        if (type == "standard") {
            return new StandardBurger();
        } else if (type == "premium") {
            return new PremiumBurger();
        } else {
            cout << "Invalid burger type! " << endl;
            return nullptr;
        }
    }

    GarlicBread* createGarlicBread(string &type) {
        if (type == "plain") {
            return new PlainGarlicBread();
        } else if (type == "cheese") {
            return new CheeseGarlicBread();
        } else {
            cout << "Invalid Garlic bread type! " << endl;
            return nullptr;
        }
    }
};

class KingBurger : public MealFactory {
public:
    Burger* createBurger(string &type) {
        if (type == "standard") {
            return new StandardWheatBurger();
        } else if (type == "premium") {
            return new PremiumWheatBurger();
        } else {
            cout << "Invalid burger type! " << endl;
            return nullptr;
        }
    }

    GarlicBread* createGarlicBread(string &type) {
        if (type == "plain") {
            return new PlainWheatGarlicBread();
        } else if (type == "cheese") {
            return new CheeseWheatGarlicBread();
        } else {
            cout << "Invalid Garlic bread type! " << endl;
            return nullptr;
        }
    }
};


int main() {
    string burgerType = "standard";
    string garlicBreadType = "cheese";

    MealFactory* factory = new KingBurger();

    Burger *burger = factory->createBurger(burgerType);
    GarlicBread* garlicBread = factory->createGarlicBread(garlicBreadType);

    burger->prepare();
    garlicBread->prepare();

    delete garlicBread, burger, factory;
    return 0;
}

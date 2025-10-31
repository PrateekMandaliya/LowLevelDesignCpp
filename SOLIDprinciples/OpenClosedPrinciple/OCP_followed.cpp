#include<bits/stdc++.h>

using namespace std;

class Product {
public:
    string name;
    double price;

    Product(string name, double price) {
        this->name = name;
        this->price = price;
    }
};


class ShoppingCart {
private:
    vector<Product*> products;
public:
    void addProduct(Product* p) {
        products.push_back(p);
    }

    const vector<Product*> &getProducts() {
        return products;
    }

    double calculateTotal() {
        double total = 0;
        for(auto p : products)
            total += p->price;
        return total;
    }
};


class ShoppingCartPrinter {
private:
    ShoppingCart *cart;
public:
    ShoppingCartPrinter(ShoppingCart *cart) {
        this->cart = cart;
    }

    void printInvoice() {
        cout << "Shopping Cart Invoice: " << endl;
        for (auto p : cart->getProducts()) {
            cout << p->name << " - Rs " << p->price << endl;
        }
        cout << "Total: Rs " << cart->calculateTotal() << endl;
    }
};


// OCP followed : Make an interface for saving stuff to DB.
class DBPersistence {
private:
    ShoppingCart *cart;
public:
    DBPersistence(ShoppingCart *cart) {
        this->cart = cart;
    }

    virtual void save() = 0;    // Pure Virtual Function
    
};


class MongoPersistence : public DBPersistence {
public:
    MongoPersistence(ShoppingCart *cart) : DBPersistence(cart) {} // Initializer list cpp

    void save() override {
        cout<<"Saved shopping cart to MongoDB..."<<endl;
    }
};


class FilePersistence : public DBPersistence {
public:
    FilePersistence(ShoppingCart *cart) : DBPersistence(cart) {} // Initializer list cpp

    void save() override {
        cout<<"Saved shopping cart to File..."<<endl;
    }
};


class SQLPersistence : public DBPersistence {
public:
    SQLPersistence(ShoppingCart *cart) : DBPersistence(cart) {} // Initializer list cpp

    void save() override {
        cout<<"Saved shopping cart to SQLdb..."<<endl;
    }
};


int main() {
    ShoppingCart *cart = new ShoppingCart();

    cart->addProduct(new Product("Laptop", 50000));
    cart->addProduct(new Product("Mouse", 2000));

    ShoppingCartPrinter *printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    DBPersistence *sqlDB = new SQLPersistence(cart);
    DBPersistence *mongoDB = new MongoPersistence(cart);
    DBPersistence *fileDB = new FilePersistence(cart);

    sqlDB->save();
    mongoDB->save();
    fileDB->save();

    delete sqlDB;
    delete mongoDB;
    delete fileDB;
}
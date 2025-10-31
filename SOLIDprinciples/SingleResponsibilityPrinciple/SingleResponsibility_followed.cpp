#include<bits/stdc++.h>

using namespace std;

class Product {
public:
    string name;
    double price;

    Product(string name, int price) {
        this->name = name;
        this->price = price;
    }
};

class ShoppingCart {
private:
    vector<Product*> products;
public:
    void addProduct(Product *p) {
        products.push_back(p);
    }

    const vector<Product*>& getProducts() {
        return products;
    }

    double calculateTotal() {
        double total = 0;
        for(auto p : products) {
            total += p->price;
        }
        return total;
    }
};

// 2. ShoppingCartPrinter : only responsible for invoice printing
class ShoppingCartPrinter {
    ShoppingCart *cart;
public:
    ShoppingCartPrinter(ShoppingCart *cart) {
        this->cart = cart;
    }

    void printInvoice() {
        cout<< "Shopping Cart Invoice";
        for(auto p : cart->getProducts()) {
            cout<<p->name << " - Rs " << p->price << endl;
        }
        cout << "Total: Rs " << cart->calculateTotal() <<endl;
    }
};

class ShoppingCartStorage {
    ShoppingCart *cart;
public:
    ShoppingCartStorage(ShoppingCart *cart) {
        this->cart = cart;
    }

    void saveToDatabase() {
        cout<<"Saving cart to database"<<endl;
    }
};

 
int main() {
    ShoppingCart *cart = new ShoppingCart();
    
    cart->addProduct(new Product("laptop",50000));
    cart->addProduct(new Product("phone", 30000));

    ShoppingCartPrinter* printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    ShoppingCartStorage* storage = new ShoppingCartStorage(cart);
    storage->saveToDatabase();

    delete cart;
    delete printer;
    delete storage;
    return 0;
}
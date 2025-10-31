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


// OCP violated
class ShoppingCartStorage {
private:
    ShoppingCart *cart;
public:
    ShoppingCartStorage(ShoppingCart *cart) {
        this->cart = cart;
    }

    void saveToSQLDatabase() {  // OCP violated
        cout<<"Saved to SQL"<<endl;
    }

    void saveToFile() { // OCP violated
        cout<<"Saved to file"<<endl;
    }

    void saveToMongoDB() {  // OCP violated
        cout<<"Saved to mongo db"<<endl;
    }
};


int main() {
    ShoppingCart *cart = new ShoppingCart();
    
    cart->addProduct(new Product("Laptop", 50000));
    cart->addProduct(new Product("Mouse", 2000));

    ShoppingCartPrinter* printer = new ShoppingCartPrinter(cart);
    printer->printInvoice();

    ShoppingCartStorage* db = new ShoppingCartStorage(cart);
    db->saveToSQLDatabase();
    db->saveToFile();

    return 0;
}
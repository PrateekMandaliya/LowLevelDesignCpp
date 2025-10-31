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

// Violating SRP : ShoppingCart is handling multiple things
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
    
    //1. Calculate total price in cart
    double calculateTotal() {
        double total = 0;
        for(auto p : products) {
            total += p->price;
        }
        return total;
    }

    //2. Violating SRP : Prints invoice
    void printInvoice() {
        cout << "Shopping Cart Invoice"<<endl;
        for (auto p : products) {
            cout<< p->name << " - Rs " << p->price <<endl;
        }
        cout<< "Total : Rs " <<calculateTotal() <<endl;
    }

    //3. Violating SRP : Saves to DB
    void saveToDatabase() {
        cout << "Saving shopping cart to database "<<endl;
    }
};

int main() {
    ShoppingCart *cart = new ShoppingCart();

    cart -> addProduct(new Product("Laptop", 50000));
    cart -> addProduct(new Product("Phone", 30000));

    cart -> printInvoice();
    cart -> saveToDatabase();

    delete cart;
    return 0;
}
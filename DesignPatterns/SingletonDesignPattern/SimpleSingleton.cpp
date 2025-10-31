#include<iostream>

using namespace std;

class Singleton {
private:
    // inline static Singleton* instance = nullptr; // Other option for skipping static member initialization below
    static Singleton* instance;

    Singleton() {
        cout << "Singleton Constructor called" << endl;
    }
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
};

// Initialize static member
Singleton* Singleton::instance = nullptr;

int main() {
    Singleton *s1 = Singleton::getInstance();
    Singleton *s2 = Singleton::getInstance();

    cout << ((s1 == s2) ? "same instance" : "different instance") << endl;

    delete s1, s2;
    return 0;
}
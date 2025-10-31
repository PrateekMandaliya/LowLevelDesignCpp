#include<bits/stdc++.h>

using namespace std;

// Abstraction (Interface)
class Database {
public:
    virtual void save (string data ) = 0; // pure virtual function
};

// MySQL implementation (low level module)
class SQLDatabase : public Database {
public:
    void save (string data) override {
        cout << "Saving to SQL " << data << endl;
    }
};

class MongoDatabase : public Database {
public:
    void save (string data) override {
        cout << "Saving to MongoDB " << data << endl;
    }
};


// High level module (now loosely coupled)
class UserService {
private:
    Database *db;   // Dependency Injection
public:
    UserService(Database *database) {
        db = database;
    }

    void storeUser(string user) {
        db->save(user);
    }
};

int main() {
    Database *sql = new SQLDatabase();
    Database *mongo = new MongoDatabase();
    UserService service1(sql);
    UserService service2(mongo);

    service1.storeUser("Jane");
    service2.storeUser("John Doe");

    delete sql, mongo;
    return 0;
}
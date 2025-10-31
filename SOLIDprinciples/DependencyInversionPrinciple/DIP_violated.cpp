#include<bits/stdc++.h>

using namespace std;

// High level modules should not depend on low level modules, but rather
// both should depend on abstraction.


class MySQLDatabase { // low level module
public:
    void saveToSQL(string data) {
        cout << "Saving to SQL data: " << data << endl;
    }
};

class MongoDatabase { // low level module
public:
    void saveToMongo(string data) {
        cout << "Saving to Mongo: " << data << endl;
    }
};


class UserService {
private:
    MySQLDatabase sqlDB;    // direct dependency on sql
    MongoDatabase mongoDB;  // direct dependency on mongo

public:
    void storeUserToSQL(string user) {
        sqlDB.saveToSQL(user);
    }

    void storeUserToMongo(string user) {
        mongoDB.saveToMongo(user);
    }
};


int main() {
    UserService service;
    service.storeUserToMongo("Jane");
    service.storeUserToSQL("John Doe");
}

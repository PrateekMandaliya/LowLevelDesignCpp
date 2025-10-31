#include<bits/stdc++.h>

using namespace std;

// Many client specific interfaces are better than one general purpose interface
// Client should not be forced to implement methoods they don't need

// Single interface for all shapes (violates ISP)
class Shape {
public:
    virtual double area() = 0;
    virtual double volume() = 0;  // 2D shapes don't have volume
};


// Square is a 2d shape but is forced to implement volume()
class Square : public Shape {
private:
    double side;
public:
    Square(double s) : side(s) {}

    double area() override {
        return side * side;
    }
    
    double volume() override {
        throw logic_error("Volume not applicable for square");
    }
};

class Cube : public Shape {
    private:
    double side;
public:
    Cube(double s) : side(s) {}

    double area() override {
        return 6 * side * side;
    }
    
    double volume() override {
        return side * side * side;
    }
};


int main() {
    Shape *square = new Square(5);
    Shape* cube = new Cube(3);

    cout << "Square Area: " << square->area() << endl;
    cout << "Cube Area: " << cube->area() << endl;
    cout << "Cube Volume: " << cube->volume() << endl;

    try {
        cout << "Square Volume: " << square->volume() << endl; // Will throw an exception
    } catch (logic_error& e) {
        cout << "Exception: " << e.what() << endl;
    }
    
    return 0;
}
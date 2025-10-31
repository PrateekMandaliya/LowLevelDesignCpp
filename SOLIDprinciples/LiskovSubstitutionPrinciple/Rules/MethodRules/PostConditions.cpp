#include<bits/stdc++.h>

using namespace std;

// A Postconditioon must be satisfied after a method is executed
// Sub classes can strengthen the Postcondition but cannot weaken it.

class Car {
protected:
    int speed;
public:
    Car() {
        speed = 0;
    }

    void accelerate() {
        cout << "Accelerating..." << endl;
        speed += 20;
    }

    // Postcondition : Speed must reduce after breaking
    virtual void brake() {
        cout << "Applying brakes..." << endl;
        speed -= 20;
    }
};


class ElectricCar : public Car {
private:
    int charge;
public:
    ElectricCar() : Car() {
        charge = 0;
    }

    // Postcondition : speed must reduce after breaking (TICK)
    // Postcondition : charge must increasing after breaking (works, because we are ADDing stuff, not SUBTRACTing)
    void brake() {
        cout << "Applying brakes on electric..." << endl;
        speed -= 20;
        charge += 10;
    }
};


int main() {
    Car *electric = new ElectricCar();
    electric->brake();

    //Client feels no difference in substituting Electric car in place of Car.

    delete electric;
    return 0;
}
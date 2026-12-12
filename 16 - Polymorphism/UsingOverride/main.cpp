// Section 16
// Using override
#include <iostream>

class Base {
public:
    virtual void say_hello() const { std::cout << "Hello - I'm a Base class object" << std::endl; }
    virtual ~Base() {}
};

class Derived : public Base {
public:
    virtual void say_hello() const override {  // const matches the base function.
        std::cout << "Hello - I'm a Derived class object" << std::endl;
    }
    virtual ~Derived() {}
};

int main() {

    Base *p1 = new Base();  // Base::say_hello()
    p1->say_hello();

    Derived *p2 = new Derived();  // Derived::say_hello()
    p2->say_hello();

    Base *p3 = new Derived();  // Calls Derived::say_hello() via dynamic dispatch.
    p3->say_hello();

    delete p1;
    delete p2;
    delete p3;
    return 0;
}

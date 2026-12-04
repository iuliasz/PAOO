#include "../inc/inheritance.hpp"
using namespace std;

void demoInheritance()
{
    using namespace zoo;
    cout << "\n2. Inheritance, virtual functions, interfaces\n";

    cout << "\n2.1 A derived class contains the base part\n";
    {
        Dog d("Rex"); // base constructor first, then derived
        cout << "   " << d.name() << " (name() is inherited)\n";
    } // derived destructor first, then base

    cout << "\n2.2 Virtual functions\n";
    {
        Dog dog("Rex");
        Bird bird("Tweety");
        Animal *p = &dog;
        cout << "   " << p->name() << " says " << p->sound() << " and " << p->move() << "\n";
        p = &bird; // same pointer type, different behavior
        cout << "   " << p->name() << " says " << p->sound() << " and " << p->move() << "\n";
        Animal &r = bird;
        cout << "   (reference) " << r.name() << " " << r.move() << "\n";
    }

    cout << "\n2.3 Pure virtual functions and abstract classes\n";
    cout << "   Animal a(\"x\"); does not compile: Animal is abstract (sound() is pure virtual)\n";
    // Animal a("x");               // error: abstract class
    cout << "   but Animal* is allowed, as seen above\n";

    cout << "\n2.4 Interface and virtual destructor\n";
    Named *n = new Bird("Polly");
    cout << "   interface name(): " << n->name() << "\n";
    delete n; // virtual destructor: Bird, then Animal
}
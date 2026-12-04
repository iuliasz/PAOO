#ifndef INHERITANCE_HPP
#define INHERITANCE_HPP

#include <iostream>
#include <string>

// 2. Inheritance, virtual functions, pure virtual functions, interfaces
namespace zoo
{
    // Interface: pure virtual functions + virtual destructor
    class Named
    {
    public:
        virtual std::string name() const = 0;
        virtual ~Named() = default;
    };

    // Abstract class: has a pure virtual function (sound)
    class Animal : public Named
    {
    protected:
        std::string name_; // protected: derived classes can use it
    public:
        explicit Animal(const std::string &n) : name_(n) { std::cout << "   Animal constructor\n"; }
        ~Animal() override { std::cout << "   Animal destructor\n"; }

        std::string name() const override { return name_; }
        virtual std::string sound() const = 0;               // pure virtual
        virtual std::string move() const { return "walks"; } // virtual
    };

    class Dog : public Animal
    {
    public:
        explicit Dog(const std::string &n) : Animal(n) { std::cout << "   Dog constructor\n"; }
        ~Dog() override { std::cout << "   Dog destructor\n"; }
        std::string sound() const override { return "Woof"; }
    };

    class Bird : public Animal
    {
    public:
        explicit Bird(const std::string &n) : Animal(n) { std::cout << "   Bird constructor\n"; }
        ~Bird() override { std::cout << "   Bird destructor\n"; }
        std::string sound() const override { return "Tweet"; }
        std::string move() const override { return "flies"; } // redefines the virtual function
    };
}

void demoInheritance();

#endif
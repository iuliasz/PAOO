#ifndef OPERATORS_HPP
#define OPERATORS_HPP

#include <iostream>

// 1. Operator overloading
namespace shop
{
    class Num
    {
    public:
        explicit Num(int v = 0) : p_(new int(v)) {}
        Num(const Num &o) : p_(new int(*o.p_)) {}            // copy constructor
        Num(Num &&o) noexcept : p_(o.p_) { o.p_ = nullptr; } // move constructor
        ~Num() { delete p_; }

        Num &operator=(const Num &o);     // copy assignment
        Num &operator=(Num &&o) noexcept; // move assignment

        Num operator+(const Num &o) const { return Num(get() + o.get()); } // member operator
        friend Num operator+(int left, const Num &right);                  // friend operator
        friend std::ostream &operator<<(std::ostream &os, const Num &n);   // friend operator

        int get() const { return p_ ? *p_ : 0; }
        const int *address() const { return p_; }

    private:
        int *p_; // heap value, nullptr after a move
    };
}

void demoOperators();

#endif
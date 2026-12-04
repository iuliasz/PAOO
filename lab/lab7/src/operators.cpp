#include "../inc/operators.hpp"
#include <utility>
using namespace std;

namespace shop
{
    Num &Num::operator=(const Num &o)
    {
        int *copy = new int(o.get()); // copy first
        delete p_;                    // delete after (safe for x = x)
        p_ = copy;
        cout << "   [copy assignment]\n";
        return *this;
    }

    Num &Num::operator=(Num &&o) noexcept
    {
        if (this != &o)
        {
            delete p_;      // free ours
            p_ = o.p_;      // steal
            o.p_ = nullptr; // o gives it away
        }
        cout << "   [move assignment]\n";
        return *this;
    }

    Num operator+(int left, const Num &right) { return Num(left + right.get()); }
    ostream &operator<<(ostream &os, const Num &n) { return os << n.get(); }
}

void demoOperators()
{
    using shop::Num;
    cout << "\n1. Operator overloading\n";

    cout << "\n1.1 Member and friend operators\n";
    Num a(2), b(3);
    cout << "a + b = " << a + b << "   (member operator)\n";
    cout << "10 + b = " << 10 + b << "   (friend: left operand is an int)\n";

    cout << "\n1.2 Copy assignment\n";
    Num x(1), y(2), z(3);
    x = y;
    cout << "x = " << x << ", y = " << y << ", different addresses: "
         << (x.address() != y.address() ? "yes" : "no") << "\n";
    x = x;
    cout << "x = x is safe, x = " << x << "\n";
    x = y = z;
    cout << "x = y = z works (returns *this): " << x << " " << y << " " << z << "\n";

    cout << "\n1.3 Move assignment\n";
    Num p(10), q(20);
    const int *before = q.address();
    p = std::move(q);
    cout << "p = " << p << ", same address as q had: " << (p.address() == before ? "yes" : "no")
         << ", q now = " << q << "\n";
    p = Num(30); // temporary -> move assignment
    cout << "p = " << p << "\n";
}
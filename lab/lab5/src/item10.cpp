#include "../inc/item10.hpp"
#include <iostream>
using namespace std;

void item10()
{
    cout << "\nItem 10: Return a Reference to *this\n";

    cout << "\n10.1 Chain of assignments with built-in types\n";
    int x, y, z;
    x = y = z = 15;
    cout << "   x = y = z = 15;  ->  x = " << x << ", y = " << y << ", z = " << z << "\n";

    cout << "\n 10.2 With the rule (Number): the chain works \n";
    Number a(1), b(2), c(3);
    a = b = c;
    cout << "   a = b = c;       ->  a = " << a.value() << ", b = " << b.value()
         << ", c = " << c.value() << "\n";

    a = b = 15; // uses operator=(int)
    cout << "   a = b = 15;      ->  a = " << a.value() << ", b = " << b.value() << "\n";

    a += b += c; // a += (b += c)
    cout << "   a += b += c;     ->  a = " << a.value() << ", b = " << b.value()
         << ", c = " << c.value() << "\n";

    cout << "\n 10.3 Without the rule (BadNumber): the chain does not compile \n";
    BadNumber p(1), q(2), r(3);
    p = q;
    cout << "   p = q;           ->  p = " << p.value() << "\n";
    // p = q = r;                     // error: (q = r) is void, so p = void is impossible
    (void)r;
    cout << "   p = q = r;       ->  error (the line is commented out, uncomment it to see)\n";
}
#include "../inc/item11.hpp"
using namespace std;

bool Data::failCopy = false;

void item11()
{
    cout << "\nItem 11: When an Object Is Assigned to Itself\n";

    cout << "\n11.1 The problem: naive operator=\n";
    BadBox bad(1);
    cout << "   bad = bad;\n";
    bad = bad;
    cout << "   does bad still have its value? " << (bad.isValid() ? "yes" : "no") << "\n";

    cout << "\n 11.2 Not always obvious \n";
    BoxIdentity w(5);
    BoxIdentity arr[2];
    int i = 0, j = 0;
    BoxIdentity *px = &w, *py = &w;
    cout << "   w = w;\n";
    w = w;
    cout << "   a[i] = a[j];   (i == j)\n";
    arr[i] = arr[j];
    cout << "   *px = *py;     (px == py)\n";
    *px = *py;
    cout << "   w is still valid: " << w.value() << "\n";

    cout << "\n 11.3 Way 1: identity test \n";
    BoxIdentity a(1), b(2);
    a = b;
    a = a;
    cout << "   after a = b and a = a:  a = " << a.value() << "\n";

    cout << "\n 11.4 Way 2: careful ordering (copy first, delete after) \n";
    BoxOrder c(3), d(4);
    c = d;
    c = c;
    cout << "   after c = d and c = c:  c = " << c.value() << "\n";

    cout << "\n 11.5 Way 3: copy and swap \n";
    BoxSwap e(5), f(6);
    e = f;
    e = e;
    cout << "   after e = f and e = e:  e = " << e.value() << "\n";

    cout << "\n 11.6 Exception safety: what if the copy fails? \n";
    UnsafeBox u1(1), u2(2);
    SafeBox s1(3), s2(4);
    Data::failCopy = true; // from now on, copying a Data throws
    try
    {
        u1 = u2;
    }
    catch (const exception &ex)
    {
        cout << "   u1 = u2: exception (" << ex.what() << ")\n";
    }
    try
    {
        s1 = s2;
    }
    catch (const exception &ex)
    {
        cout << "   s1 = s2: exception (" << ex.what() << ")\n";
    }
    Data::failCopy = false;
    cout << "   identity test only:  u1 still has its value? " << (u1.isValid() ? "yes" : "no  <- old data already deleted") << "\n";
    cout << "   careful ordering:    s1 still has its value? " << (s1.isValid() ? "yes" : "no") << " (s1 = " << s1.value() << ")\n";
    cout << "   Make operator= exception-safe and it usually handles assignment to self too.\n";
}
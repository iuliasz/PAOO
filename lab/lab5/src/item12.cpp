#include "../inc/item12.hpp"
using namespace std;

void item12()
{
     cout << "\nItem 12: Copy All Parts of an Object\n";

     cout << "\n12.1 Forgets the base class part (BadDog)\n";
     BadDog a("Rex", 3);
     BadDog b(a); // copy constructor
     cout << "   BadDog b(a):  a = " << a.name() << ", " << a.age()
          << "   b = " << b.name() << ", " << b.age() << "   <- name lost\n";

     BadDog c("Max", 5);
     c = a; // copy assignment
     cout << "   c = a:        c = " << c.name() << ", " << c.age() << "   <- name not copied\n";

     cout << "\n 12.2 Copies all parts (Dog) \n";
     Dog d("Rex", 3);
     Dog e(d); // copy constructor
     cout << "   Dog e(d):     d = " << d.name() << ", " << d.age()
          << "   e = " << e.name() << ", " << e.age() << "   <- all copied\n";

     Dog f("Max", 5);
     f = d; // copy assignment
     cout << "   f = d:        f = " << f.name() << ", " << f.age() << "   <- all copied\n";

     cout << "\n 12.3 Added a member? Update both copying functions \n";
     Puppy p1("Rex", 1, "brown");
     Puppy p2(p1); // copy constructor
     cout << "   Puppy p2(p1): p1 color = " << p1.color() << "   p2 color = \"" << p2.color()
          << "\"   <- new member forgotten\n";
     Puppy p3("Max", 2, "black");
     p3 = p1; // copy assignment
     cout << "   p3 = p1:      p3 color = " << p3.color() << "   <- new member not copied\n";

     cout << "\n 12.4 Rules \n";
     cout << "   Copy every member and the base class part.\n";
     cout << "   Never call one copying function from the other.\n";
}
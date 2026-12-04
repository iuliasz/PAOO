#include "../inc/namespaces.hpp"
#include "../inc/operators.hpp"
#include "../inc/inheritance.hpp"
#include <iostream>
using namespace std;

namespace shop
{
    void info() { cout << "   shop::info()\n"; }
    int price() { return 5; }
}

namespace zoo
{
    void info() { cout << "   zoo::info()\n"; }
}

void demoNamespaces()
{
    cout << "\n3. Namespaces\n";

    cout << "\n3.1 Same name in different namespaces\n";
    shop::info();
    zoo::info();

    cout << "\n3.2 Three ways to use a namespace\n";
    cout << "   1) full name: shop::price() = " << shop::price() << "\n";
    {
        using shop::price; // 2) one member
        cout << "   2) using shop::price;  price() = " << price() << "\n";
    }
    {
        using namespace zoo; // 3) everything
        cout << "   3) using namespace zoo;\n";
        info();
        Dog d("Max");
    }

    cout << "\n3.3 A namespace can be split\n";
    cout << "   shop: Num (operators.hpp) + info/price (namespaces.hpp)\n";
    cout << "   zoo: Animal, Dog, Bird (inheritance.hpp) + info (namespaces.hpp)\n";
}
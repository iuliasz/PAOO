#include "../inc/item13.hpp"
#include <memory>
#include <stdexcept>
using namespace std;

int Resource::alive_ = 0;

Resource *createResource()
{
    return new Resource;
}

// Manual delete: if an exception comes first, the delete never runs
void badF(bool fail)
{
    Resource *p = createResource();
    if (fail)
        throw runtime_error("error"); // return or break would have the same problem
    delete p;                         // never reached when fail is true: leak
}

// An object manages the resource: its destructor deletes it
void goodF(bool fail)
{
    unique_ptr<Resource> p(createResource()); // hand the resource over at once (RAII)
    if (fail)
        throw runtime_error("error");
} // the destructor runs however we leave f

void item13()
{
    cout << "\nItem 13: Use Objects to Manage Resources\n";

    cout << "\n13.1 Use Objects to Manage Resources\n";

    cout << "\n   Manual delete:\n";
    cout << "   badF(false):\n";
    badF(false);
    cout << "   badF(true):\n";
    try
    {
        badF(true);
    }
    catch (const exception &ex)
    {
        cout << "      caught: " << ex.what() << "\n";
    }
    cout << "   alive Resources: " << Resource::alive() << "   <- LEAK, the delete never ran\n";

    cout << "\n   An object manages it:\n";
    cout << "   goodF(true):\n";
    try
    {
        goodF(true);
    }
    catch (const exception &ex)
    {
        cout << "      caught: " << ex.what() << "\n";
    }
    cout << "   alive Resources: " << Resource::alive() << "   <- destroyed even with the exception (the 1 is the leak from above)\n";
    cout << "   Hand it over at once: the resource initializes its managing object (RAII).\n";
    cout << "   The destructor releases it: it runs however the block is left.\n";

    cout << "\n 13.2 From auto_ptr to unique_ptr and shared_ptr \n";

    cout << "\n   unique_ptr: one owner\n";
    {
        unique_ptr<Resource> p1 = make_unique<Resource>();
        // unique_ptr<Resource> p2 = p1;          // error: cannot be copied
        unique_ptr<Resource> p3 = move(p1); // ownership moves to p3
        cout << "   p1 is " << (p1 ? "not null" : "null") << ", p3 is " << (p3 ? "not null" : "null") << "\n";
        cout << "   end of block:\n";
    }

    cout << "\n   shared_ptr: shared owners\n";
    {
        shared_ptr<Resource> s1 = make_shared<Resource>();
        shared_ptr<Resource> s2 = s1; // both own it
        cout << "   owners: " << s1.use_count() << "\n";
        s1.reset();
        cout << "   after s1.reset(), owners: " << s2.use_count() << "   (not destroyed yet)\n";
        cout << "   s2.reset():\n";
        s2.reset(); // the last owner deletes it
    }
    cout << "\n   For arrays, prefer std::vector. std::unique_ptr<T[]> also supports array ownership.\n";
}
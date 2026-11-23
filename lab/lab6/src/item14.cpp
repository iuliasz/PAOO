#include "../inc/item14.hpp"
using namespace std;

void lockMutex(Mutex *pm)
{
    pm->locked = true;
    cout << "      mutex: locked\n";
}

void unlockMutex(Mutex *pm)
{
    if (!pm->locked)
        cout << "      mutex: ERROR, unlocked twice!\n";
    else
        cout << "      mutex: unlocked\n";
    pm->locked = false;
}

void item14()
{
    cout << "\nItem 14: Think Carefully About Copying Behavior in Resource-Managing Classes\n";
    Mutex m;

    cout << "\n14.1 A Resource That Is Not Memory\n";

    cout << "\n   An RAII class for a mutex:\n";
    {
        cout << "   Lock l(&m);\n";
        Lock l(&m);
        cout << "   end of block:\n";
    }

    cout << "\n   Using it, then copying it (BadLock):\n";
    {
        cout << "   BadLock l1(&m);\n";
        BadLock l1(&m);
        cout << "   BadLock l2(l1);    (both hold the same Mutex*)\n";
        BadLock l2(l1);
        cout << "   end of block:\n";
    }

    cout << "\n 14.2 What Should a Copy Do? \n";

    cout << "\n   Prohibit copying (Lock):\n";
    {
        Lock l1(&m);
        // Lock l2(l1);     // error: use of deleted function
        cout << "   Lock l2(l1);    does not compile (the line is commented out)\n";
    }

    cout << "\n   Reference-count (SharedLock):\n";
    {
        SharedLock l1(&m);
        SharedLock l2(l1);
        cout << "   SharedLock l2(l1);    both share the same mutex\n";
        cout << "   end of block: the last copy unlocks, once\n";
    }

    cout << "\n   Deep copy (IntBox):\n";
    {
        IntBox a(7);
        IntBox b(a);
        b.value() = 99;
        cout << "   a = " << a.value() << ", b = " << b.value() << "   (independent copies)\n";
        cout << "   a at " << a.address() << ", b at " << b.address() << "   (different memory)\n";
    }

    cout << "\n   Transfer ownership (OwnerLock):\n";
    {
        OwnerLock l1(&m);
        OwnerLock l2(std::move(l1));
        cout << "   OwnerLock l2(std::move(l1));    l2 is the owner now\n";
        cout << "   end of block: only the owner unlocks, once\n";
    }
}
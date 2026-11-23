#ifndef ITEM14_HPP
#define ITEM14_HPP

#include <iostream>
#include <memory>
#include <utility>

//  ITEM 14: think carefully about copying behavior in resource-managing classes

// A resource that is not memory: a mutex, used through two functions (like a C API)
struct Mutex
{
    bool locked = false;
};

void lockMutex(Mutex *pm);
void unlockMutex(Mutex *pm);

// Lock: acquires in the constructor, releases in the destructor. Copying is prohibited.
class Lock
{
public:
    explicit Lock(Mutex *pm) : mutexPtr_(pm) { lockMutex(mutexPtr_); }
    ~Lock() { unlockMutex(mutexPtr_); }

    Lock(const Lock &) = delete; // a copy of a lock makes no sense
    Lock &operator=(const Lock &) = delete;

private:
    Mutex *mutexPtr_;
};

// BadLock: the same, but we did not think about copying (the compiler copies the pointer)
class BadLock
{
public:
    explicit BadLock(Mutex *pm) : mutexPtr_(pm) { lockMutex(mutexPtr_); }
    ~BadLock() { unlockMutex(mutexPtr_); }

private:
    Mutex *mutexPtr_;
};

// Option: reference-count (shared_ptr with unlockMutex as the deleter)
class SharedLock
{
public:
    explicit SharedLock(Mutex *pm) : mutexPtr_(pm, unlockMutex)
    {
        lockMutex(mutexPtr_.get());
    }
    // no destructor: the last copy calls unlockMutex

private:
    std::shared_ptr<Mutex> mutexPtr_;
};

// Option: deep copy (fits memory, not a mutex)
class IntBox
{
public:
    IntBox(int x) : data_(new int(x)) {}
    IntBox(const IntBox &rhs) : data_(new int(*rhs.data_)) {} // copy the memory too
    IntBox &operator=(const IntBox &rhs)
    {
        IntBox temp(rhs); // copy and swap (Item 11)
        std::swap(data_, temp.data_);
        return *this;
    }
    ~IntBox() { delete data_; }

    int &value() { return *data_; }
    const int *address() const { return data_; }

private:
    int *data_;
};

// Option: transfer ownership (one owner; an explicit move transfers it)
class OwnerLock
{
public:
    explicit OwnerLock(Mutex *pm) : mutexPtr_(pm) { lockMutex(mutexPtr_); }
    OwnerLock(OwnerLock &&rhs) noexcept : mutexPtr_(rhs.mutexPtr_)
    {
        rhs.mutexPtr_ = nullptr; // the source owns nothing now
    }
    ~OwnerLock()
    {
        if (mutexPtr_ != nullptr) // only the owner unlocks
            unlockMutex(mutexPtr_);
    }

    OwnerLock(const OwnerLock &) = delete;
    OwnerLock &operator=(const OwnerLock &) = delete;

private:
    Mutex *mutexPtr_;
};

void item14();

#endif
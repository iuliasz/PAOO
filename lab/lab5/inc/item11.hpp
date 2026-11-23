#ifndef ITEM11_HPP
#define ITEM11_HPP

#include <iostream>
#include <stdexcept>
#include <utility>

// ITEM 11: handle assignment to self in operator=

// The problem: naive operator=
class BadBox
{
public:
    BadBox(int x) : data_(new int(x)) {}
    ~BadBox() { delete data_; }
    BadBox(const BadBox &) = delete;

    BadBox &operator=(const BadBox &rhs)
    {
        delete data_;           // if rhs is *this, this also deletes rhs.data_
        if (data_ == rhs.data_) // (check added only to SHOW the problem safely)
        {
            std::cout << "      PROBLEM: the value is gone (rhs.data_ was deleted too)!\n";
            data_ = nullptr; // the real code would now copy *rhs.data_ = undefined behavior
            return *this;
        }
        data_ = new int(*rhs.data_);
        return *this;
    }

    bool isValid() const { return data_ != nullptr; }

private:
    int *data_;
};

//  Way 1: identity test
class BoxIdentity
{
public:
    BoxIdentity(int x = 0) : data_(new int(x)) {}
    ~BoxIdentity() { delete data_; }
    BoxIdentity(const BoxIdentity &) = delete;

    BoxIdentity &operator=(const BoxIdentity &rhs)
    {
        if (this == &rhs) // same object? do nothing
        {
            std::cout << "      same object, nothing to do\n";
            return *this;
        }
        delete data_;
        data_ = new int(*rhs.data_);
        return *this;
    }

    int value() const { return *data_; }

private:
    int *data_;
};

//  Way 2: careful ordering (copy first, delete after)
class BoxOrder
{
public:
    BoxOrder(int x) : data_(new int(x)) {}
    ~BoxOrder() { delete data_; }
    BoxOrder(const BoxOrder &rhs) : data_(new int(*rhs.data_)) {}

    BoxOrder &operator=(const BoxOrder &rhs)
    {
        int *old = data_;            // remember the old one
        data_ = new int(*rhs.data_); // copy first
        delete old;                  // delete after
        return *this;
    }

    int value() const { return *data_; }

private:
    int *data_;
};

//  Way 3: copy and swap
class BoxSwap
{
public:
    BoxSwap(int x) : data_(new int(x)) {}
    ~BoxSwap() { delete data_; }
    BoxSwap(const BoxSwap &rhs) : data_(new int(*rhs.data_)) {}

    BoxSwap &operator=(const BoxSwap &rhs)
    {
        BoxSwap temp(rhs);            // a copy of rhs
        std::swap(data_, temp.data_); // swap: temp now holds our old data
        return *this;                 // temp is destroyed and frees the old data
    }

    int value() const { return *data_; }

private:
    int *data_;
};

//  Exception safety
// Data can be told to fail when it is copied (like new throwing out of memory).
struct Data
{
    Data(int x) : value(x) {}
    Data(const Data &rhs) : value(rhs.value)
    {
        if (failCopy)
            throw std::runtime_error("copy failed");
    }
    int value;
    static bool failCopy;
};

// Identity test only: handles a = a, but is NOT exception-safe
class UnsafeBox
{
public:
    UnsafeBox(int x) : data_(new Data(x)) {}
    ~UnsafeBox() { delete data_; }
    UnsafeBox(const UnsafeBox &) = delete;

    UnsafeBox &operator=(const UnsafeBox &rhs)
    {
        if (this == &rhs)
            return *this;
        delete data_;                 // old data is gone...
        data_ = nullptr;              // (a real class would leave it dangling; nullptr lets the demo end safely)
        data_ = new Data(*rhs.data_); // ...and if this throws, we have nothing
        return *this;
    }

    bool isValid() const { return data_ != nullptr; }
    int value() const { return data_->value; }

private:
    Data *data_;
};

// Careful ordering: exception-safe, and it handles a = a too
class SafeBox
{
public:
    SafeBox(int x) : data_(new Data(x)) {}
    ~SafeBox() { delete data_; }
    SafeBox(const SafeBox &) = delete;

    SafeBox &operator=(const SafeBox &rhs)
    {
        Data *old = data_;
        data_ = new Data(*rhs.data_); // if this throws, data_ is still the old one
        delete old;
        return *this;
    }

    bool isValid() const { return data_ != nullptr; }
    int value() const { return data_->value; }

private:
    Data *data_;
};

void item11();

#endif
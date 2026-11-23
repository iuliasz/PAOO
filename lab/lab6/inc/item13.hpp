#ifndef ITEM13_HPP
#define ITEM13_HPP

#include <iostream>

// ITEM 13: use objects to manage resources

class Resource
{
public:
    Resource()
    {
        ++alive_;
        std::cout << "      Resource: created\n";
    }
    ~Resource()
    {
        --alive_;
        std::cout << "      Resource: destroyed\n";
    }

    static int alive() { return alive_; }

private:
    static int alive_;
};

// The caller must delete the result
Resource *createResource();

void item13();

#endif
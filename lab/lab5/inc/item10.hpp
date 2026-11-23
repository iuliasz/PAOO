#ifndef ITEM10_HPP
#define ITEM10_HPP

// ITEM 10: return a reference to *this

// With the rule: every assignment operator returns Number& (the left-hand object)
class Number
{
public:
    Number(int v = 0) : v_(v) {}

    Number &operator=(const Number &rhs)
    {
        v_ = rhs.v_;
        return *this; // the rule
    }

    Number &operator=(int rhs)
    {
        v_ = rhs;
        return *this; // same for every overload
    }

    Number &operator+=(const Number &rhs)
    {
        v_ += rhs.v_;
        return *this; // same for +=, -=, ...
    }

    int value() const { return v_; }

private:
    int v_;
};

// Without the rule: operator= returns void
class BadNumber
{
public:
    BadNumber(int v = 0) : v_(v) {}

    void operator=(const BadNumber &rhs)
    {
        v_ = rhs.v_;
    }

    int value() const { return v_; }

private:
    int v_;
};

void item10();

#endif
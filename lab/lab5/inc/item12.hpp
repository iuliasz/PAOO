#ifndef ITEM12_HPP
#define ITEM12_HPP

#include <iostream>
#include <string>

// ITEM 12: copy all parts of an object

class Animal
{
public:
    Animal() : name_("unknown") {}
    Animal(const std::string &name) : name_(name) {}
    Animal(const Animal &rhs) : name_(rhs.name_) {}
    Animal &operator=(const Animal &rhs)
    {
        name_ = rhs.name_;
        return *this;
    }

    const std::string &name() const { return name_; }

private:
    std::string name_;
};

// Bad: copies only its own member (age_), forgets the Animal part
class BadDog : public Animal
{
public:
    BadDog(const std::string &name, int age) : Animal(name), age_(age) {}
    BadDog(const BadDog &rhs) : age_(rhs.age_) {} // Animal part: default constructor!
    BadDog &operator=(const BadDog &rhs)
    {
        age_ = rhs.age_; // Animal part: not assigned!
        return *this;
    }
    int age() const { return age_; }

private:
    int age_;
};

// Good: copies its own member AND the Animal part
class Dog : public Animal
{
public:
    Dog(const std::string &name, int age) : Animal(name), age_(age) {}
    Dog(const Dog &rhs) : Animal(rhs), age_(rhs.age_) {} // Animal copy constructor
    Dog &operator=(const Dog &rhs)
    {
        Animal::operator=(rhs); // Animal part
        age_ = rhs.age_;        // Dog part
        return *this;
    }
    int age() const { return age_; }

private:
    int age_;
};

// Added a member later (color_) and forgot to update the copying functions:
// the compiler does not warn, and color_ is not copied.
class Puppy : public Animal
{
public:
    Puppy(const std::string &name, int age, const std::string &color)
        : Animal(name), age_(age), color_(color) {}
    Puppy(const Puppy &rhs) : Animal(rhs), age_(rhs.age_) {} // forgot color_
    Puppy &operator=(const Puppy &rhs)
    {
        Animal::operator=(rhs);
        age_ = rhs.age_; // forgot color_
        return *this;
    }
    int age() const { return age_; }
    const std::string &color() const { return color_; }

private:
    int age_;
    std::string color_; // the new member
};

void item12();

#endif
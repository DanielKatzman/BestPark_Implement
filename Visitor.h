#pragma once
#include <iosfwd> //Check if relevant!

class Visitor
{
    friend class Park;
    friend class Ride;

private:
    static int nextId;
    const int id;

    char* name = nullptr;
    int age;
    int heightCm;
    int balance;
    bool canSwim;
    bool inQueue = false;

    //If we create the person in the constructor why change it?

    /*void setName(const char* name);
    void setAge(int age);
    void setHeight(int heightCm);
    void setBalance(int balance);
    */

public:
    Visitor(const char* name, int age, int heightCm,
        bool canSwim, int balance);
    ~Visitor();

    Visitor(const Visitor&) = delete;
    Visitor& operator=(const Visitor&) = delete;

    int getId() const; //Returns by value!
    const char* getName() const;
    int getAge() const;
    int getHeightCm() const;
    int getBalance() const;
    bool getCanSwim() const;
    bool isInQueue() const;

    // Negative amounts, overdrafts and overflow throw exceptions.
    Visitor& operator+=(int amount);
    Visitor& operator-=(int amount);
    bool operator>=(int amount) const;

    // Compare visitors by their unique IDs.
    //bool operator==(const Visitor& other) const; -> there is no way that a visitor will be same as another if we compare by ids.
    //We have an id generator!
};

std::ostream& operator<<(std::ostream& os, const Visitor& visitor);
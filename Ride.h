#pragma once
#include <iosfwd>

class Visitor;
class RideRestriction;

class Ride
{
    friend class Park;

private:
    char* name = nullptr;
    int capacity;

    Visitor** waitingVisitors;
    int waitingCount;
    int queueCapacity;

    static const int MAX_RESTRICTIONS = 3;
    RideRestriction* restrictions[MAX_RESTRICTIONS] = {};
    int restrictionCount;
    // ask whay we needed to change the name of a visitor in the ride
   // void setName(const char* name); 
   
    void setCapacity(int capacity);
    void queueSetCapacity(int cap); // added to queueCapacity

    //void expandQueue(); the queue canot be infinity
    bool meetsRestrictions(const Visitor& visitor) const;

    // Only Park can add a visitor after checking eligibility.
    Ride& operator+=(Visitor& visitor);

public:
    // added a queCap becouse there are not a init to a capacity of the queue
    Ride(const char* name, int capacity , int queCap);
    ~Ride();

    Ride(const Ride&) = delete;
    Ride& operator=(const Ride&) = delete;

    inline const char* getName() const {
        return name;
    }

    inline int getCapacity() const {
        return capacity;
    }

    int getWaitingCount() const {
        return waitingCount;
    }

    int getRestrictionCount() const {
        return restrictionCount;
    }

    inline const Visitor& getWaitingVisitor(int index) const {
        if (index < 0 || index >= waitingCount)
        {
            throw std::out_of_range("Ride waiting queue index out of range");
        }
        return *waitingVisitors[index];
    }

    inline const RideRestriction& getRestriction(int index) const {
        if (index < 0 || index >= restrictionCount)
        {
            throw std::out_of_range("Ride restriction index out of range");
        }
        return *restrictions[index];
    }

    // All three restriction types may coexist.
    // Duplicate types are rejected.
    // The ride takes ownership only on success.
    bool addRestriction(RideRestriction& restriction);

    // Checks all restrictions and queue membership.
    bool canEnter(const Visitor& visitor) const;

    // Boards visitors in arrival order.
    int operateRide();

    // Compare queue lengths.
    bool operator<(const Ride& other) const;
};

std::ostream& operator<<(std::ostream& os, const Ride& ride);
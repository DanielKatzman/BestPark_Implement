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

    void setName(const char* name);
    void setCapacity(int capacity);

    void expandQueue();
    bool meetsRestrictions(const Visitor& visitor) const;

    // Only Park can add a visitor after checking eligibility.
    Ride& operator+=(Visitor& visitor);

public:
    Ride(const char* name, int capacity);
    ~Ride();

    Ride(const Ride&) = delete;
    Ride& operator=(const Ride&) = delete;

    const char* getName() const;
    int getCapacity() const;
    int getWaitingCount() const;
    int getRestrictionCount() const;

    const Visitor& getWaitingVisitor(int index) const;
    const RideRestriction& getRestriction(int index) const;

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
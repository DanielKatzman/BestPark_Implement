#ifndef BESTPARK_RIDE_H
#define BESTPARK_RIDE_H

#include <iosfwd>
#include <stdexcept>

class Visitor;
class RideRestriction;

class Ride {
    friend class Park;

private:
    char* name;
    int capacity;

    Visitor** waitingVisitors;
    int waitingCount;
    int queueCapacity;

    static const int MAX_RESTRICTIONS = 3;
    RideRestriction* restrictions[MAX_RESTRICTIONS] = {};
    int restrictionCount;

    // The name is set at construction. The queue grows as visitors join.
    // void setName(const char* name);
    // void queueSetCapacity(int cap);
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

    inline const char* getName() const {
        return name;
    }

    inline int getCapacity() const {
        return capacity;
    }

    inline int getWaitingCount() const {
        return waitingCount;
    }

    // These accessors are available for displaying the selected restrictions.
    inline int getRestrictionCount() const {
        return restrictionCount;
    }

    inline const RideRestriction& getRestriction(int index) const {
        if (index < 0 || index >= restrictionCount) {
            throw std::out_of_range("Ride restriction index out of range");
        }
        return *restrictions[index];
    }

    inline const Visitor& getWaitingVisitor(int index) const {
        if (index < 0 || index >= waitingCount) {
            throw std::out_of_range("Ride waiting queue index out of range");
        }
        return *waitingVisitors[index];
    }

    // All three restriction types may coexist. Duplicate types are rejected.
    // Pass a dynamically allocated, unowned rule. The ride owns it on success.
    bool addRestriction(RideRestriction& restriction);

    // Checks all restrictions and queue membership.
    bool canEnter(const Visitor& visitor) const;

    // Boards visitors in arrival order.
    int operateRide();

    // Compare queue lengths.
    bool operator<(const Ride& other) const;
};

std::ostream& operator<<(std::ostream& os, const Ride& ride);

#endif

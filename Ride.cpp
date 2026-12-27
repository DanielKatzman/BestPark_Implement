#include <stdexcept>
#include <string.h>
#include <ostream>

#include "Ride.h"
#include "RideRestriction.h"
#include "Visitor.h"

Ride::Ride(const char* name, int capacity, int queCap) {
    if (name == nullptr || name[0] == '\0')
    {
        throw std::invalid_argument("Ride name cannot be null or empty");
    }
    capacity = 0;
    waitingVisitors = nullptr;
    waitingCount = 0;
    queueCapacity = 0;
    restrictionCount = 0;

    this->name = new char[strlen(name) + 1];
    strcpy(this->name, name);

    setCapacity(capacity);
    queueSetCapacity(queCap);
}

Ride::~Ride()
{
    delete[] name;
    delete[] waitingVisitors;

    for (int i = 0; i < restrictionCount; ++i)
    {
        delete restrictions[i];
    }
}

void Ride::setCapacity(int cap)
{
    if (cap <= 0)
    {
        throw std::invalid_argument("Ride capacity must be positive");
    }
    capacity = cap;
}

void Ride::queueSetCapacity(int cap)
{
    if (cap <= 0)
    {
        throw std::invalid_argument("Queue capacity must be positive");
    }

    Visitor** newQueue = new Visitor * [cap];
    int copyCount = (waitingCount < cap) ? waitingCount : cap;
    for (int i = 0; i < copyCount; ++i)
    {
        newQueue[i] = waitingVisitors[i];
    }

    delete[] waitingVisitors;
    waitingVisitors = newQueue;
    queueCapacity = cap;
    waitingCount = copyCount;
}

bool Ride::meetsRestrictions(const Visitor& visitor) const{
    for (int i = 0; i < restrictionCount; ++i)
    {
        if (restrictions[i] != nullptr && !restrictions[i]->isSatisfiedBy(visitor))
        {
            return false;
        }
    }
    return true;
}

bool Ride::addRestriction(RideRestriction& restriction){
    if (restrictionCount >= MAX_RESTRICTIONS)
    {
        return false;
    }

    for (int i = 0; i < restrictionCount; ++i)
    {
        if (restrictions[i] != nullptr &&
            restrictions[i]->getRestrictionType() == restriction.getRestrictionType())
        {
            return false;
        }
    }

    restrictions[restrictionCount++] = &restriction;
    return true;
}

bool Ride::canEnter(const Visitor& visitor) const
{
    if (!meetsRestrictions(visitor))
    {
        return false;
    }

    for (int i = 0; i < waitingCount; ++i)
    {
        if (waitingVisitors[i] == &visitor)
        {
            return true;
        }
    }
    return false;
}

int Ride::operateRide()
{
    int boarded = (waitingCount < capacity) ? waitingCount : capacity;
    if (boarded <= 0)
    {
        return 0;
    }

    int remaining = waitingCount - boarded;
    for (int i = 0; i < remaining; ++i)
    {
        waitingVisitors[i] = waitingVisitors[i + boarded];
    }
    waitingCount = remaining;
    return boarded;
}

bool Ride::operator<(const Ride& other) const
{
    return waitingCount < other.waitingCount;
}

std::ostream& operator<<(std::ostream& os, const Ride& ride)
{
    os << "Ride: " << (ride.getName() ? ride.getName() : "")
        << " | Queue: " << ride.getWaitingCount() << "/" << ride.getCapacity();
    return os;
}

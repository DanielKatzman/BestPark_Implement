#include "Ride.h"

#include <ostream>
#include <stdexcept>
#include <string.h>

#include "RideRestriction.h"
#include "Visitor.h"

const int MAX_INT_VALUE = 2147483647;

Ride::Ride(const char* name, int capacity) {

    if (!name || name[0] == '\0') {
        throw std::invalid_argument("Ride name cannot be null or empty");
    }
    setCapacity(capacity);

    this->name = new char[strlen(name) + 1];
    strcpy(this->name, name);

    waitingVisitors = nullptr;
    waitingCount = 0;
    queueCapacity = 0;
    restrictionCount = 0;
    for (int i = 0; i < MAX_RESTRICTIONS; ++i) {
        restrictions[i] = nullptr;
    }
}

Ride::~Ride() {
    for (int i = 0; i < waitingCount; ++i) {
        waitingVisitors[i]->inQueue = false;
    }
    delete[] waitingVisitors;

    for (int i = 0; i < restrictionCount; ++i) {
        delete restrictions[i];
    }
    delete[] name;
}

void Ride::setCapacity(int cap) {
    if (cap <= 0) {
        throw std::invalid_argument("Ride capacity must be positive");
    }
    capacity = cap;
}

void Ride::expandQueue() {
    if (queueCapacity > MAX_INT_VALUE / 2) {
        throw std::overflow_error("Ride queue is too large");
    }

    const int newCapacity = (queueCapacity == 0) ? 4 : queueCapacity * 2;
    Visitor** newQueue = new Visitor*[newCapacity];

    for (int i = 0; i < waitingCount; ++i) {
        newQueue[i] = waitingVisitors[i];
    }

    delete[] waitingVisitors;
    waitingVisitors = newQueue;
    queueCapacity = newCapacity;
}

Ride& Ride::operator+=(Visitor& visitor) {
    if (waitingCount == queueCapacity) {
        expandQueue();
    }

    waitingVisitors[waitingCount++] = &visitor;
    visitor.inQueue = true;
    return *this;
}

bool Ride::meetsRestrictions(const Visitor& visitor) const {
    for (int i = 0; i < restrictionCount; ++i) {
        if (!restrictions[i]->isSatisfiedBy(visitor)) {
            return false;
        }
    }
    return true;
}

bool Ride::addRestriction(RideRestriction& restriction) {
    if (restrictionCount >= MAX_RESTRICTIONS) {
        return false;
    }

    for (int i = 0; i < restrictionCount; ++i) {
        if (restrictions[i]->getRestrictionType() == restriction.getRestrictionType()) {
            return false;
        }
    }

    restrictions[restrictionCount++] = &restriction;
    return true;
}

bool Ride::canEnter(const Visitor& visitor) const {
    return !visitor.isInQueue() && meetsRestrictions(visitor);
}

int Ride::operateRide() {
    const int boarded = (waitingCount < capacity) ? waitingCount : capacity;
    for (int i = 0; i < boarded; ++i) {
        waitingVisitors[i]->inQueue = false;
    }

    const int remaining = waitingCount - boarded;
    for (int i = 0; i < remaining; ++i) {
        waitingVisitors[i] = waitingVisitors[i + boarded];
    }
    for (int i = remaining; i < waitingCount; ++i) {
        waitingVisitors[i] = nullptr;
    }

    waitingCount = remaining;
    return boarded;
}

bool Ride::operator<(const Ride& other) const {
    return waitingCount < other.waitingCount;
}

std::ostream& operator<<(std::ostream& os, const Ride& ride) {
    os << "Ride: " << ride.getName()
        << " | Waiting: " << ride.getWaitingCount()
        << " | Seats per cycle: " << ride.getCapacity();
    return os;
}

#include <iostream>
using namespace std;

#include <string.h>

#include "Ride.h"
#include "Visitor.h"

Ride::Ride(const char * name , int capacity , int queCap) : capacity(capacity ), waitingVisitors(nullptr),
waitingCount(0) , queueCapacity(queCap){

    this->name = new char[strlen(name) + 1];
    strcpy(this->name , name);

    waitingVisitors = new Visitor*[queueCapacity];
    for (int i = 0; i < queueCapacity; ++i) {
        waitingVisitors[i] = nullptr;
    }

    if (inputCount > 0 && inputRestrictions != nullptr) {
        restrictionCount = inputCount;
        for (int i = 0; i < restrictionCount; ++i) {
            restrictions[i] = inputRestrictions[i];
        }
    }
}

Ride :: ~Ride(){
    for (int i = 0; i < waitingCount; ++i) {
        if (waitingVisitors[i] != nullptr) {
            waitingVisitors[i]->setWaiting(false);
            waitingVisitors[i] = nullptr;
        }
    }
    delete[] waitingVisitors;
    waitingVisitors = nullptr;

    for (int i = 0; i < restrictionCount; ++i) {
        delete restrictions[i];
        restrictions[i] = nullptr;
    }

    delete[] name;
    name = nullptr;
}

void Ride :: setCapacity(int capacity){
    if (capacity >= 0)
        this->capacity = capacity;

}

void Ride :: queueSetCapacity(int cap){
    if (cap >= 0)
        this -> queueCapacity = cap;
}

Ride& Ride :: operator+=(Visitor& visitor){
    if(waitingCount == queueCapacity){}
    else{
    waitingVisitors[waitingCount++] = &visitor;
    visitor.setWaiting(true);
    return *this;
    }
        
}

bool Ride::meetsRestrictions(const Visitor& visitor) const {
    for (int i = 0; i < restrictionCount; ++i) {
        if (restrictions[i] != nullptr && !restrictions[i]->isEligible(visitor)) {
            return false;
        }
    }
    return true;
}

int Ride::operateRide() {
    if (waitingCount == 0 || capacity <= 0) {
        return 0;
    }

    int boarded = (waitingCount < capacity) ? waitingCount : capacity;

    for (int i = 0; i < boarded; ++i) {
        if (waitingVisitors[i] != nullptr) {
            waitingVisitors[i]->setWaiting(false);
        }
    }

    int remaining = waitingCount - boarded;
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

bool Ride::canEnter(const Visitor& visitor) const {
    if (visitor.isWaiting()) {
        return false;
    }
    return

const char* Ride::getName() const {
    return name;
}

int Ride::getCapacity() const {
    return capacity;
}

int Ride::getWaitingCount() const {
    return waitingCount;
}

bool Ride::addRestriction(RideRestriction& restriction) {
    if (restrictionCount >= MAX_RESTRICTIONS) {
        return false;
    }

    bool hasAdult = false;
    bool hasChild = false;

    for (int i = 0; i < restrictionCount; ++i) {
        if (restrictions[i] == nullptr) {
            continue;
        }
        if (restrictions[i] == &restriction || typeid(*restrictions[i]) == typeid(restriction)) {
            return false;
        }
        if (dynamic_cast<const AdultRestriction*>(restrictions[i]) != nullptr) {
            hasAdult = true;
        } else if (dynamic_cast<const ChildRestriction*>(restrictions[i]) != nullptr) {
            hasChild = true;
        }
    }

    if (hasAdult && dynamic_cast<const ChildRestriction*>(&restriction) != nullptr) {
        return false;
    }
    if (hasChild && dynamic_cast<const AdultRestriction*>(&restriction) != nullptr) {
        return false;
    }

    restrictions[restrictionCount++] = &restriction;
    return true;
}

const Visitor* Ride::getWaitingVisitor(int index) const {
    if (index < 0 || index >= waitingCount || waitingVisitors == nullptr) {
        return nullptr;
    }
    return waitingVisitors[index];
}

Visitor* Ride::getWaitingVisitor(int index) {
    if (index < 0 || index >= waitingCount || waitingVisitors == nullptr) {
        return nullptr;
    }
    return waitingVisitors[index];
}

const RideRestriction* Ride::getRestriction(int index) const {
    if (index < 0 || index >= restrictionCount || index >= MAX_RESTRICTIONS) {
        return nullptr;
    }
    return restrictions[index];
}

#include <ostream>

std::ostream& operator<<(std::ostream& os, const Ride& ride) {
    const char* rideName = ride.getName();
    os << "Ride: " << (rideName != nullptr ? rideName : "(unnamed)")
       << " | Capacity: " << ride.getCapacity()
       << " | Waiting: " << ride.getWaitingCount();

    int count = ride.getRestrictionCount();
    os << " | Restrictions: " << count;
    for (int i = 0; i < count; ++i) {
        const RideRestriction* r = ride.getRestriction(i);
        if (r != nullptr) {
            os << " [" << i << ": " << *r << "]";
        }
    }

    return os;
}
}
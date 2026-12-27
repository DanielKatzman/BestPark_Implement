#include "Park.h"

#include <climits>
#include <cstring>
#include <stdexcept>

#include "CommercialFacility.h"
#include "Ride.h"
#include "Visitor.h"

Park::Park(const char* name)
    : parkName(nullptr), visitors(nullptr), visitorCount(0), visitorCapacity(0),
      rides(nullptr), rideCount(0), rideCapacity(0), facilities(nullptr),
      facilityCount(0), facilityCapacity(0) {
    if (!name || name[0] == '\0') {
        throw std::invalid_argument("Park name cannot be null or empty");
    }

    const std::size_t length = std::strlen(name) + 1;
    parkName = new char[length];
    std::memcpy(parkName, name, length);
}

Park::~Park() {
    for (int i = 0; i < facilityCount; ++i) {
        delete facilities[i];
    }
    delete[] facilities;

    // Rides clear queue flags while visitors are still alive.
    for (int i = 0; i < rideCount; ++i) {
        delete rides[i];
    }
    delete[] rides;

    for (int i = 0; i < visitorCount; ++i) {
        delete visitors[i];
    }
    delete[] visitors;
    delete[] parkName;
}

void Park::expandVisitors() {
    if (visitorCapacity > INT_MAX / 2) {
        throw std::overflow_error("Too many visitors");
    }

    const int newCapacity = (visitorCapacity == 0) ? 4 : visitorCapacity * 2;
    Visitor** newVisitors = new Visitor*[newCapacity];
    for (int i = 0; i < visitorCount; ++i) {
        newVisitors[i] = visitors[i];
    }

    delete[] visitors;
    visitors = newVisitors;
    visitorCapacity = newCapacity;
}

void Park::expandRides() {
    if (rideCapacity > INT_MAX / 2) {
        throw std::overflow_error("Too many rides");
    }

    const int newCapacity = (rideCapacity == 0) ? 4 : rideCapacity * 2;
    Ride** newRides = new Ride*[newCapacity];
    for (int i = 0; i < rideCount; ++i) {
        newRides[i] = rides[i];
    }

    delete[] rides;
    rides = newRides;
    rideCapacity = newCapacity;
}

void Park::expandFacilities() {
    if (facilityCapacity > INT_MAX / 2) {
        throw std::overflow_error("Too many facilities");
    }

    const int newCapacity = (facilityCapacity == 0) ? 4 : facilityCapacity * 2;
    CommercialFacility** newFacilities = new CommercialFacility*[newCapacity];
    for (int i = 0; i < facilityCount; ++i) {
        newFacilities[i] = facilities[i];
    }

    delete[] facilities;
    facilities = newFacilities;
    facilityCapacity = newCapacity;
}

bool Park::addVisitor(Visitor& visitor) {
    for (int i = 0; i < visitorCount; ++i) {
        if (*visitors[i] == visitor) {
            return false;
        }
    }
    if (visitorCount == visitorCapacity) {
        expandVisitors();
    }

    visitors[visitorCount++] = &visitor;
    return true;
}

bool Park::addRide(Ride& ride) {
    if (findRideByName(ride.getName())) {
        return false;
    }
    if (rideCount == rideCapacity) {
        expandRides();
    }

    rides[rideCount++] = &ride;
    return true;
}

bool Park::addFacility(CommercialFacility& facility) {
    if (&facility.getPark() != this || findFacilityByName(facility.getName()) ||
        !facility.hasCompleteCatalog()) {
        return false;
    }
    if (facilityCount == facilityCapacity) {
        expandFacilities();
    }

    facilities[facilityCount++] = &facility;
    return true;
}

bool Park::joinQueue(int visitorId, const char* rideName) {
    Visitor* visitor = findVisitorById(visitorId);
    Ride* ride = findRideByName(rideName);
    if (!visitor || !ride || !ride->canEnter(*visitor)) {
        return false;
    }

    *ride += *visitor;
    return true;
}

bool Park::isRegistered(const Visitor& visitor) const {
    for (int i = 0; i < visitorCount; ++i) {
        if (visitors[i] == &visitor) {
            return true;
        }
    }
    return false;
}

Visitor* Park::findVisitorById(int id) {
    for (int i = 0; i < visitorCount; ++i) {
        if (visitors[i]->getId() == id) {
            return visitors[i];
        }
    }
    return nullptr;
}

const Visitor* Park::findVisitorById(int id) const {
    for (int i = 0; i < visitorCount; ++i) {
        if (visitors[i]->getId() == id) {
            return visitors[i];
        }
    }
    return nullptr;
}

Ride* Park::findRideByName(const char* name) {
    if (!name) {
        return nullptr;
    }
    for (int i = 0; i < rideCount; ++i) {
        if (std::strcmp(rides[i]->getName(), name) == 0) {
            return rides[i];
        }
    }
    return nullptr;
}

const Ride* Park::findRideByName(const char* name) const {
    if (!name) {
        return nullptr;
    }
    for (int i = 0; i < rideCount; ++i) {
        if (std::strcmp(rides[i]->getName(), name) == 0) {
            return rides[i];
        }
    }
    return nullptr;
}

CommercialFacility* Park::findFacilityByName(const char* name) {
    if (!name) {
        return nullptr;
    }
    for (int i = 0; i < facilityCount; ++i) {
        if (std::strcmp(facilities[i]->getName(), name) == 0) {
            return facilities[i];
        }
    }
    return nullptr;
}

const CommercialFacility* Park::findFacilityByName(const char* name) const {
    if (!name) {
        return nullptr;
    }
    for (int i = 0; i < facilityCount; ++i) {
        if (std::strcmp(facilities[i]->getName(), name) == 0) {
            return facilities[i];
        }
    }
    return nullptr;
}

const Visitor& Park::getVisitor(int index) const {
    if (index < 0 || index >= visitorCount) {
        throw std::out_of_range("Park visitor index out of range");
    }
    return *visitors[index];
}

const Ride& Park::getRide(int index) const {
    if (index < 0 || index >= rideCount) {
        throw std::out_of_range("Park ride index out of range");
    }
    return *rides[index];
}

const CommercialFacility& Park::getFacility(int index) const {
    if (index < 0 || index >= facilityCount) {
        throw std::out_of_range("Park facility index out of range");
    }
    return *facilities[index];
}

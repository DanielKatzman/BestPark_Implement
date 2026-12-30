#include "Park.h"

#include <stdexcept>
#include <string.h>

#include "CommercialFacility.h"
#include "Ride.h"
#include "Visitor.h"

Park::Park(const char* name) {
    if (!name || name[0] == '\0') {
        throw std::invalid_argument("Park name cannot be null or empty");
    }

    parkName = new char[strlen(name) + 1];
    strcpy(parkName, name);

    for (int i = 0; i < MAX_CAPACITOR; ++i) {
        visitors[i] = nullptr;
        rides[i] = nullptr;
        facilities[i] = nullptr;
    }

    visitorCount = 0;
    rideCount = 0;
    facilityCount = 0;
}

Park::~Park() {
    // Park releases the array storage automatically when it is destroyed.
    for (int i = 0; i < facilityCount; ++i) {
        delete facilities[i];
    }

    // Rides clear queue flags while visitors are still alive.
    for (int i = 0; i < rideCount; ++i) {
        delete rides[i];
    }

    for (int i = 0; i < visitorCount; ++i) {
        delete visitors[i];
    }

    delete[] parkName;
}

bool Park::addVisitor(Visitor& visitor) {
    if (visitorCount == MAX_CAPACITOR) {
        return false;
    }

    for (int i = 0; i < visitorCount; ++i) {
        if (*visitors[i] == visitor) {
            return false;
        }
    }
    visitors[visitorCount++] = &visitor;
    return true;
}

bool Park::addRide(Ride& ride) {
    if (rideCount == MAX_CAPACITOR || findRideByName(ride.getName())) {
        return false;
    }

    rides[rideCount++] = &ride;
    return true;
}

bool Park::addFacility(CommercialFacility& facility) {
    if (facilityCount == MAX_CAPACITOR || &facility.getPark() != this ||
        findFacilityByName(facility.getName()) || !facility.hasCompleteCatalog()) {
        return false;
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
        if (strcmp(rides[i]->getName(), name) == 0) {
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
        if (strcmp(rides[i]->getName(), name) == 0) {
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
        if (strcmp(facilities[i]->getName(), name) == 0) {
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
        if (strcmp(facilities[i]->getName(), name) == 0) {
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

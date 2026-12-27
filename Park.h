#ifndef __PARK_H
#define __PARK_H

#include "Visitor.h"
#include "Ride.h"
#include "CommercialFacility.h"

class Park
{
private:
    char* parkName;

    Visitor** visitors; // array of park visitors
    int visitorCount; // how many visitors are in the park at the momment
    int visitorCapacity; // Maximum visitors at the park

    Ride** rides; 
    int rideCount;
    int rideCapacity;

    CommercialFacility** facilities; // Restoraurant / GiftShop / CafeShop
    int facilityCount; // how many curently in the park
    int facilityCapacity; // Max facilities in the park

    //void expandVisitors(); // Not in ERD need to ASK!
    //void expandRides(); // Not in ERD need to ASK!
    //void expandFacilities(); // Not in ERD need to ASK!

public:
    explicit Park(const char* name);
    ~Park();

    Park(const Park&) = delete;
    Park& operator=(const Park&) = delete;

    // Objects must be dynamically allocated and unowned.
    // Park takes ownership only upon successful registration.
    bool addVisitor(Visitor& visitor);
    bool addRide(Ride& ride);
    bool addFacility(CommercialFacility& facility);

    // Return nullptr if the requested object is not found.
    Visitor* findVisitorById(int id);
    //Why do we have both??? need to ask! meanning one is const and one is not const
    const Visitor* findVisitorById(int id) const;

    Ride* findRideByName(const char* name);
    //Why do we have both??? need to ask! meanning one is const and one is not const
    const Ride* findRideByName(const char* name) const;

    CommercialFacility* findFacilityByName(const char* name);
    const CommercialFacility* findFacilityByName(
        const char* name) const;

    bool joinQueue(int visitorId, const char* rideName);

    // Verify that this exact visitor belongs to the park.
    bool isRegistered(const Visitor& visitor) const;

    //const char* getName() const; // Not in ERD need to ASK!

    //int getVisitorCount() const; // Not in ERD need to ASK!
    //int getRideCount() const; // Not in ERD need to ASK!
    //int getFacilityCount() const; // Not in ERD need to ASK!

    const Visitor& getVisitor(int index) const;
    const Ride& getRide(int index) const;
    const CommercialFacility& getFacility(int index) const;
};

#endif // !__PARK_H
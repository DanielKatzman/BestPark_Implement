#ifndef BESTPARK_PARK_H
#define BESTPARK_PARK_H

class Visitor;
class Ride;
class CommercialFacility;

class Park {
private:
    static const int MAX_CAPACITOR = 10000;

    char* parkName;

    // Each count tracks the occupied entries in its array.
    Visitor* visitors[MAX_CAPACITOR];
    int visitorCount;

    Ride* rides[MAX_CAPACITOR];
    int rideCount;

    CommercialFacility* facilities[MAX_CAPACITOR];
    int facilityCount;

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
    // Read-only callers can search without getting a mutable visitor.
    const Visitor* findVisitorById(int id) const;

    Ride* findRideByName(const char* name);
    const Ride* findRideByName(const char* name) const;

    CommercialFacility* findFacilityByName(const char* name);
    // Read-only callers can search without getting a mutable facility.
    const CommercialFacility* findFacilityByName(const char* name) const;

    bool joinQueue(int visitorId, const char* rideName);

    // Verify that this exact visitor belongs to the park.
    bool isRegistered(const Visitor& visitor) const;

    // The display menu uses the park name and counts.
    inline const char* getName() const {
        return parkName;
    }

    inline int getVisitorCount() const {
        return visitorCount;
    }

    inline int getRideCount() const {
        return rideCount;
    }

    inline int getFacilityCount() const {
        return facilityCount;
    }

    const Visitor& getVisitor(int index) const;
    const Ride& getRide(int index) const;
    const CommercialFacility& getFacility(int index) const;
};

#endif

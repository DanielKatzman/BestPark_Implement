#ifndef BESTPARK_COMMERCIAL_FACILITY_H
#define BESTPARK_COMMERCIAL_FACILITY_H

#include <iosfwd>

class Park;
class Visitor;

class CommercialFacility {
private:
    char* name;
    const Park& park;

protected:
    CommercialFacility(const Park& park, const char* name);
    bool isRegisteredCustomer(const Visitor& visitor) const;

public:
    CommercialFacility(const CommercialFacility&) = delete;
    CommercialFacility& operator=(const CommercialFacility&) = delete;

    virtual ~CommercialFacility();

    const char* getName() const;
    const Park& getPark() const;

    virtual const char* getFacilityType() const = 0;

    // Check that the facility has all required catalog entries.
    virtual bool hasCompleteCatalog() const = 0;

    // Invalid indices throw an exception.
    virtual int getItemCount() const = 0;
    virtual const char* getItemName(int index) const = 0;
    virtual int getItemPrice(int index) const = 0;
    virtual bool isAvailable(int index) const = 0;

    virtual bool purchase(Visitor& visitor, int index) = 0;
};

std::ostream& operator<<(std::ostream& os, const CommercialFacility& facility);

#endif

#include <ostream>

#include "CommercialFacility.h"

CommercialFacility::CommercialFacility(const Park& park, const char* name) : park(park){
	this->name = new char[strlen(name) + 1];
	strcpy(this->name, name);
}

const char* CommercialFacility::getName() const
{
	return name;
}

const Park& CommercialFacility::getPark() const
{
	return park;
}

std::ostream& operator<<(std::ostream& os, const CommercialFacility& facility)
{
    const char* type = facility.getFacilityType();
    const char* facilityName = facility.getName();

    os << (type ? type : "Facility")
        << " \"" << (facilityName ? facilityName : "") << "\""
        << " (items: " << facility.getItemCount()
        << ", completeCatalog: " << (facility.hasCompleteCatalog() ? "yes" : "no") << ")";

    return os;
}

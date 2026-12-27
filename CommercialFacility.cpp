#include "CommercialFacility.h"

#include <ostream>
#include <stdexcept>
#include <string.h>

#include "Park.h"

CommercialFacility::CommercialFacility(const Park& park, const char* name)
    : park(park) {
    if (!name || name[0] == '\0') {
        throw std::invalid_argument("Facility name cannot be null or empty");
    }

    this->name = new char[strlen(name) + 1];
    strcpy(this->name, name);
}

CommercialFacility::~CommercialFacility() {
    delete[] name;
}

const char* CommercialFacility::getName() const {
    return name;
}

const Park& CommercialFacility::getPark() const {
    return park;
}

bool CommercialFacility::isRegisteredCustomer(const Visitor& visitor) const {
    return park.isRegistered(visitor);
}

std::ostream& operator<<(std::ostream& os, const CommercialFacility& facility) {
    const int itemCount = facility.getItemCount();
    os << facility.getFacilityType() << " \"" << facility.getName() << "\""
        << " (items: " << itemCount
        << ", completeCatalog: " << (facility.hasCompleteCatalog() ? "yes" : "no") << ")\n";

    for (int i = 0; i < itemCount; ++i) {
        os << i + 1 << ". " << facility.getItemName(i)
            << " - " << facility.getItemPrice(i) << " agorot";
        if (!facility.isAvailable(i)) {
            os << " (sold out)";
        }
        os << '\n';
    }

    return os;
}

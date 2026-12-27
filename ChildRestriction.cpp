#include "ChildRestriction.h"

#include <stdexcept>

#include "Visitor.h"

ChildRestriction::ChildRestriction(int maxAge) {
    if (maxAge <= 0) {
        throw std::invalid_argument("Max age must be positive");
    }

    this->maxAge = maxAge;
}

bool ChildRestriction::isSatisfiedBy(const Visitor& visitor) const {
    return visitor.getAge() <= maxAge;
}
